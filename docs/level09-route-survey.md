# Level09 source preparation

`level.09` is campaign index8, the stage following Level08. This is a source
inventory for the next durable entry, not an earned visit or a simulated route.
`tools/survey_level09_route.mjs` writes the hashed inputs, relevant zones,
moving tracks, collision bounds, enemy records, pickups and parsed Normal rules
to `evidence/browser/level09-source-survey.json`. No live profile is accessed.

Entry is `[-2299.582031,-1217.308350,6760.452148]`, yaw23862. The static-only
floor query finds material0 at the authored Y with normalY0.995814. There are
4,981 material0 and18 material1 collision triangles. The query deliberately
omits moving/posed proxies and does not execute initialization scripts, so it
does not predict the first player animation or prove a route is safe.

The Normal source filters select nine enemy records and78 pickups:70 single
coins, two ten-coin items, one25-health item, one glove, two freezes, one random
item and one speed item. The fixed coin value is therefore90, matching the
progression metadata; counting only coin placements would miss the two10-coin
items. No checkpoint pickup is authored for Normal. These are placement counts,
not observed collections. The metadata is not evidence that90 coins are
required to enter or exit; the separate EXTRA unlock checks main+bonus totals
across regular stages. The source has20 moving records and25
proxies, with alternate difficulty sets for the ascending platforms.

The Normal initial program resumes `podest10/20/30/40/70/80`; the alternating
20/40/80 set starts after80 script frames. Their tracks contain160 frames and
145 units of vertical travel. Initial static geometry alone cannot establish
their future landing heights.

## Source route constraints

| Feature | Source location and timing |
| --- | --- |
| First TNT | `zone_tnt1`, X−3003..−2918, Z5250..5342; one-shot20 damage and proxy explosion. |
| Trap0/2 | Standing on the owner resumes its track after7 script frames, explodes after31. The third trap resumes after30 and explodes after34. |
| Bonus portal | X−1336..−1227, Z226..350, Y427..832; `vBonus("bonus.09")` after5 frames. |
| Collapsing bridge | Entry X1298..1774, Z404..880; scripted camera changes to angle300/dist400/origin400/target80. Its first support explodes after10 frames, sections1–8 after35/60/85/100/125/155/185/205 and final supports after235. |
| Bridge camera reset | X2793..3221, Z−270..493; angle0/dist200/origin200/target60. |
| Timed ledge1 | X3764..4145, Z−1752..−1252; motion/TNT after50 frames, ledge explosion after75. |
| Timed ledge2 | X3105..3583, Z−1287..−568; motion/TNT after150 frames, ledge explosion after175. |
| Electric cycle | Both emitters switch off after50 frames and restart through a180-frame boolean cycle. |
| Bomb ring | Eight stages; next stage after50 frames, companion emitter after25. |
| Finish | X5521..5649, Z−4029..−3929, Y2873..3107; `vNext("Snowbord.22")` after5 frames. The campaign dispatch, not this label alone, determines the following stage. |

Zone membership uses the original hero reference point, including its Y offset.
Four logical ticks correspond to one script frame. These are source-derived
delays and volumes; none are a measured live traversal or reaction margin.

## Conditional defines are global

The source places repeated timing definitions under `SKILL23`, `SKILL1` and
`SKILL0`. The original parser `00441df0` nevertheless calls `00441410` for
every define without checking the active mask. `00441410` replaces an earlier
case-insensitive name; `00441610` expands that current table when a rule is
parsed. Difficulty masks attach to action rules, not macro definitions.
Consequently the later hazard rules use the last definition, including the
7/31 trap timing,180-frame electric period and50-frame bomb period above.
Using the apparent Normal block's values would misread the shipped behavior.
This conclusion is static executable inspection, not an independent new
runtime timing comparison or a justification to rebalance the game.

The bridge references undefined delay token `trap3`. The native action parser
uses CRT `atoi`, yielding zero; the existing port retains that behavior. The
scene's actual movement/body collision, hazard phases, bonus return and earned
finish still require subsequent bounded planning and live playthroughs.
