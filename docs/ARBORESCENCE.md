# Arborescence du dépôt

| Emplacement | Contenu |
| --- | --- |
| [docs/](.) | Guide de fonctionnement, synthèse technique, audit défensif et historique des lots. |
| [analyse-ble/](../analyse-ble/README.md) | Rapports, pseudo-C, inventaires et relevés REA du BLE. L’analyse distingue l’AppPatch et les deux blocs lisibles du RomPatch. |
| [analyse-mcu/](../analyse-mcu/README.md) | Rapports, pseudo-C, inventaires et relevés REA du MCU. L’image principale correspond à la batterie et l’image secondaire au moteur. |
| [dashboard/](../dashboard) | Serveur et interface du banc d’émulation, avec leurs tests. |
| [tools/](../tools) | Outils de maintenance, dont le contrôle des chemins locaux dans les relevés. |
| [suivi-reverse.tsv](../suivi-reverse.tsv) | Adresses revues ou comparées et références vers les rapports qui les documentent. |
| [actualiser_progression.py](../actualiser_progression.py) | Génère les deux tableaux de progression à partir des index et du suivi. |

Dans les dossiers d’analyse, le rapport Markdown présente les résultats et relie le pseudo-C, le vérificateur et les relevés qui s’appliquent au lot. Les sous-dossiers de décompilation conservent leurs propres index pour retrouver les sorties du décompilateur par adresse.

Après un lot, ajouter les entrées au fichier de suivi, puis lancer les deux commandes depuis la racine.

```sh
python actualiser_progression.py
python actualiser_progression.py --check
python tools/verifier_confidentialite.py
```

Le contrôle de confidentialité signale les chemins locaux sans les afficher. Pour normaliser les champs connus d’un nouveau relevé, lancer `python tools/verifier_confidentialite.py --nettoyer chemin/du/releve.json`, puis vérifier le diff avant publication.
