# Amorce et évolution de l’estimation BMS

Ce lot relie les extrêmes des treize cellules et le minimum thermique à l’estimation de démarrage de l’image DEPRD5C. Il couvre aussi l’application périodique d’une contribution et son compteur de courant faible. [Mesures de cellule et intégration du courant](revue-fonctions-principales.md) · [Pseudo-C de l’amorce et de la contribution](amorce_bms.c)

## De la qualification à l’estimation

`0x08014470` appelle la progression `0x08013894` en modes 0 et 1. La demande de reprise relance la phase initiale quand elle vaut exactement 1. Le premier passage réinitialise le contexte puis demande le chargement des données initiales, via `0x08010C70` et `0x08011038`. Il passe ensuite à la qualification.

| Phase | Évolution observée |
| --- | --- |
| 1 | Le compteur d’attente est un demi-mot. Après 51 passages, la routine le remet à zéro et interroge la qualification `0x080064C0`. Une réponse favorable efface le compteur d’échecs et le drapeau de repli, puis passe en phase 2. La dixième réponse défavorable pose le drapeau de repli et passe directement en phase 3. |
| 2 | Après 101 passages, remet le compteur d’attente à zéro et passe en phase 3. |
| 3 | `0x08008FC0` applique l’estimation et les données initiales. La progression passe en phase 4. |
| 4 | Publie le marqueur de progression terminée. |

Un numéro de phase hors plage revient à zéro. La reprise remet à zéro la phase et le marqueur de fin avant le traitement du passage en cours. Les valeurs 51 et 101 sont des nombres d’appels de la routine. Le calcul de l’attente conserve le rebouclage naturel du demi-mot.

## Publication de l’estimation initiale

`0x08008FC0` pose l’indicateur de publication via `0x08012FF8` et l’efface à la fin. Si le drapeau lu par `0x0800AE90` vaut zéro, `0x0800AECC` et `0x0800AEE8` copient respectivement le maximum et le minimum de cellule depuis le résumé `0x20000F95` vers deux champs miroirs. L’estimation suit quatre opérations.

1. `0x080103EC` convertit chacun des deux extrêmes à l’aide de la table de tensions.
2. `0x0801036C` combine les deux estimations. `0x08013098` publie ce résultat signé.
3. `0x0800AF58` lit le minimum thermique et le recopie sous forme de demi-mot signé dans son miroir. `0x0801017C` corrige l’estimation selon cette température.
4. `0x080130E4` publie l’estimation corrigée bornée entre 0 et 10 000.

Si le drapeau lu par `0x0800AE90` est non nul, les deux publications reçoivent 5 000 et les trois miroirs conservent leur contenu précédent. Cette règle s’applique même lorsque le drapeau vaut 2. [Conversions et correction thermique](revue-fonctions-principales.md#correction-thermique-dune-estimation)

La routine reprend ensuite trois groupes du bloc initial `0x20001359`. Chaque groupe possède son propre indicateur et son propre repli. Pour ces groupes, le repli exige que l’indicateur vaille exactement 1.

| Indicateur de groupe | Accesseurs des données | Champs dans le bloc de sortie `0x2000128B` | Valeurs de repli |
| --- | --- | --- | --- |
| `0x0800AE38`, source +7 | `0x0800ABA4` et `0x0800ABB0` | Deux mots aux offsets +4, +8 | 0, 0 |
| `0x0800AE2C`, source +0x10 | `0x0800ABBC`, `0x0800ABC8`, `0x0800AB98` | Un mot à +0x0C, un demi-mot à +0x22 et un mot à +0x10 | 0, 0, 0 |
| `0x0800AE44`, source +0x17 | `0x0800ABD4` puis `0x0800ABE0` | Un demi-mot à +0x20 et un octet à +0x2B | 1 000, 0 |

L’attribution précise de chaque champ à une mesure physique reste ouverte. La comparaison commence après chargement des données initiales en RAM.

## Application périodique d’une contribution

La routine `0x08010A64` reçoit une contribution signée par pointeur. `0x0800AD90` relit l’estimation intermédiaire et `0x08012E5C` publie la nouvelle valeur au même emplacement. Une copie est aussi écrite à `0x2000128B+0x18`. Le calcul additionne avec saturation signée sur 32 bits avant les seuils applicatifs suivants.

- Lorsque la précédente valeur est inférieure ou égale à 99 400 et que la somme dépasse 99 400, le résultat reste à 99 400 pour ce passage.
- Sinon, le résultat est borné à [−50 000, 100 000].

Le compteur de courant faible est indépendant de cette borne. La magnitude du courant filtré lu par `0x0801854C` est traitée sur 32 bits. Sa limite signée est protégée avant comparaison.

| Magnitude interne du courant | Effet sur le compteur |
| --- | --- |
| Inférieure à 100 | Incrémente avec saturation à `UINT32_MAX`. |
| De 100 à 199 | Soustrait 100, avec plancher à zéro. |
| 200 ou plus | Remet à zéro. |

La routine d’estimation périodique `0x080083B8` appelle ce calcul dans plusieurs branches, dont le passage à l’état intermédiaire 3. Une branche dans cet état continue à appliquer la contribution lorsque le compteur reste inférieur à 36 000 et qu’une seconde mesure interne reste inférieure à 3 600. La durée physique de ces passages et l’échelle de courant restent à établir. Le C compare l’effet de `0x08010A64` lorsque les valeurs relues restent stables pendant l’appel.

## Comparaison avec le Thumb

| Entrée | Cas exacts |
| --- | ---: |
| `0x08008FC0`, estimation et copie des trois groupes | 2 592 |
| `0x08013894`, progression et ordre des appels | 1 890 |
| `0x08010A64`, contribution et compteur de courant faible | 2 653 |

Les essais comparent 6 144 octets de RAM par passage et vérifient la pose puis la levée de l’indicateur de publication. Les campagnes couvrent les drapeaux à 0, 1 et 2, les cas de repli, les frontières de température et de tension, les rebouclages des compteurs et les extrêmes d’entiers signés. L’amorce de calcul et l’application de la contribution exécutent tous leurs sous-appels natifs. Dans le test de progression, le chargement, la réinitialisation et l’application sont interceptés pour comparer leurs appels. Le contrôle `0x080064C0` s’exécute en Thumb. [Relevés REA](preuves-rea-amorce-bms.json) · [Vérificateur](verifier_amorce_bms.py)
