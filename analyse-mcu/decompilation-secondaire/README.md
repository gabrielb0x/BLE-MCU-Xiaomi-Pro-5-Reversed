# MCU secondaire · Référentiel de décompilation

Cet export couvre les **147 entrées** reconnues dans l’image `SZMC-ES-ZM-0283M`. Il contient 133 rendus C de Ghidra 12.1.3 et 14 contrats décrivant les opérations série, de persistance et de redémarrage observées. La fonction `0x5E9C`, décompilée lors d’une passe supplémentaire après expiration du premier délai, figure sous forme de contrat.

L’image commence à l’offset `0x19880` du paquet MCU 0007. Pour convertir une adresse d’exécution Thumb (bit 0 effacé) en offset du paquet, ajouter `0x19880`. L’empreinte SHA-256 de cette image est `e655f3d61d4995b34294b87ca54d0b2b03ec523018d41e9be80e6bdc8527f4b6`.

| Ce que tu cherches | Fichier |
| --- | --- |
| Adresse, identifiant, état du rendu et numéro de ligne | [Index des 147 entrées](index.tsv) |
| Démarrage, expansion RAM, acquisition et temporisateurs | [0000–1FFF](0000-1fff.c) |
| Mesures, états et routines périphériques | [2000–3FFF](2000-3fff.c) |
| Supervision périodique, interruptions et files série | [4000–5FFF](4000-5fff.c) |
| Émission série, fonctions mathématiques et calendrier logiciel | [6000–7FFF](6000-7fff.c) |
| Bibliothèque, persistance et boucle d’application | [8000–9FFF](8000-9fff.c) |
| Structures, noms explicites et fonctions revues manuellement | [Pseudo-C annoté](../image_secondaire_pseudo.c) · [Rapport de l’image secondaire](../image-secondaire.md) |
| Divisions, arithmétique flottante et trois entrées Thumb supplémentaires | [Runtime reconstruit et vérifié](../runtime-secondaire.md) |
| Production des blocs moteur et batterie, vitesse, niveau et statut | [Télémétrie moteur](../telemetrie-moteur.md) · [C des calculs](../image_secondaire_telemetrie.c) |

Des identifiants comme `FUN_0000xxxx` et `DAT_0000xxxx` désignent des adresses inférées par Ghidra. Les types `undefined1`, `undefined2` et `undefined4` représentent respectivement des unités de 1, 2 et 4 octets dont le type source reste inconnu. Les appels indirects et les avertissements du décompilateur signalent des portions à interpréter avec le désassemblage. Les fichiers de plages s’utilisent comme références de lecture. Le C annoté est la version dont les modèles ont été comparés aux instructions originales.
