"""Comparer les listes et les observations du RomPatch 2 à leurs modèles C."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, pack_into

from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3

from verifier_rompatch_utilitaires import RomPatchThumb, interface


CONTEXTE = 0x0020A000
DESCRIPTION = CONTEXTE + 0x100
LISTE = CONTEXTE + 0x180
PREMIER = CONTEXTE + 0x400
PAS = 0x40
ZONE_LISTES = 0xC00
OBSERVATION = 0x4005124A
OBSERVATION_ALTERNATIVE = 0x0020D24A
COMPTEUR = 0x4005817C
ACTIF = 0x00201A98
FACTEUR = 0x002000F4
DUREE = 0x00206854

LIBERER = c.CFUNCTYPE(None, c.c_void_p, c.c_void_p)
NOTIFIER = c.CFUNCTYPE(None, c.c_void_p, c.c_uint32, c.c_uint32)
RAPPEL = c.CFUNCTYPE(None, c.c_void_p)


class Noeud(c.Structure):
    pass


Noeud._fields_ = [("suivant", c.POINTER(Noeud))]


class Liste(c.Structure):
    _fields_ = [("tete", c.POINTER(Noeud))]


class Description(c.Structure):
    _fields_ = [("tete", c.POINTER(Noeud)), ("liste_associee", c.POINTER(Liste)),
                ("reference", c.c_uint32), ("compteur_local", c.c_uint32), ("indicateur", c.c_uint8)]


class Contexte(c.Structure):
    _fields_ = [("etat", c.c_uint32), ("description", c.POINTER(Description))]


class Rappels(c.Structure):
    _fields_ = [("contexte", c.c_void_p), ("liberer", LIBERER),
                ("apres_detachement", LIBERER), ("notifier", NOTIFIER)]


class Mesure(c.Structure):
    _fields_ = [("compteur", c.c_uint32), ("facteur_division", c.c_uint32),
                ("duree", c.c_uint32), ("observation_active", c.c_uint8)]


class ListesCompteursThumb(RomPatchThumb):
    def __init__(self, source):
        super().__init__(source)
        for page in (0x40051000, 0x40058000, 0x40000, 0x43000, 0x5A000, 0x7000):
            self.vm.mem_map(page, 0x1000)
        for adresse, rappel in ((0x40DE2, self.liberer), (0x4343A, self.apres_detachement),
                                 (0x5A01C, self.notifier), (0x7B96, self.journal),
                                 (0x401F6, self.mesure), (0x20622C, self.diviser)):
            self.vm.hook_add(UC_HOOK_CODE, rappel, begin=adresse, end=adresse)
        for adresse, taille in ((COMPTEUR, 4), (ACTIF, 1)):
            self.vm.hook_add(UC_HOOK_MEM_READ, self.lecture, begin=adresse, end=adresse + taille - 1)
        self.vm.hook_add(UC_HOOK_MEM_WRITE, self.ecriture, begin=DUREE, end=DUREE + 3)
        self.trace = []

    def retour(self):
        self.vm.reg_write(UC_ARM_REG_PC, self.vm.reg_read(UC_ARM_REG_LR))

    def arguments(self, nombre):
        registres = (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)
        return tuple(self.vm.reg_read(reg) for reg in registres[:nombre])

    def lire_mot(self, adresse):
        return int.from_bytes(self.vm.mem_read(adresse, 4), "little")

    def liberer(self, cpu, pc, taille, donnees):
        adresse, = self.arguments(1)
        self.trace.append(("liberer", adresse, self.lire_mot(CONTEXTE + 0x28)))
        if adresse >= PREMIER:
            self.vm.mem_write(adresse + 0x20, pack("<I", 0))
        self.retour()

    def apres_detachement(self, cpu, pc, taille, donnees):
        adresse, = self.arguments(1)
        self.trace.append(("detacher", adresse, self.lire_mot(adresse + 0x20)))
        self.retour()

    def notifier(self, cpu, pc, taille, donnees):
        self.trace.append(("notifier", *self.arguments(2), self.vm.mem_read(DESCRIPTION + 0x11, 1)[0]))
        self.retour()

    def journal(self, cpu, pc, taille, donnees):
        self.trace.append(self.arguments(3))
        self.retour()

    def mesure(self, cpu, pc, taille, donnees):
        self.trace.append(("appel",))
        compteur, actif, facteur = self.apres_mesure
        self.vm.mem_write(COMPTEUR, pack("<I", compteur))
        self.vm.mem_write(ACTIF, bytes([actif]))
        self.vm.mem_write(FACTEUR, pack("<I", facteur))
        self.retour()

    def diviser(self, cpu, pc, taille, donnees):
        self.trace.append(("division", *self.arguments(4)))
        bas, haut, facteur, nul = self.arguments(4)
        assert nul == 0 and facteur != 0
        quotient = ((haut << 32) | bas) // facteur
        self.vm.reg_write(UC_ARM_REG_R0, quotient & 0xFFFFFFFF)
        self.vm.reg_write(UC_ARM_REG_R1, quotient >> 32)
        self.retour()

    def lecture(self, cpu, type_, adresse, taille, valeur, donnees):
        self.trace.append(("lecture", adresse, taille))

    def ecriture(self, cpu, type_, adresse, taille, valeur, donnees):
        self.trace.append(("ecriture", adresse, taille, valeur))


def verifier_listes(thumb, dll, associee):
    nom = "detacher_liste_associee" if associee else "detacher_liste_principale"
    modele = interface(dll, nom, None, c.POINTER(Contexte), c.POINTER(Rappels))
    adresse = 0x0021B214 if associee else 0x0021B1A6
    rng = Random(adresse)
    cas = tuple(product(range(14), (False, True), (False, True), range(32)))
    for longueur, avec_description, avec_associee, compteur in cas:
        zone = bytearray(rng.randbytes(ZONE_LISTES))
        trace = []
        noeuds = (Noeud * longueur)()
        lie = Liste()
        desc = Description(reference=rng.getrandbits(32), compteur_local=rng.getrandbits(32),
                           indicateur=rng.getrandbits(8))
        etat = (rng.getrandbits(32) & ~0xF8000000) | (compteur << 27)
        contexte = Contexte(etat, c.pointer(desc) if avec_description else None)
        touches = {c.addressof(noeud): PREMIER + i * PAS for i, noeud in enumerate(noeuds)}
        touches.update({c.addressof(desc): DESCRIPTION, c.addressof(lie): LISTE})

        def adresse_emulee(pointeur):
            return touches[c.cast(pointeur, c.c_void_p).value] if pointeur else 0

        for i in range(longueur - 1):
            noeuds[i].suivant = c.pointer(noeuds[i + 1])
        if longueur:
            if associee:
                lie.tete = c.pointer(noeuds[0])
            else:
                desc.tete = c.pointer(noeuds[0])
        if avec_associee:
            desc.liste_associee = c.pointer(lie)

        def mettre_en_ram():
            pack_into("<I", zone, 0x28, contexte.etat)
            pack_into("<I", zone, 0x50, adresse_emulee(contexte.description))
            decalage = DESCRIPTION - CONTEXTE
            zone[decalage + 0x11] = desc.indicateur
            pack_into("<I", zone, decalage + 0x14, desc.reference)
            pack_into("<III", zone, decalage + 0x1C, desc.compteur_local,
                      adresse_emulee(desc.tete), adresse_emulee(desc.liste_associee))
            pack_into("<I", zone, LISTE - CONTEXTE + 0x20, adresse_emulee(lie.tete))
            for i, noeud in enumerate(noeuds):
                pack_into("<I", zone, PREMIER - CONTEXTE + i * PAS + 0x20,
                          adresse_emulee(noeud.suivant))

        @LIBERER
        def liberer(_, pointeur):
            emplacement = touches[pointeur]
            trace.append(("liberer", emplacement, contexte.etat))
            if emplacement >= PREMIER:
                noeuds[(emplacement - PREMIER) // PAS].suivant = None

        @LIBERER
        def detacher(_, pointeur):
            trace.append(("detacher", touches[pointeur], adresse_emulee(desc.tete)))

        @NOTIFIER
        def notifier(_, reference, valeur):
            trace.append(("notifier", reference, valeur, desc.indicateur))

        mettre_en_ram()
        thumb.vm.mem_write(CONTEXTE, bytes(zone))
        thumb.trace.clear()
        thumb.executer(adresse, CONTEXTE)
        modele(c.byref(contexte), c.byref(Rappels(None, liberer, detacher, notifier)))
        mettre_en_ram()
        assert thumb.trace == trace, (adresse, longueur, compteur, thumb.trace, trace)
        assert thumb.vm.mem_read(CONTEXTE, len(zone)) == zone, (adresse, longueur, compteur)
    return adresse, len(cas)


def verifier_observation(thumb, dll):
    modele = interface(dll, "observer_trois_champs", c.c_bool, c.c_uint16, RAPPEL, c.c_void_p)
    trace = []

    @RAPPEL
    def journal(_):
        trace.append((0x21600002, 0x436, 1))

    for adresse, valeur, base, total in ((0x00219062, OBSERVATION, 0, 65536),
                                          (0x00219064, OBSERVATION_ALTERNATIVE, 0x0020D000, 4096)):
        for motif in range(total):
            trace.clear()
            thumb.trace.clear()
            thumb.vm.mem_write(valeur, pack("<H", motif))
            natif = thumb.executer(adresse, base)
            assert natif == modele(motif, journal, None) and thumb.trace == trace, (adresse, motif)
        yield adresse, total


def verifier_duree(thumb, dll):
    modele = interface(dll, "mesurer_duree", None, c.POINTER(Mesure), RAPPEL, c.c_void_p)
    rng = Random(0x002194E2)
    compteurs = (0, 1, 0x3FFFFFF, 0x4000000, 0x4000001, 0xFFFFFFFE, 0xFFFFFFFF)
    facteurs = (1, 2, 3, 65535, 32768, 1000000, 0xFFFFFFFF)
    cas = list(product(compteurs, compteurs, facteurs, ((0, 0), (1, 0), (1, 1))))
    cas += [(rng.getrandbits(32), rng.getrandbits(32), rng.randint(1, 0xFFFFFFFF), (1, 1))
            for _ in range(4096)]
    for avant, apres, facteur, (actif_avant, actif_apres) in cas:
        drapeau = (rng.randrange(256) & ~32) | (actif_avant << 5)
        nouveau = (rng.randrange(256) & ~32) | (actif_apres << 5)
        initial = rng.getrandbits(32)
        facteur_initial = rng.randrange(1, 0x100000000)
        etat = Mesure(avant, facteur_initial, initial, drapeau)

        @RAPPEL
        def mesurer(_):
            etat.compteur, etat.observation_active, etat.facteur_division = apres, nouveau, facteur

        thumb.trace.clear()
        thumb.vm.mem_write(COMPTEUR, pack("<I", avant))
        thumb.vm.mem_write(FACTEUR, pack("<I", facteur_initial))
        thumb.vm.mem_write(DUREE, pack("<I", initial))
        thumb.vm.mem_write(ACTIF, bytes([drapeau]))
        thumb.apres_mesure = apres, nouveau, facteur
        thumb.executer(0x002194E2)
        modele(c.byref(etat), mesurer, None)
        events = [("lecture", ACTIF, 1)]
        if actif_avant:
            events.append(("lecture", COMPTEUR, 4))
        events += [("appel",), ("lecture", ACTIF, 1)]
        if actif_apres:
            produit = ((apres - avant) & 0x3FFFFFF) * 1000000
            events += [("lecture", COMPTEUR, 4), ("division", produit & 0xFFFFFFFF, produit >> 32, facteur, 0),
                       ("ecriture", DUREE, 4, etat.duree)]
        assert thumb.trace == events, (avant, apres, facteur, thumb.trace, events)
        assert thumb.lire_mot(DUREE) == etat.duree
    return 0x002194E2, len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    assert sha256(source[0x5DC8:0x9FF4]).hexdigest() == (
        "589b43252b55de6bce855b9ba5dcf71e066e6461cf2e5fbb58aee3c91c631f7c"
    )
    thumb = ListesCompteursThumb(source)
    comptes = [verifier_listes(thumb, dll, associee) for associee in (False, True)]
    comptes.extend(verifier_observation(thumb, dll))
    comptes.append(verifier_duree(thumb, dll))
    for adresse, cas in comptes:
        print(f"0x{adresse:08X} : {cas} cas concordants")
    print(f"Total : {sum(cas for _, cas in comptes)} comparaisons exactes")


if __name__ == "__main__":
    main()
