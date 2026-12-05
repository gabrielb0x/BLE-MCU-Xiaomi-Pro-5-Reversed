# Paliers de récupération d’énergie

Sur le couple **BLE `2.7.0_0015` et MCU `0007`**, `energyRecovery` est un octet qui sélectionne un palier. Le récepteur moteur conserve les valeurs de 0 à 100 et borne à 100 au-delà. Il compare ensuite l’octet à deux seuils au lieu de multiplier la consigne de récupération par cet octet. [Relevés REA BLE et moteur](preuves-rea-classes-recuperation.json)

| Valeur brute | Batterie à 90 % ou moins | Batterie au-dessus de 90 % |
| --- | --- | --- |
| 0 à 30 | Faible | Faible |
| 31 à 60 | Moyen | Moyen |
| 61 à 100 | Fort | Même référence que le palier moyen |

À état identique, `0` et `30` choisissent la même référence non nulle dans ce sélecteur. `90` et `100` choisissent la même référence. Le palier sélectionné est une entrée de la régulation moteur. L’état de la batterie et les autres conditions de la régulation déterminent ensuite la récupération effective.

## Chemin suivi dans les binaires

- L’AppPatch reçoit un octet pour cette propriété, le copie dans le cache et le reprend dans le réglage de conduite. Aucune borne numérique n’apparaît dans les branches de copie observées à `0x0081A938`, `0x00826BA4` et `0x00811940`.
- Le récepteur moteur `0x5E9C` borne l’octet en `0x6C74–0x6C82`. La fonction `0x10B8` le relit au moment de la sélection, compare le niveau batterie à 90 et le réglage à 30 et 60. Un autre témoin change les valeurs internes choisies à seuils identiques. Une branche distincte sort du sélecteur avant toute lecture de la valeur de récupération.

Le banc Thumb parcourt les **256 valeurs possibles** de l’octet. Il vérifie **5 120 choix de référence**, avec des niveaux de batterie de part et d’autre du seuil et quatre valeurs du témoin interne, puis **256 passages** dans la branche qui quitte ce sélecteur. Tout se joue en RAM synthétique et s’arrête avant l’application du réglage par la régulation. Le comportement physique reste à mesurer. [Vérificateur](verifier_classes_recuperation.py)

```powershell
python analyse-mcu/verifier_classes_recuperation.py
```
