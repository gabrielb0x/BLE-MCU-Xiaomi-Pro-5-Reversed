# Vérification de REA au démarrage

Au début de chaque nouvelle tâche dans ce dépôt, vérifier REA une fois avant de commencer le travail demandé. Comparer `rea --version` à la version stable publiée par le registre npm officiel avec `npm view rea-agents dist-tags.latest --json --registry https://registry.npmjs.org --fetch-retries=0 --fetch-timeout=10000`.

Si une version stable plus récente est disponible, mettre à jour l’installation qui fournit la commande `rea` avec `rea update`. Sur Windows, si l’outil renvoie `unknown-install-method`, retrouver le dossier de la commande avec `Get-Command rea`. Pour l’installation dans `%LOCALAPPDATA%/Programs/REA`, vérifier que ce dossier contient le manifeste `node_modules/rea-agents/package.json` de la version installée, puis utiliser `npm install --global --prefix <préfixe> --ignore-scripts --registry https://registry.npmjs.org rea-agents@<version-vérifiée>`.

Après la mise à jour, vérifier la version du CLI et celle d’un nouveau serveur MCP REA. Vérifier la copie locale du skill et, si nécessaire, prévisualiser puis appliquer sa mise à jour via le plan REA ciblé sur Codex. Si la session en cours garde un serveur précédent, utiliser le CLI vérifié pour poursuivre la tâche. Si le registre est inaccessible ou que la mise à jour échoue, signaler le résultat et utiliser la version locale fonctionnelle.

# Suivi du reverse

Analyser uniquement la Xiaomi Electric Scooter 5 Pro par défaut. Inclure un autre modèle seulement sur demande explicite.

Après chaque lot de reverse, enregistrer les entrées nouvellement documentées ou comparées dans `suivi-reverse.tsv` avec leur référence. Recalculer le tableau de `README.md` avec `python actualiser_progression.py` et le vérifier avec `python actualiser_progression.py --check`.

Les mêmes commandes synchronisent le tableau de `README.en.md`. Avant de publier de nouveaux relevés REA, contrôler leurs métadonnées avec `python tools/verifier_confidentialite.py`. Les rapports publics utilisent des chemins relatifs au dépôt.

# Publication des changements

À la fin de chaque tâche qui modifie ce dépôt, vérifier le résultat, committer les changements de la tâche et pousser le commit vers la branche distante suivie. Garder les changements sans rapport hors du commit et signaler tout échec du push.
