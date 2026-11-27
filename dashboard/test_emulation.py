"""Recette du catalogue, des bornes et des trois scénarios Thumb/C."""

from concurrent.futures import ThreadPoolExecutor
import json
from unittest import TestCase, main
from unittest.mock import patch

from dashboard.emulation import catalogue, executer


class TestEmulation(TestCase):
    def test_catalogue(self):
        scenarios = catalogue()
        self.assertEqual([s["id"] for s in scenarios],
                         ["ble-trajet", "bms-cellules", "moteur-thermistance"])
        for s in scenarios:
            for champ in s["champs"]:
                self.assertLessEqual(champ["min"], champ["defaut"])
                self.assertLessEqual(champ["defaut"], champ["max"])
        scenarios[0]["champs"][0]["defaut"] = -1
        self.assertEqual(catalogue()[0]["champs"][0]["defaut"], 73)

    def test_rejette_entrees_invalides_avant_chargement(self):
        cas = (
            ("inconnu", {}),
            ("ble-trajet", None),
            ("ble-trajet", {"adresse": 0x00817898}),
            ("ble-trajet", {"duree": 41}),
            ("ble-trajet", {"duree": True}),
            ("ble-trajet", {"vitesse": 12.5}),
            ("ble-trajet", {"batterie": 101}),
            ("bms-cellules", {"cellule": 0}),
            ("bms-cellules", {"mesure": -1}),
            ("moteur-thermistance", {"voie": 4}),
            ("moteur-thermistance", {"resistance": 300001}),
        )
        with patch("dashboard.emulation._unicorn") as moteur:
            for identifiant, valeurs in cas:
                with self.subTest(id=identifiant, valeurs=valeurs):
                    with self.assertRaises(ValueError):
                        executer(identifiant, valeurs)
            moteur.assert_not_called()

    def verifier_reponse(self, resultat):
        self.assertTrue(resultat["concordant"])
        graphique = resultat["graphique"]
        self.assertEqual(sorted(set(graphique["x"])), graphique["x"])
        for serie in graphique["series"]:
            self.assertEqual(len(serie["valeurs"]), len(graphique["x"]))
        self.assertEqual(graphique["series"][-2]["valeurs"], graphique["series"][-1]["valeurs"])
        for m in resultat["mesures"]:
            self.assertEqual(m["thumb"], m["c"])
        json.dumps(resultat, allow_nan=False)

    def test_scenarios_par_defaut_avec_appels_concurrents(self):
        identifiants = [scenario["id"] for scenario in catalogue()]
        with ThreadPoolExecutor(max_workers=3) as groupe:
            resultats = list(groupe.map(executer, identifiants, [{} for _ in identifiants]))
        for identifiant, resultat in zip(identifiants, resultats, strict=True):
            self.assertEqual(resultat["id"], identifiant)
            self.verifier_reponse(resultat)

    def test_trajet_se_deplace_et_sarrete(self):
        marche = executer("ble-trajet", {"vitesse": 32, "duree": 40})
        self.verifier_reponse(marche)
        self.assertEqual(marche["cas"], 4040)
        self.assertGreater(marche["mesures"][0]["thumb"], 0)
        self.assertAlmostEqual(marche["graphique"]["x"][-1], 40.4)
        arret = executer("ble-trajet", {"vitesse": 0, "duree": 6, "batterie": 0})
        self.verifier_reponse(arret)
        self.assertEqual(arret["mesures"][1]["thumb"], 0.5)
        self.assertEqual(arret["graphique"]["series"][0]["valeurs"], [0.0] * 7)

    def test_bms_corrige_la_cellule_nulle(self):
        cas = executer("bms-cellules", {"tension": 3700, "ecart": 0, "cellule": 13, "mesure": 0})
        self.verifier_reponse(cas)
        self.assertEqual(cas["graphique"]["series"][0]["valeurs"][-1], 0)
        self.assertEqual(cas["graphique"]["series"][1]["valeurs"][-1], 300)
        self.assertEqual(cas["mesures"][2]["thumb"], 300)
        self.assertEqual(cas["mesures"][4]["thumb"], 13)
        self.assertEqual(cas["mesures"][5]["thumb"], 1)

    def test_tables_et_saturations_thermiques(self):
        for voie, minimum, maximum, noeuds in ((1, -40, 124, 42), (2, -40, 140, 46), (3, -28, 78, 54)):
            with self.subTest(voie=voie):
                cas = executer("moteur-thermistance", {"voie": voie, "resistance": 0})
                self.verifier_reponse(cas)
                valeurs = cas["graphique"]["series"][0]["valeurs"]
                self.assertEqual((valeurs[0], valeurs[-1]), (maximum, minimum))
                self.assertEqual(cas["mesures"][1]["thumb"], noeuds)


if __name__ == "__main__":
    main()
