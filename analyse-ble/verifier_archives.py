"""Comparer les archives de trajet du Thumb et du pseudo-C avec un stockage simulé."""

import argparse
import ctypes as c
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0
from unicorn.arm_const import UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3
from unicorn.arm_const import UC_ARM_REG_FPSCR, UC_ARM_REG_SP

from extraire_apppatch import extract_app_patch
from verifier_trajet import BASE, FIN, PILE, TRAJET, TrajetThumb


ADDR_CUMUL = 0x00208794
ADDR_TRAJETS = 0x002087A0
ADDR_RATIOS = 0x00208824
ADDR_ORDRE = 0x0020870C
ADDR_VUE = 0x0020838C
ADDR_MOYENNE = 0x002086F8
ADDR_PUBLIE = TRAJET + 0x66
ECRIRE_ROM = 0x0000B918
LIRE_ROM = 0x0000B906
JOURNAL = 0x0081E0B4
ZERO = 0x0005A060


class Archives(c.Structure):
    _fields_ = [
        ("cumul", c.c_uint8 * 12),
        ("trajets", c.c_uint8 * 120),
        ("ratios", c.c_uint8 * 40),
        ("ratios_en_ordre", c.c_uint16 * 10),
        ("moyenne", c.c_uint16),
        ("lisse", c.c_uint16),
        ("publie", c.c_uint16),
        ("vue", c.c_float * 40),
        ("prochain", c.c_float),
        ("cumul_km", c.c_float),
    ]


Lire = c.CFUNCTYPE(c.c_uint32, c.c_void_p, c.c_int, c.c_uint, c.c_void_p, c.c_size_t)
Ecrire = Lire
Journal = c.CFUNCTYPE(None, c.c_void_p, c.c_int, c.c_int, c.c_uint)


class Stockage(c.Structure):
    _fields_ = [("contexte", c.c_void_p), ("lire", Lire), ("ecrire", Ecrire), ("journal", Journal)]


class StockageSimule:
    def __init__(self, rng, choix):
        self.fiches = {(0, 0): self.cumul(rng, choix)}
        for i in range(10):
            self.fiches[1, i] = rng.randbytes(12)
            self.fiches[2, i] = rng.randbytes(4)
        self.choix = choix
        self.trace = []

    @staticmethod
    def cumul(rng, choix):
        return pack("<6H", rng.randrange(65536), rng.randrange(65536), rng.randrange(100),
                    rng.randrange(10), (0, 1, 9, 10, 11, 65535)[choix % 6], rng.randrange(65536))

    def lire(self, cle, taille):
        echec = (self.choix + cle[0] + cle[1]) % 7
        self.trace.append(("lire", *cle, taille))
        # Après erreur, l'appel natif peut constater un tampon préexistant.
        # Le troisième cas simule une lecture qui a livré quatre octets.
        if echec == 0:
            return 0xFFFFFFFF, b""
        if echec == 1:
            return 7, self.fiches[cle][:taille // 3]
        return 0, self.fiches[cle]

    def ecrire(self, cle, contenu):
        self.trace.append(("ecrire", *cle, contenu))
        return 0xFFFFFFFF if (self.choix + cle[0] + cle[1]) % 3 == 0 else 0


def emplacement(offset):
    if offset == 0x9A4:
        return 0, 0
    if offset >= 0x9C4:
        return 2, (offset - 0x9C4) // 4
    return 1, (offset - 0x92C) // 12


class ArchivesThumb:
    def __init__(self, image, avec_stockage=True):
        self.cpu = TrajetThumb(image, intercepter_appels=False).cpu
        self.image = image
        if avec_stockage:
            self.cpu.mem_map(0x0000B000, 0x1000)
            self.cpu.mem_map(0x0005A000, 0x1000)
            for adresse in (ECRIRE_ROM, LIRE_ROM, ZERO, JOURNAL):
                self.cpu.hook_add(UC_HOOK_CODE, self.intercepter, begin=adresse, end=adresse)

    def intercepter(self, cpu, adresse, taille, donnees):
        a, b, n = (cpu.reg_read(r) for r in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2))
        if adresse == ZERO:
            cpu.mem_write(a, bytes(b))
        elif adresse == JOURNAL:
            message = self.image[a - BASE:a - BASE + 120].split(b"\0", 1)[0]
            if b"driven_distance_100m" in message:
                self.stockage.trace.append(("journal", 2, 0, b))
            else:
                operation, groupe, index, _ = self.stockage.trace[-1]
                self.stockage.trace.append(("journal", int(operation == "ecrire"), groupe, index))
        elif adresse == LIRE_ROM:
            statut, contenu = self.stockage.lire(emplacement(b), n)
            if contenu:
                cpu.mem_write(a, contenu)
            cpu.reg_write(UC_ARM_REG_R0, statut)
        else:
            statut = self.stockage.ecrire(emplacement(b), bytes(cpu.mem_read(a, n)))
            cpu.reg_write(UC_ARM_REG_R0, statut)
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def executer(self, adresse, arguments, pile=()):
        for registre, valeur in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3),
                                    (*arguments, 0, 0, 0, 0)):
            self.cpu.reg_write(registre, valeur)
        self.cpu.reg_write(UC_ARM_REG_FPSCR, 0)
        self.cpu.reg_write(UC_ARM_REG_LR, FIN | 1)
        self.cpu.reg_write(UC_ARM_REG_SP, PILE)
        self.cpu.mem_write(PILE, pack("<2I", *pile) if pile else bytes(8))
        self.cpu.emu_start(adresse | 1, FIN, count=30000)
        assert self.cpu.reg_read(UC_ARM_REG_PC) == FIN, hex(adresse)
        return self.cpu.reg_read(UC_ARM_REG_R0)


