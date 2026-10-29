# Original enemy floor misses

The floor branch is at the end of0040b420, after animation and cooldown work.
It runs on quarter-zero ticks. Ordinary actors with `UseGravity` query their
current XYZ raised16 units, mask1 and additional offset0. They replace Y only
when00444d60 reports a floor. A miss leaves Y unchanged and is not an error.

Flying type1 actors query their current XYZ without the16-unit raise. This
branch runs regardless of `UseGravity` and deliberately ignores the query's
return value. On success,00444d60 replaces the local queryY with floor height.
On failure, the input queryY remains unchanged. The source then always adds
`(sin(clock*.02453125)*cos(clock*.05017755681818182)*32+64)*bobScale` to that local
Y and writes the result back to the actor. Consequently, a flying actor over
no floor can rise on successive updates. Holding its height on a miss changed
the original behavior and incorrectly classified expected no-hit queries as an
unsupported feature in the bonus01 runtime report.

`applyNativeEnemyFloor` preserves those branches, distinguishes an absent query
adapter from an implemented query returning no floor, and rounds arithmetic at
the measured native x87 single precision.128 original0040b420 cases cover both
gravity flags, ordinary/flying actors, all four tick phases, floor hits/misses,
12 clock values and four bob scales. Model callbacks and the supplied query
result are controlled boundaries; native arithmetic and branches execute intact.
All resulting positions and query arguments match exactly.

The existing scene adapter is correct: `floorAt(position,{above:0})` for type1,
`above:16` for ordinary actors, and default object mask1. The shared floor query
adds the native0x60 owner mask and skips0x4000 surfaces. No new query range or
invented fallback floor is introduced.

```sh
re-python tools/native/emulate_enemy_floor.py '/path/to/original/kao.exe'
node --test tests/enemy-floor.test.js tests/enemies.test.js tests/menu-enemies.test.js
```
