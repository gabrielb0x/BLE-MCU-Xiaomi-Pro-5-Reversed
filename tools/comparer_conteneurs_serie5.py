"""Vérifier hors ligne les frontières et les empreintes des huit images de la série 5."""

import binascii
import hashlib
import json
import lzma
from pathlib import Path
import struct


MODELES = {
    "0005": ("0015", "0015"),
    "5pro": ("0015", "0007"),
    "5max": ("0015", "0016"),
    "5plus": ("0039", "0035"),
}
BASE_APP_PACK = 0xA000
ENTETE_APP_PACK = 0x60


def entier(data, offset, taille, ordre):
    return int.from_bytes(data[offset:offset + taille], ordre)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def region(data, debut, fin):
    if not 0 <= debut < fin <= len(data):
        raise ValueError(f"Plage en dehors du fichier [{debut:#x}, {fin:#x})")
    return {"debut": debut, "fin": fin, "octets": fin - debut, "sha256": sha256(data[debut:fin])}


def crc_verifie(data, debut, fin, champ, ordre):
    attendu = entier(data, champ, 2, ordre)
    if binascii.crc_hqx(data[debut:fin], 0) != attendu:
        raise ValueError(f"CRC-16/XMODEM incohérent pour le champ {champ:#x}")
    return f"{attendu:04X}"


def lire_ble(data):
    offset = BASE_APP_PACK + ENTETE_APP_PACK
    rom_fin = 0x400 + entier(data, 8, 4, "little")
    if (entier(data, 4, 2, "little"), entier(data, BASE_APP_PACK + 4, 2, "little")) != (0x2792, 0x2793):
        raise ValueError("Identifiants RomPatch/AppPatch inconnus")
    if rom_fin > BASE_APP_PACK or offset + entier(data, BASE_APP_PACK + 8, 4, "little") != len(data):
        raise ValueError("Longueurs BLE incohérentes")

    image = bytearray()
    blocs = 0
    while True:
        marqueur, taille_image, taille_flux = struct.unpack_from("<IHH", data, offset)
        debut = offset + 8
        offset = debut + taille_flux
        if marqueur not in (0xFFFDFF00, 0xFFFFFF00) or not 1 <= taille_image <= 0x4000 or offset > len(data):
            raise ValueError("Descripteur LZMA incohérent")
        if marqueur == 0xFFFDFF00 and taille_image != 0x4000:
            raise ValueError("Bloc LZMA intermédiaire incomplet")
        decodeur = lzma.LZMADecompressor(format=lzma.FORMAT_ALONE, memlimit=8 * 1024 * 1024)
        bloc = decodeur.decompress(data[debut:offset], max_length=taille_image + 1)
        if not decodeur.eof or decodeur.unused_data or len(bloc) != taille_image:
            raise ValueError("Flux LZMA incohérent")
        image.extend(bloc)
        blocs += 1
        if marqueur == 0xFFFFFF00:
            break

    if any(octet != 0xFF for octet in data[offset:]):
        raise ValueError("Remplissage final BLE inattendu")
    if entier(image, 4, 2, "little") != 0x2793 or 0x400 + entier(image, 8, 4, "little") != len(image):
        raise ValueError("Longueur ou identifiant inattendu après décompression")
    return {
        "rompatch": region(data, 0, BASE_APP_PACK),
        "app_compresse": region(data, BASE_APP_PACK, len(data)),
        "app_decompresse": region(image, 0, len(image)),
        "blocs_lzma": blocs,
        "remplissage_final": len(data) - offset,
    }


def vecteurs(data, debut):
    return [f"{mot:#010x}" for mot in struct.unpack_from("<4I", data, debut)]


def lire_mcu(data, modele):
    if modele == "5plus":
        debut_bloc_moteur = 0x80
        debut_moteur = 0x100
        debut_bms = debut_bloc_moteur + entier(data, 0x0D, 4, "big")
        fin_bms = debut_bms + entier(data, 0x1B, 4, "big")
        if data[0x0A:0x0D] != b"EU1" or data[0x18:0x1B] != b"BU1":
            raise ValueError("Descripteurs 5 Plus inconnus")
        return {
            "bms": region(data, debut_bms, fin_bms),
            "moteur": region(data, debut_moteur, debut_bms),
            "vecteurs_bms": vecteurs(data, debut_bms),
            "vecteurs_moteur": vecteurs(data, debut_moteur),
            "bloc_moteur_crc": crc_verifie(data, debut_bloc_moteur, debut_bms, 0x11, "little"),
            "bms_crc": crc_verifie(data, debut_bms, fin_bms, 0x1F, "little"),
            "pied": region(data, fin_bms, len(data)),
        }

    debut_bloc_moteur = 0x800 + entier(data, 0x0C, 4, "big")
    if 0x800 + entier(data, 0, 4, "big") != len(data) or data[0x800:0x807] != b"DEPRD5C":
        raise ValueError("Conteneur MCU incohérent")
    if debut_bloc_moteur + entier(data, 8, 2, "big") != len(data):
        raise ValueError("Taille du bloc moteur incohérente")
    if modele == "5pro":
        debut_moteur = debut_bloc_moteur + 0x80
        taille_moteur = entier(data, debut_bloc_moteur + 4, 4, "big")
    else:
        debut_moteur = debut_bloc_moteur + 0x18
        taille_moteur = entier(data, debut_bloc_moteur, 4, "little")
    fin_moteur = debut_moteur + taille_moteur
    if any(octet != 0xFF for octet in data[fin_moteur:]):
        raise ValueError("Remplissage final MCU inattendu")
    resultat = {
        "bms": region(data, 0x1000, debut_bloc_moteur),
        "bloc_bms": region(data, 0x800, debut_bloc_moteur),
        "moteur": region(data, debut_moteur, fin_moteur),
        "vecteurs_bms": vecteurs(data, 0x1000),
        "vecteurs_moteur": vecteurs(data, debut_moteur),
        "bloc_bms_crc": crc_verifie(data, 0x800, debut_bloc_moteur, 0x10, "big"),
        "bms_crc": crc_verifie(data, 0x1000, debut_bloc_moteur, 0x80B, "big"),
        "bloc_moteur_crc": crc_verifie(data, debut_bloc_moteur, len(data), 0x0A, "big"),
        "remplissage_final": len(data) - fin_moteur,
    }
    if modele == "5pro":
        resultat["moteur_crc"] = crc_verifie(data, debut_moteur, fin_moteur, debut_bloc_moteur + 0x30, "big")
    return resultat


def main():
    racine = Path(__file__).resolve().parents[1]
    rapport = {}
    for modele, (version_ble, version_mcu) in MODELES.items():
        nom_ble = f"xiaomi.scooter.{modele}-ble-2.7.0_{version_ble}.bin"
        nom_mcu = f"xiaomi.scooter.{modele}-mcu-{version_mcu}.bin"
        ble = (racine / nom_ble).read_bytes()
        mcu = (racine / nom_mcu).read_bytes()
        rapport[modele] = {
            "ble": {"fichier": nom_ble, "fichier_sha256": sha256(ble), **lire_ble(ble)},
            "mcu": {"fichier": nom_mcu, "fichier_sha256": sha256(mcu), **lire_mcu(mcu, modele)},
        }
    print(json.dumps(rapport, indent=2))


if __name__ == "__main__":
    main()
