"""Comparer les fonctions utilitaires du BLE au Thumb original."""

import argparse
import ctypes as c
from datetime import date, timedelta
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


DONNEES = 0x00200000
RTC_ETAT = 0x002081F8
RTC_COMPTEUR = 0x40000160
ZERO_ROM = 0x0005A01C
COPIER_ROM = 0x00059E9A
REMPLIR_ROM = 0x0005A020
STATUT_ROM = 0x00011896
ACQUITTEMENT_ROM = 0x00011758
JOURNAL_ROM = 0x000079B0
COMPARER_ROM = 0x0005AE38
INITIALISER_ROM = 0x0005A060
LIRE_CHAMPS = 0x008290AC
REGLAGES_RTC = (0x00011794, 0x00011814, 0x00011842, 0x000112C0, 0x00011826)


def interface(dll, nom, resultat, *arguments):
    appel = getattr(dll, nom)
    appel.restype = resultat
    appel.argtypes = arguments
    return appel


class AppPatchUtilitaires(AppPatchNumerique):
    def __init__(self, image):
        super().__init__(image)
        self.cpu.mem_map(DONNEES, 0x10000)
        self.cpu.mem_map(RTC_COMPTEUR & ~0xFFF, 0x1000)
        for adresse in (COPIER_ROM, ZERO_ROM, STATUT_ROM, JOURNAL_ROM):
            self.cpu.mem_map(adresse & ~0xFFF, 0x1000)
        self.cpu.hook_add(UC_HOOK_CODE, self.rom_statut, begin=STATUT_ROM, end=STATUT_ROM)
        self.cpu.hook_add(UC_HOOK_CODE, self.rom_acquittement,
                          begin=ACQUITTEMENT_ROM, end=ACQUITTEMENT_ROM)
        self.cpu.hook_add(UC_HOOK_CODE, self.rom_journal, begin=JOURNAL_ROM, end=JOURNAL_ROM)
        self.cpu.hook_add(UC_HOOK_CODE, self.rom_zero, begin=ZERO_ROM, end=ZERO_ROM)
        self.cpu.hook_add(UC_HOOK_CODE, self.rom_copier, begin=COPIER_ROM, end=COPIER_ROM)
        self.cpu.hook_add(UC_HOOK_CODE, self.rom_remplir, begin=REMPLIR_ROM, end=REMPLIR_ROM)
        self.cpu.hook_add(UC_HOOK_CODE, self.rom_zero, begin=INITIALISER_ROM, end=INITIALISER_ROM)
        self.cpu.hook_add(UC_HOOK_CODE, self.comparer_textes, begin=COMPARER_ROM, end=COMPARER_ROM)
        self.cpu.hook_add(UC_HOOK_CODE, self.lire_champs_compilation, begin=LIRE_CHAMPS, end=LIRE_CHAMPS)
        for adresse in REGLAGES_RTC:
            self.cpu.hook_add(UC_HOOK_CODE, self.rom_reglages, begin=adresse, end=adresse)
        self.mois = 0x00207D9C
        adresses = [self.mois + 48 + 4 * i for i in range(12)]
        self.cpu.mem_write(self.mois, pack("<12I", *adresses))
        self.cpu.mem_write(adresses[0], b"Jan\x00Feb\x00Mar\x00Apr\x00May\x00Jun\x00Jul\x00Aug\x00Sep\x00Oct\x00Nov\x00Dec\x00")
        self.statut_rtc = 0
        self.effets = []

    def run(self, adresse, *args):
        self.effets.clear()
        return self.executer(adresse, False, *args, *(0 for _ in range(4 - len(args))))

    def retour(self):
        self.cpu.reg_write(UC_ARM_REG_PC, self.cpu.reg_read(UC_ARM_REG_LR))

    def rom_statut(self, cpu, adresse, taille, donnees):
        self.effets.append(("statut", cpu.reg_read(UC_ARM_REG_R0)))
        cpu.reg_write(UC_ARM_REG_R0, self.statut_rtc)
        self.retour()

    def rom_acquittement(self, cpu, adresse, taille, donnees):
        self.effets.append(("acquittement", cpu.reg_read(UC_ARM_REG_R0),
                            cpu.reg_read(UC_ARM_REG_R1)))
        self.retour()

    def rom_journal(self, cpu, adresse, taille, donnees):
        self.effets.append(("journal", cpu.reg_read(UC_ARM_REG_R0),
                            cpu.reg_read(UC_ARM_REG_R1)))
        self.retour()

    def rom_zero(self, cpu, adresse, taille, donnees):
        pointeur = cpu.reg_read(UC_ARM_REG_R0)
        taille = cpu.reg_read(UC_ARM_REG_R1)
        if taille:
            cpu.mem_write(pointeur, bytes(taille))
        self.effets.append(("zeros", taille))
        self.retour()

    def rom_copier(self, cpu, adresse, taille, donnees):
        destination = cpu.reg_read(UC_ARM_REG_R0)
        source = cpu.reg_read(UC_ARM_REG_R1)
        longueur = cpu.reg_read(UC_ARM_REG_R2)
        assert longueur <= 128
        self.effets.append(("copie", destination, source, longueur))
        for i in range(longueur):
            cpu.mem_write(destination + i, bytes(cpu.mem_read(source + i, 1)))
        cpu.reg_write(UC_ARM_REG_R0, 0xDEADBEEF)
        self.retour()

    def rom_remplir(self, cpu, adresse, taille, donnees):
        destination = cpu.reg_read(UC_ARM_REG_R0)
        longueur = cpu.reg_read(UC_ARM_REG_R1)
        motif = cpu.reg_read(UC_ARM_REG_R2)
        assert longueur <= 128
        self.effets.append(("remplissage", destination, longueur, motif))
        if longueur:
            cpu.mem_write(destination, bytes([motif & 0xFF]) * longueur)
        cpu.reg_write(UC_ARM_REG_R0, 0xDEADBEEF)
        self.retour()

    def chaine(self, pointeur, limite):
        return bytes(self.cpu.mem_read(pointeur, limite)).split(b"\x00", 1)[0]

    def comparer_textes(self, cpu, adresse, taille, donnees):
        gauche = self.chaine(cpu.reg_read(UC_ARM_REG_R0), 4)
        droite = self.chaine(cpu.reg_read(UC_ARM_REG_R1), 4)
        assert len(droite) == 3
        cpu.reg_write(UC_ARM_REG_R0, int(gauche != droite))
        self.retour()

    def lire_champs_compilation(self, cpu, adresse, taille, donnees):
        entree = self.chaine(cpu.reg_read(UC_ARM_REG_R0), 12)
        format_ = self.chaine(cpu.reg_read(UC_ARM_REG_R1), 10)
        a, b = cpu.reg_read(UC_ARM_REG_R2), cpu.reg_read(UC_ARM_REG_R3)
        (fin,) = unpack("<I", cpu.mem_read(cpu.reg_read(UC_ARM_REG_SP), 4))
        if format_ == b"%s %d %d":
            mois, jour, annee = entree.split()
            cpu.mem_write(a, mois + b"\x00")
            cpu.mem_write(b, pack("<i", int(jour)))
            cpu.mem_write(fin, pack("<i", int(annee)))
        else:
            assert format_ == b"%d:%d:%d"
            for ptr, mot in zip((a, b, fin), entree.split(b":"), strict=True):
                cpu.mem_write(ptr, pack("<i", int(mot)))
        self.effets.append(("analyse", entree))
        cpu.reg_write(UC_ARM_REG_R0, 3)
        self.retour()

    def rom_reglages(self, cpu, adresse, taille, donnees):
        r0 = cpu.reg_read(UC_ARM_REG_R0)
        r1 = cpu.reg_read(UC_ARM_REG_R1)
        if adresse == 0x000112C0:
            self.effets.append((adresse, self.chaine(r0, 1),
                                unpack("<I", cpu.mem_read(r0 + 4, 4))[0],
                                self.chaine(r0 + 8, 1)))
        elif adresse == 0x00011842:
            self.effets.append((adresse, r0, r1))
        elif adresse in (0x00011814, 0x00011826):
            self.effets.append((adresse, r0))
        else:
            self.effets.append((adresse,))
        self.retour()


