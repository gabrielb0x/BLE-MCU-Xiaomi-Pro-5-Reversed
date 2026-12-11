# Tensions des cellules et températures de diagnostic

Le paquet MCU `0007` contient deux lectures internes supplémentaires. Le BMS prépare les tensions de ses treize cellules et deux températures. Le MCU moteur peut relayer ces deux groupes vers le tableau de bord BLE. Il ajoute au second groupe une mesure provenant de sa propre chaîne thermique. Dans l’AppPatch étudié, le récepteur série ordinaire écarte les deux réponses.

## Préparation dans le BMS

La décompression de démarrage `0x0800352A` restaure la table parcourue par `0x0800783C`. La reconstruction locale à partir des octets du paquet donne ces deux entrées de type `0x100`, sans rappel associé.

| Groupe interne | Entrée de table | Descripteur | Zone de lecture |
| --- | --- | --- | --- |
| `0x49` | `0x20000974` | `0x2000088C` | 26 octets à `0x2000109E` |
| `0x4A` | `0x2000097C` | `0x200008A0` | 2 octets à `0x200000F9` |

Dans `0x0801537C`, la boucle `0x0801574E–0x0801576C` lit les treize demi-mots de la série commençant à `0x20000F10`. Elle les place dans la zone de lecture du groupe `0x49` en écrivant le poids fort d’abord.

La plage `0x0801576E–0x08015810` lit deux températures signées de huit bits en `0x20000044` et `0x20000045`. Elle copie les valeurs positives ou nulles. Pour chaque valeur négative `t`, elle conserve l’octet bas de `0x80 - t`. Le résultat est écrit dans la zone du groupe `0x4A`. L’association des deux octets avec l’emplacement physique des sondes reste ouverte. [Acquisition et publication des mesures du BMS](revue-fonctions-principales.md#télémétrie-et-publication-des-mesures) · [Relevés REA](preuves-rea-diagnostic-cellules-sondes.json)

## Relais dans le MCU moteur

La routine `0x5E9C` traite les demandes de la voie reliée au tableau de bord. Deux branches de lecture mettent en file les groupes correspondants sur la voie du BMS. Le moteur produit ensuite une réponse dans `0x5160` lorsqu’il reçoit le groupe batterie validé.

| Groupe côté tableau de bord | Mise en file vers le BMS | Réponse traitée et contenu |
| --- | --- | --- |
| `0x2E` | `0x6AF0 → 0x6B9A → 0x739A → 0x7878` demande le groupe `0x49`. | `0x5302–0x5304 → 0x53EC → 0x5748` copie la charge utile reçue dans la réponse de famille `0x64`. Pour le descripteur BMS de cette version, la charge utile conserve les 26 octets dans le même ordre. |
| `0x2F` | `0x6AF4 → 0x6B9C → 0x739C → 0x7890` demande le groupe `0x4A`. | `0x5306–0x5308 → 0x53EE → 0x57B6` recopie la charge utile et augmente sa longueur d’un octet. La réponse de famille `0x64` contient alors les deux octets BMS suivis de l’octet thermique du moteur. |

À `0x57F2–0x57F8`, le moteur ajoute l’octet bas de la mesure lissée en `0x200002A8`. Ce champ conserve la représentation signée tronquée sur huit bits. Les deux octets fournis par le BMS utilisent la conversion décrite plus haut. La branche recalcule la somme additive, met à jour l’index producteur à `0x582A` et laisse l’émission à la file consommée par `0x7E64`. [Origine de la mesure thermique du moteur](telemetrie-moteur.md#acquisition-et-conversion-des-trois-voies-thermiques-locales) · [Relevés REA](preuves-rea-diagnostic-cellules-sondes.json)

## Réception par l’AppPatch

Dans `0x00812476`, le contrôle de longueur à `0x008124BE–0x008124C4` précède la sélection des groupes. Pour la famille `0x64`, les comparaisons `0x008124CE–0x00812504` acceptent les groupes `0x20` à `0x29`, `0x35`, `0x36`, `0x50` et `0x51`. Les valeurs `0x2E` et `0x2F` atteignent `0x008124BC`, puis l’épilogue `0x00812118`. La vérification de la somme et les écritures de cache de cette branche se trouvent après la liste, à partir de `0x00812506`.

Le chemin décrit deux lectures intercartes. Aucune option d’activation dans Xiaomi Home n’a été établie. Le rejet est vérifié pour ce répartiteur de l’AppPatch local. L’utilisation éventuelle d’un autre chemin, d’un autre firmware ou d’une autre version de l’application reste ouverte. Les constats viennent des binaires et de la reconstruction de la table du BMS, sans mesure sur une trottinette. [Chemins de télémétrie côté BLE](../analyse-ble/telemetrie-sortante.md) · [Relevés REA](preuves-rea-diagnostic-cellules-sondes.json)