def verifier(image, dll):
    thumb = ArchivesThumb(image)
    rng = Random(1906)
    fonctions = {
        0x8188F4: ("ble_archiver_trajet", "Suhhuhh", True),
        0x818936: ("ble_relire_trajet", "SAu", True),
        0x818970: ("ble_relire_cumul", "SA", True),
        0x818994: ("ble_ajouter_au_cumul", "SAuuh", True),
        0x818A20: ("ble_archiver_cumul_initial", "Shuuh", True),
        0x818A94: ("ble_archiver_ratio", "Suh", True),
        0x818AC2: ("ble_relire_ratio", "SAu", True),
        0x8177B8: ("ble_initialiser_ratio_archive", "A", False),
        0x81906C: ("ble_faire_tourner_archives", "SA", False),
        0x8190BC: ("ble_hydrater_archives", "SAhh", False),
    }
    tailles = {
        "cumul": (ADDR_CUMUL, 12), "trajets": (ADDR_TRAJETS, 120), "ratios": (ADDR_RATIOS, 40),
        "ratios_en_ordre": (ADDR_ORDRE, 20), "moyenne": (ADDR_MOYENNE, 2),
        "lisse": (ADDR_MOYENNE + 2, 2), "publie": (ADDR_PUBLIE, 2), "vue": (ADDR_VUE, 160),
        "prochain": (TRAJET + 0x58, 4), "cumul_km": (TRAJET + 0x54, 4),
    }

    def champ(objet, nom):
        return c.string_at(c.addressof(objet) + getattr(Archives, nom).offset, tailles[nom][1])

    @Lire
    def lire(_, groupe, index, destination, taille):
        statut, contenu = stockage.lire((groupe, index), taille)
        if contenu:
            c.memmove(destination, contenu, len(contenu))
        return statut

    @Ecrire
    def ecrire(_, groupe, index, source, taille):
        return stockage.ecrire((groupe, index), c.string_at(source, taille))

    @Journal
    def journal(_, evenement, groupe, index):
        stockage.trace.append(("journal", evenement, groupe, index))

    modele_stockage = Stockage(None, lire, ecrire, journal)
    codes = {"S": c.POINTER(Stockage), "A": c.POINTER(Archives), "h": c.c_uint16, "u": c.c_uint32}
    comptes = {}
    for adresse, (nom, signature, retour) in fonctions.items():
        modele = getattr(dll, nom)
        modele.argtypes = tuple(codes[v] for v in signature)
        modele.restype = c.c_uint32 if retour else None
        for essai in range(384):
            stockage = StockageSimule(rng, essai)
            contexte = Archives.from_buffer_copy(rng.randbytes(c.sizeof(Archives)))
            contexte.cumul[:] = stockage.fiches[0, 0]
            if essai % 8 == 0:
                contexte.ratios[:] = bytes(40)
            for cle, (region, _) in tailles.items():
                thumb.cpu.mem_write(region, champ(contexte, cle))
            index, entier, fraction = essai % 10, rng.getrandbits(32), rng.getrandbits(32)
            courts = [rng.randrange(65536) for _ in range(6)]
            ks, ds = courts[:2]
            thumb.cpu.mem_write(TRAJET + 0x38, pack("<2H", ds, ks))
            params = {
                0x8188F4: (index, courts[0], courts[1], fraction, courts[2], courts[3]),
                0x818936: (index,), 0x818970: (), 0x818994: (entier, fraction),
                0x818A20: (courts[0], entier, fraction), 0x818A94: (index, courts[0]),
                0x818AC2: (index,), 0x8177B8: (), 0x81906C: (), 0x8190BC: (),
            }[adresse]
            thumb.stockage = stockage
            natif = thumb.executer(adresse, params[:4], params[4:])
            trace = list(stockage.trace)
            stockage.trace.clear()
            arguments = []
            champs = iter(params + ((ds,) if adresse in (0x818994, 0x818A20) else ()))
            if adresse == 0x8190BC:
                champs = iter((ks, ds))
            for type_arg in signature:
                arguments.append(c.byref(modele_stockage) if type_arg == "S"
                                 else c.byref(contexte) if type_arg == "A" else next(champs))
            attendu = modele(*arguments)
            assert not retour or natif == attendu, (hex(adresse), natif, attendu)
            assert stockage.trace == trace, (hex(adresse), stockage.trace, trace)
            for cle, (region, taille) in tailles.items():
                calcule = champ(contexte, cle)
                original = bytes(thumb.cpu.mem_read(region, taille))
                assert calcule == original, (hex(adresse), essai, cle, [
                    (i, a, b) for i, (a, b) in enumerate(zip(calcule, original)) if a != b
                ])
        comptes[adresse] = 384

    trier = dll.ble_trier_demi_mots
    trier.argtypes = (c.POINTER(c.c_uint16), c.c_size_t)
    trier.restype = None
    for essai in range(640):
        n = (0, 1, 2, 3, 10, 17, 26, 32)[essai % 8]
        valeurs = (c.c_uint16 * 32)(*(rng.randrange(65536) for _ in range(32)))
        emplacement_tri = 0x00210000
        thumb.cpu.mem_write(emplacement_tri, bytes(valeurs))
        thumb.executer(0x817752, (emplacement_tri, n))
        trier(valeurs, n)
        assert bytes(valeurs) == bytes(thumb.cpu.mem_read(emplacement_tri, 64))
    comptes[0x817752] = 640
    return comptes


