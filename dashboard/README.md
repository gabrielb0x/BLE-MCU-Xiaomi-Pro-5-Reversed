# Banc d’émulation Xiaomi 5 Pro

Depuis la racine du dépôt, lancer `python -m dashboard.serveur` puis ouvrir [le banc d’émulation local](http://127.0.0.1:8765/). `--port` permet de choisir un autre port. Le premier scénario peut prendre quelques secondes pendant la compilation du pseudo-C.

Le serveur utilise Python 3.10 ou supérieur, Unicorn 2 et Zig. Pour la compilation, il cherche `PRO5_ZIG`, puis un exécutable `zig` dans le chemin système. Il peut aussi réutiliser le compilateur et les dépendances Unicorn du dossier temporaire des vérifications REA sur cette machine. Placer les binaires `.bin` d’origine à la racine du clone. [Versions et empreintes](../README.md#entrées-locales)

| Scénario | Entrées | Ce que montre le graphique |
| --- | --- | --- |
| Trajet et autonomie BLE | Niveau de batterie, vitesse lue et nombre de passages | Distance publiée aux instants nominaux. Chaque trace rejoue la fonction de trajet native et le pseudo-C. Les appels d’historique et de stockage sont simulés. |
| Résumé des cellules | Mesure de base, écart, indice et lecture d’une cellule choisie | Treize lectures brutes et leurs valeurs après correction. Le tableau compare le résumé, les indices des extrêmes et leurs valeurs. |
| Courbes de thermistance | Voie et résistance dans l’échelle interne | Interpolation des trois tables du MCU moteur, avec la température au point demandé dans le tableau. |

Les trois scénarios lisent les images vérifiées par SHA-256 et comparent les résultats à du pseudo-C compilé. Le curseur sous le graphique sélectionne un point. Le bouton de lecture fait défiler les points déjà calculés. Les entrées synthétiques et les registres simulés restent dans le processus local. Le tableau de progression lit les mêmes index et le même suivi que le README du dépôt.

Pour relancer les tests des scénarios, exécuter `python -m unittest dashboard.test_emulation -v`. [Trajet BLE](../analyse-ble/trajet.md) · [Cellules BMS](../analyse-mcu/revue-fonctions-principales.md#des-lectures-individuelles-au-contrôle-de-démarrage) · [Voies thermiques moteur](../analyse-mcu/telemetrie-moteur.md#acquisition-et-conversion-des-trois-voies-thermiques-locales)