def verifier_retenues(thumb, dll):
    u32, i32 = c.c_uint32, c.c_int32
    normaliser = interface(dll, "ble_normaliser_unite", i32, c.POINTER(i32), i32, i32)
    limites = (-2147483648, -65537, -65536, -1, 0, 1, 59, 60, 65535, 65536, 2147483647)
    bases = (1, 12, 24, 60, 1461, 32768, 65535, 2147483647)
    generateur = Random(29500)
    cas = list(product(limites, limites, bases))
    cas.extend((i32(generateur.getrandbits(32)).value, i32(generateur.getrandbits(32)).value,
                generateur.choice(bases)) for _ in range(4096))
    for valeur, retenue, base in cas:
        reste = i32(valeur)
        quotient = normaliser(c.byref(reste), retenue, base)
        thumb.cpu.mem_write(DONNEES, pack("<i", valeur))
        natif = thumb.run(0x00829500, DONNEES, retenue, base)
        assert natif == u32(quotient).value
        assert pack("<i", reste.value) == bytes(thumb.cpu.mem_read(DONNEES, 4))
        if base <= 32767:
            n, r = divmod(valeur + retenue, base)
            assert (u32(quotient).value, reste.value) == (u32(n).value, r)
    return len(cas)


def verifier_calendrier(thumb, dll):
    convertir = interface(dll, "ble_convertir_calendrier", c.c_uint32, c.POINTER(c.c_int32))
    def comparer(valeurs):
        champs = (c.c_int32 * 9)(*valeurs, 13, 14, 15)
        thumb.cpu.mem_write(DONNEES, bytes(champs))
        natif = thumb.run(0x0082953E, DONNEES)
        attendu = convertir(champs)
        memoire = unpack("<9i", thumb.cpu.mem_read(DONNEES, 36))
        assert natif == attendu and tuple(champs) == memoire, (valeurs, natif, attendu, memoire, list(champs))
        return attendu, memoire

    epoque = date(1970, 1, 1)
    debut_2100 = date(2100, 1, 1)
    jours_gregoriens = (debut_2100 - epoque).days
    for i in range(jours_gregoriens):
        ancre = epoque + timedelta(days=i)
        s, m, h = i % 60, (i // 2) % 60, (i // 3) % 24
        arguments = (s, m, h, ancre.day, ancre.month - 1, ancre.year - 1900)
        instant, sortie = comparer(arguments)
        assert instant == i * 86400 + h * 3600 + m * 60 + s
        assert sortie == (*arguments, (ancre.weekday() + 1) % 7,
                          (ancre - date(ancre.year, 1, 1)).days, -1)

    cas = [
        (0, 0, 0, 31, 11, 69),
        (60, 59, 23, 31, 11, 69),
        (-1, 0, 0, 1, 0, 70),
        (0, 0, 0, 29, 1, 200),
        (15, 28, 6, 6, 1, 206),
        (16, 28, 6, 6, 1, 206),
        (0, 0, 0, 1, 0, 209),
    ]
    generateur = Random(29538)
    cas.extend(tuple(generateur.randint(-s, s) for s in (120, 140, 40, 5000, 40, 230)) for _ in range(4096))
    cas.extend(tuple(generateur.randint(-2147483648, 2147483647) for _ in range(6)) for _ in range(1024))
    resultats = [comparer(c) for c in cas]
    assert resultats[3][1][:6] == cas[3]
    assert resultats[4][0] == resultats[5][0] == 0xFFFFFFFF
    assert resultats[4][1][-1] == -1 and resultats[5][1][-1] == 15
    return jours_gregoriens + len(cas), jours_gregoriens


def verifier_rtc(thumb, dll):
    u32 = c.c_uint32
    lire = interface(dll, "ble_lire_temps_rtc", u32, u32, u32, u32, c.POINTER(u32))
    recaler = interface(dll, "ble_recaler_base_rtc", u32, u32, u32, u32, u32)
    compter = interface(dll, "ble_compter_debordement_rtc", u32, u32, u32)
    generateur = Random(11200)
    cas = list(product((0, 1, 0xFFFFFFFF), (0, 1, 255, 256, 257, 0xFFFFFFFF),
                       (0, 999, 1000, 0xFFFFFF, 0x1000000, 0xFFFFFFFF)))
    cas.extend(tuple(generateur.getrandbits(32) for _ in range(3)) for _ in range(1024))
    for base, debordement, compteur in cas:
        thumb.cpu.mem_write(RTC_ETAT, pack("<II", debordement, base))
        thumb.cpu.mem_write(RTC_COMPTEUR, pack("<I", compteur))
        for adresse in (DONNEES, 0):
            copie = u32(0xABCDABCD)
            thumb.cpu.mem_write(DONNEES, bytes(copie))
            assert thumb.run(0x0081120E, adresse) == lire(base, debordement, compteur,
                                                       c.byref(copie) if adresse else None)
            assert bytes(thumb.cpu.mem_read(DONNEES, 4)) == bytes(copie)
        instant = generateur.getrandbits(32)
        thumb.run(0x0081131C, instant)
        assert unpack("<II", thumb.cpu.mem_read(RTC_ETAT, 8)) == (
            debordement, recaler(instant, base, debordement, compteur)
        )
    interruptions = list(product((0, 1, 2, 24, 255, 256, 0xFFFFFFFF), (0, 1, 2, 255, 0xFFFFFFFF)))
    for debordement, statut in interruptions:
        thumb.cpu.mem_write(RTC_ETAT, pack("<II", debordement, 12345))
        thumb.statut_rtc = statut
        thumb.run(0x00811232)
        assert unpack("<II", thumb.cpu.mem_read(RTC_ETAT, 8)) == (compter(debordement, statut), 12345)
        effets = [("statut", 2)]
        if statut == 1:
            effets += [("journal", 0x21000000, 0x00811344),
                       ("acquittement", 0x40000144, 2), ("acquittement", 0x40000144, 0)]
        assert thumb.effets == effets
    return len(cas) * 2, len(cas), len(interruptions)


def verifier_initialisation_rtc(thumb, dll):
    u32 = c.c_uint32
    initialiser = interface(dll, "ble_initialiser_base_rtc", u32,
                            c.POINTER(c.c_int32), u32, u32, u32)
    generateur = Random(11268)
    etats = [tuple(generateur.getrandbits(32) for _ in range(3)) for _ in range(128)]
    reglages = [(0x00011794,), (0x00011814, 31), (0x00011842, 2, 0),
                (0x000112C0, b"\r", 2, b"\x01"), (0x00011826, 1)]
    for base, debordement, compteur in etats:
        for avec_date in (False, True):
            champs = (c.c_int32 * 9)(60, -1, 22, -2, 11, generateur.randint(68, 211),
                                    10, 10, 10)
            thumb.cpu.mem_write(RTC_ETAT, pack("<II", debordement, base))
            thumb.cpu.mem_write(RTC_COMPTEUR, pack("<I", compteur))
            thumb.cpu.mem_write(DONNEES, bytes(champs))
            base_c = initialiser(champs if avec_date else None, base, debordement, compteur)
            thumb.run(0x00811268, DONNEES if avec_date else 0)
            assert pack("<II", debordement, base_c) == bytes(thumb.cpu.mem_read(RTC_ETAT, 8))
            assert bytes(champs) == bytes(thumb.cpu.mem_read(DONNEES, 36))
            analyse = [] if avec_date else [("zeros", 44), ("analyse", b"Oct 24 2024"),
                                             ("analyse", b"14:35:25")]
            assert thumb.effets == analyse + reglages
    return len(etats) * 2


def verifier_chaines(thumb, dll):
    pointeur = c.POINTER(c.c_uint8)
    copier = interface(dll, "ble_copier_chaine", c.c_void_p, pointeur, pointeur)
    borner = interface(dll, "ble_copier_chaine_bornee", c.c_void_p, pointeur, pointeur, c.c_int32)
    comparer = interface(dll, "ble_comparer_chaines", c.c_int32, pointeur, pointeur, c.c_uint32)
    generateur = Random(29390)
    cas = 0
    for align_a, align_b, longueur in product(range(4), range(4), (0, 1, 3, 4, 7, 8, 19, 32)):
        mots = bytes(generateur.randrange(1, 256) for _ in range(longueur))
        source = bytes([0xEE] * align_a) + mots + bytes(1) + bytes([0xAA] * 8)
        zone_source = (c.c_uint8 * len(source)).from_buffer_copy(source)
        ptr_source = c.cast(c.byref(zone_source, align_a), pointeur)
        thumb.cpu.mem_write(DONNEES, source)
        dest = DONNEES + 128 + align_b
        initial = bytes([0xA5] * 64)
        for n in (None, -1, 0, 1, 3, 4, 7, 8, 19, 40):
            tampon = (c.c_uint8 * 64).from_buffer_copy(initial)
            ptr_dest = c.cast(c.byref(tampon, align_b), pointeur)
            thumb.cpu.mem_write(DONNEES + 128, initial)
            if n is None:
                assert copier(ptr_dest, ptr_source) == c.addressof(tampon) + align_b
                assert thumb.run(0x00829390, dest, DONNEES + align_a) == dest
            else:
                assert borner(ptr_dest, ptr_source, n) == c.addressof(tampon) + align_b
                assert thumb.run(0x008294A8, dest, DONNEES + align_a, n) == dest
            assert bytes(tampon) == bytes(thumb.cpu.mem_read(DONNEES + 128, 64))
            cas += 1

    accords = 0
    for align_a, align_b, longueur, indice in product(range(4), range(4), range(13), range(9)):
        a = bytearray(generateur.randrange(1, 256) for _ in range(16))
        a[indice + 1] = 0
        b = bytearray(a)
        b[indice] = generateur.randrange(256)
        gauche = bytes(align_a) + a
        droite = bytes(align_b) + b
        zone_gauche = (c.c_uint8 * len(gauche)).from_buffer_copy(gauche)
        zone_droite = (c.c_uint8 * len(droite)).from_buffer_copy(droite)
        arg1 = c.cast(c.byref(zone_gauche, align_a), pointeur)
        arg2 = c.cast(c.byref(zone_droite, align_b), pointeur)
        thumb.cpu.mem_write(DONNEES, gauche)
        thumb.cpu.mem_write(DONNEES + 128, droite)
        natif = c.c_int32(thumb.run(0x008293EC, DONNEES + align_a, DONNEES + 128 + align_b,
                                   longueur)).value
        assert natif == comparer(arg1, arg2, longueur)
        accords += 1
    return cas // 10, cas * 9 // 10, accords


def verifier_octets(thumb, dll):
    ptr = c.c_void_p
    copier = interface(dll, "ble_copier_octets", ptr, ptr, ptr, c.c_uint32)
    deplacer = interface(dll, "ble_deplacer_octets", ptr, ptr, ptr, c.c_uint32)
    deplacer_interne = interface(dll, "ble_deplacer_octets_interne", None, ptr, ptr, c.c_uint32)
    remplir = interface(dll, "ble_remplir_octets", ptr, ptr, c.c_uint32, c.c_uint32)
    generateur = Random(29482)
    longueurs = (0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 17, 31, 32, 33, 63, 64, 65, 96, 128)
    lointains = (-144, 144)
    ecarts = (*lointains, -96, -32, -16, -5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5, 16, 32, 96)
    compte_copie = compte_deplace = compte_interne = compte_remplit = 0

    for alignement, ecart, longueur in product(range(4), ecarts, longueurs):
        source = 152 + alignement
        destination = source + ecart
        initial = generateur.randbytes(448)
        attendu = bytearray(initial)
        attendu[destination:destination + longueur] = initial[source:source + longueur]
        copies = [(0x0082A0D0, deplacer_interne), (0x0082948A, deplacer)]
        if abs(ecart) >= longueur and ecart != 0:
            copies.append((0x00829482, copier))
        for adresse, appel in copies:
            tampon = (c.c_uint8 * len(initial)).from_buffer_copy(initial)
            base = c.addressof(tampon)
            thumb.cpu.mem_write(DONNEES, initial)
            retour_c = appel(base + destination, base + source, longueur)
            retour_thumb = thumb.run(adresse, DONNEES + destination, DONNEES + source, longueur)
            if appel is not deplacer_interne:
                assert retour_c == base + destination
                assert retour_thumb == DONNEES + destination
            utilise_rom = appel is copier or not 0 <= ecart < longueur
            trace = [("copie", DONNEES + destination, DONNEES + source, longueur)]
            assert thumb.effets == (trace if utilise_rom else []), (adresse, ecart, longueur)
            assert bytes(tampon) == bytes(thumb.cpu.mem_read(DONNEES, len(initial))) == attendu, (
                hex(adresse), alignement, ecart, longueur)
            compte_copie += appel is copier
            compte_deplace += appel is deplacer
            compte_interne += appel is deplacer_interne

    valeurs = (0, 1, 0x7F, 0x80, 0xFF, 0x11223344, 0xFFFFFF00, 0xFFFFFFFF)
    for alignement, longueur, valeur in product(range(4), longueurs, valeurs):
        initial = generateur.randbytes(144)
        tampon = (c.c_uint8 * len(initial)).from_buffer_copy(initial)
        base = c.addressof(tampon)
        thumb.cpu.mem_write(DONNEES, initial)
        retour = thumb.run(0x00829492, DONNEES + alignement, valeur, longueur)
        assert remplir(base + alignement, valeur, longueur) == base + alignement
        assert retour == DONNEES + alignement
        octet = valeur & 0xFF
        assert thumb.effets == [("remplissage", DONNEES + alignement, longueur, octet * 0x01010101)]
        attendu = initial[:alignement] + bytes([octet]) * longueur + initial[alignement + longueur:]
        assert bytes(tampon) == bytes(thumb.cpu.mem_read(DONNEES, len(initial))) == attendu
        compte_remplit += 1
    return compte_copie, compte_deplace, compte_interne, compte_remplit


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path,
                        help="Bibliothèque des pseudo-sources calendrier et chaînes")
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    fichier = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    thumb = AppPatchUtilitaires(extract_app_patch(fichier.read_bytes()))
    print("Retenues", verifier_retenues(thumb, dll))
    print("Calendrier, dont dates comparées au grégorien", verifier_calendrier(thumb, dll))
    print("Lecture RTC, recalage et interruptions", verifier_rtc(thumb, dll))
    print("Initialisation RTC", verifier_initialisation_rtc(thumb, dll))
    print("Copies, copies bornées et comparaisons", verifier_chaines(thumb, dll))
    print("Copie, déplacement, auxiliaire et remplissage", verifier_octets(thumb, dll))


if __name__ == "__main__":
    main()
