"""Comparer la conversion décimale du runtime BLE sur des nombres finis."""

from decimal import Decimal, ROUND_DOWN, ROUND_HALF_EVEN, ROUND_UP, localcontext
from fractions import Fraction
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn.arm_const import UC_ARM_REG_R2

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique, PILE


RAM = 0x00200000
SORTIE = RAM + 0x100
TAMPON = RAM + 0x200
ENTREE = RAM + 0x300
MODES = (-1, 0, 1)
BIAIS = 16383


def arrondir_normalise(valeur, mode):
    """Représenter une fraction positive avec 64 bits de significande."""
    exposant = valeur.numerator.bit_length() - valeur.denominator.bit_length()
    if valeur < Fraction(2) ** exposant:
        exposant -= 1
    significande = valeur * Fraction(2) ** (63 - exposant)
    quotient, reste = divmod(significande.numerator, significande.denominator)
    double_reste = 2 * reste
    pair = double_reste == significande.denominator and quotient & 1
    if (mode > 0 and reste) or (mode == 0 and
                               (double_reste > significande.denominator or pair)):
        quotient += 1
    if quotient == 1 << 64:
        quotient >>= 1
        exposant += 1
    mots = (exposant + BIAIS, quotient >> 32, quotient & 0xFFFFFFFF)
    return mots, quotient * Fraction(2) ** (exposant - 63)


def lire_retour_normalise(natif, adresse, *arguments):
    resultat = natif.executer(adresse, True, *arguments)
    return resultat & 0xFFFFFFFF, resultat >> 32, natif.cpu.reg_read(UC_ARM_REG_R2)


def verifier_conversion(natif):
    rng = Random(0x00834440)
    motifs = [0, 1, 2, (1 << 52) - 1, 1 << 52, (1 << 52) + 1, 0x7FEFFFFFFFFFFFFF]
    motifs += [(rng.randrange(0x7FF) << 52) | rng.getrandbits(52) for _ in range(1024)]
    motifs += [motif | (1 << 63) for motif in motifs]
    for motif in motifs:
        bas, haut = unpack("<II", pack("<Q", motif))
        valeur = abs(Fraction(unpack("<d", pack("<Q", motif))[0]))
        signe = (motif >> 63) << 31
        if valeur:
            mots, representee = arrondir_normalise(valeur, 0)
            assert representee == valeur
            attendu = mots[0] | signe, mots[1], mots[2]
        else:
            attendu = (signe, 0, 0)
        assert lire_retour_normalise(natif, 0x00834440, haut, bas, 0, 0) == attendu
    return len(motifs)