def verifier_cycle_charge_et_ecran(image, dll):
    thumb = ArchivesThumb(image, avec_stockage=False)
    rng = Random(137)
    etat_charge = 0x0020854C
    etat_afficheur = 0x002088B0
    repartiteur = 0x00817DA4
    appel = c.CFUNCTYPE(None, c.c_int, c.c_uint, c.c_void_p)
    etapes = {3: 0, 5: 1, 1: 2}

    def repartition(cpu, adresse, taille, donnees):
        code = cpu.reg_read(UC_ARM_REG_R0)
        thumb.stockage.trace.append(("étape", etapes[code], 0, bytes(cpu.mem_read(etat_charge, 6))))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def journal_charge(cpu, adresse, taille, donnees):
        _, etape, _, _ = thumb.stockage.trace[-1]
        thumb.stockage.trace.append(("étape", etape, 1, bytes(cpu.mem_read(etat_charge, 6))))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    thumb.cpu.hook_add(UC_HOOK_CODE, repartition, begin=repartiteur, end=repartiteur)
    thumb.cpu.hook_add(UC_HOOK_CODE, journal_charge, begin=JOURNAL, end=JOURNAL)
    thumb.stockage = StockageSimule(rng, 0)
    reset = dll.ble_reinitialiser_archives_charge
    reset.argtypes, reset.restype = (c.c_void_p,), None
    servir = dll.ble_servir_archives_charge
    servir.argtypes, servir.restype = (c.c_void_p, appel), None

    @appel
    def observer(etape, journal, etat):
        thumb.stockage.trace.append(("étape", etape, journal, c.string_at(etat, 6)))

    def etape_charge(initial):
        thumb.stockage.trace.clear()
        thumb.cpu.mem_write(etat_charge, initial)
        thumb.executer(0x8137CC, ())
        attendue = list(thumb.stockage.trace)
        thumb.stockage.trace.clear()
        modele = c.create_string_buffer(initial, len(initial))
        servir(modele, observer)
        assert attendue == thumb.stockage.trace, (initial, attendue, thumb.stockage.trace)
        assert modele.raw == bytes(thumb.cpu.mem_read(etat_charge, 6))
        return modele.raw

    for i in range(2048):
        initial = bytearray(rng.randbytes(6))
        for j in (0, 2, 4):
            initial[j] = rng.randrange(4)
        if i % 2 == 0:
            initial[1] = i % 8
            initial[3] = i % 8
        etape_charge(bytes(initial))
        modele = c.create_string_buffer(bytes(initial), 6)
        thumb.cpu.mem_write(etat_charge, bytes(initial))
        thumb.executer(0x8137BA, ())
        reset(modele)
        assert modele.raw == bytes(thumb.cpu.mem_read(etat_charge, 6))
    for reserve in range(24):
        etat = bytes([0, 0, 0, 0, 0, reserve])
        for _ in range(12):
            etat = etape_charge(etat)

    groupe = dll.ble_selectionner_groupe_afficheur
    groupe.argtypes, groupe.restype = (c.c_void_p, c.c_uint32), None
    programmer = dll.ble_programmer_indicateur
    programmer.argtypes = (c.c_void_p, c.c_uint32) + (c.c_uint8,) * 4
    programmer.restype = None
    comptes = {0x8137BA: 2048, 0x8137CC: 2336, 0x813846: 0, 0x8138A0: 0}
    taille = 21 * 8
    for numeros, adresse, modele in [
        ((0, 1, 2, 3, 4, 255, 0xFFFFFFFF), 0x813846, groupe),
        ((*range(23), 255, 0xFFFFFFFF), 0x8138A0, programmer),
    ]:
        for i in numeros:
            for _ in range(32):
                initial = rng.randbytes(taille)
                regs = (i,)
                pile = ()
                if adresse == 0x8138A0:
                    regs += tuple(rng.randrange(256) for _ in range(3))
                    pile = (rng.randrange(256), 0)
                thumb.cpu.mem_write(etat_afficheur, initial)
                thumb.executer(adresse, regs, pile)
                memoire = c.create_string_buffer(initial, taille)
                modele(memoire, *regs, *pile[:1])
                assert memoire.raw == bytes(thumb.cpu.mem_read(etat_afficheur, taille)), (hex(adresse), i)
                comptes[adresse] += 1
    return comptes


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    arguments = parser.parse_args()
    dossier = Path(__file__).resolve().parents[1]
    source = (dossier / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    image = extract_app_patch(source)
    modele = c.CDLL(str(arguments.bibliotheque.resolve()))
    comptes = verifier(image, modele) | verifier_cycle_charge_et_ecran(image, modele)
    for adresse, cas in comptes.items():
        print(f"{adresse:#010x} · {cas} cas concordants")
    print(f"{sum(comptes.values())} comparaisons")


if __name__ == "__main__":
    main()
