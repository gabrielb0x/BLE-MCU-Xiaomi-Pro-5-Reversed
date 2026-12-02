# Suivi du reverse

Après chaque lot de reverse, enregistrer les entrées nouvellement documentées ou comparées dans `suivi-reverse.tsv` avec leur référence. Recalculer le tableau de `README.md` avec `python actualiser_progression.py` et le vérifier avec `python actualiser_progression.py --check`.

Les mêmes commandes synchronisent le tableau de `README.en.md`. Avant de publier de nouveaux relevés REA, contrôler leurs métadonnées avec `python tools/verifier_confidentialite.py`. Les rapports publics utilisent des chemins relatifs au dépôt.