def verifier_operations(natif, adresse, division):
    rng = Random(adresse)
    for mode in MODES:
        for i in range(1024):
            if i < 16:
                bornes = (1 << 63, (1 << 63) + 1, (1 << 64) - 2, (1 << 64) - 1)
                a, b = Fraction(bornes[i % 4]), Fraction(bornes[i // 4])
            else:
                a = Fraction((1 << 63) | rng.getrandbits(63)) * Fraction(2) ** rng.randrange(-100, 101)
                b = Fraction((1 << 63) | rng.getrandbits(63)) * Fraction(2) ** rng.randrange(-100, 101)
            mots_a, a_exact = arrondir_normalise(a, 0)
            mots_b, b_exact = arrondir_normalise(b, 0)
            assert (a, b) == (a_exact, b_exact)
            natif.cpu.mem_write(ENTREE, pack("<III", *mots_a))
            natif.cpu.mem_write(TAMPON, pack("<III", *mots_b))
            attendu, _ = arrondir_normalise(a / b if division else a * b, mode)
            resultat = lire_retour_normalise(natif, adresse, ENTREE, TAMPON, mode, 1)
            assert resultat == attendu
            assert natif.cpu.mem_read(ENTREE, 12) == pack("<III", *mots_a)
            assert natif.cpu.mem_read(TAMPON, 12) == pack("<III", *mots_b)
    return len(MODES) * 1024


def modeliser_puissance(exposant, mode):
    quotient = (exposant + 27) // 55
    reste = exposant - 55 * quotient
    petit = grand = Fraction(1)
    for i in range(5):
        if abs(reste) & (1 << i):
            _, petit = arrondir_normalise(petit * 10 ** (1 << i), mode)
    for i in range(4):
        if quotient & (1 << i):
            _, facteur = arrondir_normalise(Fraction(10 ** (55 << i)), mode)
            _, grand = arrondir_normalise(grand * facteur, mode)
    return arrondir_normalise(grand / petit if reste < 0 else grand * petit, mode)[0]


def verifier_puissances(natif):
    # La première table est exacte. La seconde fournit la valeur la plus
    # proche et un mot indiquant le côté de l'arrondi originel.
    for i in range(5):
        attendu, valeur = arrondir_normalise(Fraction(10 ** (1 << i)), 0)
        assert valeur == 10 ** (1 << i)
        assert unpack("<III", natif.cpu.mem_read(0x00836C60 + i * 12, 12)) == attendu
    for i in range(4):
        exact = Fraction(10 ** (55 << i))
        attendu, valeur = arrondir_normalise(exact, 0)
        correction = (valeur > exact) - (valeur < exact)
        assert unpack("<IIIi", natif.cpu.mem_read(0x00836C9C + i * 16, 16)) == (*attendu, correction)

    for mode in MODES:
        for exposant in range(341):
            natif.cpu.mem_write(SORTIE - 4, b"\xA5" * 20)
            retour = natif.executer(0x0082A6B8, False, SORTIE, exposant, mode, 0)
            resultat = unpack("<III", natif.cpu.mem_read(SORTIE, 12))
            attendu = modeliser_puissance(exposant, mode)
            assert resultat == attendu and retour == resultat[0]
            assert natif.cpu.mem_read(SORTIE - 4, 4) == b"\xA5" * 4
            assert natif.cpu.mem_read(SORTIE + 12, 4) == b"\xA5" * 4
            e, haut, bas = resultat
            erreur = Fraction((haut << 32) | bas) - Fraction(10 ** exposant) * Fraction(2) ** (BIAIS + 63 - e)
            if mode == 0:
                assert abs(erreur) < 1
            elif mode < 0:
                assert -5 < erreur <= 0
            else:
                assert 0 <= erreur < 4
    return 341 * len(MODES)


def chiffres_decimaux(nombre, precision, mode, arrondi):
    exact = abs(Decimal.from_float(nombre))
    if not exact:
        return ((-precision - 1, 0, 1), b"") if mode else ((0, precision, 0), b"0" * precision)

    direction = ROUND_HALF_EVEN
    if arrondi:
        monter = (arrondi == 1 and nombre > 0) or (arrondi == 2 and nombre < 0)
        direction = ROUND_UP if monter else ROUND_DOWN
    if mode:
        arrondi_fixe = exact.quantize(Decimal(1).scaleb(-precision), rounding=direction)
        if not arrondi_fixe:
            return (-precision - 1, 0, 1), b""
        chiffres = bytes(v + 48 for v in arrondi_fixe.as_tuple().digits)
        if len(chiffres) <= 17:
            return (arrondi_fixe.adjusted(), len(chiffres), 1), chiffres
        precision = 17

    quantum = Decimal(1).scaleb(exact.adjusted() - precision + 1)
    arrondi_significatif = exact.quantize(quantum, rounding=direction)
    exposant = arrondi_significatif.adjusted()
    arrondi_significatif = arrondi_significatif.quantize(Decimal(1).scaleb(exposant - precision + 1))
    chiffres = bytes(v + 48 for v in arrondi_significatif.as_tuple().digits)
    return (exposant, len(chiffres), 0), chiffres


def verifier_chiffres(natif):
    rng = Random(0x00829770)
    nombres = [0., -0., .125, 1.25, 9.99, 9.9999, 999.99, .0001234, .025, .05, .1, .3, 1e-12, 1e8]
    nombres += [rng.uniform(-1e4, 1e4) for _ in range(128)]
    nombres += [rng.uniform(-1, 1) * 10 ** rng.randrange(-10, 1) for _ in range(128)]
    nombres += [i / 8 for i in range(-32, 33)]
    nombres += [-v for v in nombres]
    variantes = [(nombres, (1, 2, 3, 6, 9, 15, 17), 0),
                 (nombres, (0, 1, 2, 3, 6), 1)]
    grands = [1e8, -1e8, 1e16, -1e16, 1e17, -1e17, 987654321.125, -987654321.125,
              1234.125, -1234.125, .125, -.125, .01, -.01]
    variantes.append((grands, (6, 8, 12, 17), 1))
    nombre_cas = 0
    avec_repli = 0
    with localcontext() as contexte:
        contexte.prec = 120
        for suite, precisions, mode in variantes:
            for nombre in suite:
                for precision in precisions:
                    for arrondi in range(4):
                        source = pack("<d", nombre)
                        natif.cpu.mem_write(ENTREE, source)
                        natif.cpu.mem_write(PILE, pack("<I", mode))
                        natif.cpu.mem_write(SORTIE - 4, b"\xA5" * 20)
                        natif.cpu.mem_write(TAMPON - 4, b"\xA5" * 32)
                        retour, initial, final = natif.executer_etat(
                            0x00829770, False, (arrondi << 22) | 2, SORTIE, TAMPON, ENTREE, precision)
                        meta, chiffres = chiffres_decimaux(nombre, precision, mode, arrondi)
                        assert unpack("<iii", natif.cpu.mem_read(SORTIE, 12)) == meta
                        assert natif.cpu.mem_read(TAMPON, len(chiffres) + 1) == chiffres + b"\0"
                        attendu = SORTIE if nombre else (0 if mode else precision)
                        assert retour == attendu
                        assert natif.cpu.mem_read(SORTIE - 4, 4) == b"\xA5" * 4
                        assert natif.cpu.mem_read(SORTIE + 12, 4) == b"\xA5" * 4
                        assert natif.cpu.mem_read(TAMPON - 4, 4) == b"\xA5" * 4
                        assert natif.cpu.mem_read(TAMPON + 18, 10) == b"\xA5" * 10
                        assert natif.cpu.mem_read(ENTREE, 8) == source
                        assert final in (initial, initial | 0x10)
                        nombre_cas += 1
                        avec_repli += int(mode == 1 and meta[2] == 0)
    return nombre_cas, avec_repli


if __name__ == "__main__":
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    natif = AppPatchNumerique(extract_app_patch(source))
    natif.cpu.mem_map(RAM, 0x10000)
    print("Conversions binary64 concordantes", verifier_conversion(natif))
    print("Divisions normalisées concordantes", verifier_operations(natif, 0x00834938, True))
    print("Multiplications normalisées concordantes", verifier_operations(natif, 0x00834962, False))
    print("Puissances de dix concordantes", verifier_puissances(natif))
    cas, replis = verifier_chiffres(natif)
    print(f"Conversions décimales concordantes {cas}, dont {replis} replis à 17 chiffres")
