# Bonus09 initial geometry preparation

The ordinary Level09 portal is at X−1336..−1227, Z226..350 and schedules
`vBonus("bonus.09")` after5 script frames. This preparation supports a future
visit; it is not an earned bonus entry, collection, return or saved result.

The earlier `bonus09-route-survey.md` and
`evidence/browser/bonus09-support-topology.json` already establish the authored
coin groups, exact initial support intervals and static staging anchors. They
remain the route-planning baseline. This newer artifact adds an explicitly
archived C4 initialization run and its plotted grid; its44/16 support split
reproduces that earlier result rather than discovering a new layout.

`tools/plan_bonus09_geometry.mjs` uses verified immutable C4 assets/source,
executes the actual initial program and queries its frame0 collision world.
All47 tree proxies use their authored initial animation frames. All nine
moving trap objects have their original world transforms and remain paused
at frame0. The bonus scene's C4 and BJ asset hashes are identical; no claim
of a captured BJ runtime-state replay follows from that asset identity.

There are60 single coins on every difficulty, no active enemies or rideables,
and no authored health, life, glove or checkpoint pickup. Initial floor queries
under the exact coin centres select44 static floors and16 moving floors.
Every such query finds support, but this does not prove clearance, pickup
reachability or later support after traps activate. Some floor planes are
slightly below zero; that value alone is not a fall/death classification.

Each `trap1` through `trap9` consumes its original hero-stand latch once,
sets a boolean, resumes motion and plays a sound after10 script frames, then
activates its explosion after30. Those delays are40 and120 logic ticks from
rule dispatch, not measured margins from a future player's first contact.
The tracks descend roughly832 units and have40 authored animation frames.
No whole-bonus countdown is present in the running program. The standalone
named `zone_trap*` volumes do not themselves start these stand-triggered rules.

| Trap | Coin indices whose initial floor query selects it |
|---|---|
|1|36|
|2|8,9|
|3|4,5|
|4|0,26|
|5|23,24|
|6|27|
|7|56,57|
|8|33,49,50|
|9|31|

Several coin paths revisit the same trap region. A route must account for its
already-triggered descent/explosion, rather than treating the initial map as
permanent support. Static stands at entry/intermediate positions can provide
candidate staging points, subject to actual floor/body checks. The numbered
coins preserve file order; they are not prescribed traversal order.

The exit volume is X−2505.423..−2362.577, Z−808.423..−665.577 and
Y−14.460..120.460. Its centre XZ[−2434,−737] has static `stand10` floorY29;
the actual inclusive heroY+64 predicate returns true there. The running rule
requests `vNext("bonus_4")` without a delay or coin requirement. In the port's
campaign dispatcher, completion while an active bonus archive exists returns
to its parent. No transition was dispatched by this preparation, and parent
commit/persistence still requires ordinary play.

The report is `evidence/browser/bonus09-initialized-geometry-C4EJp4cE.json`.
Its PNG plots4752 floor queries on a40-unit grid, moving bounds and numbered
coins. White gaps mean no floor in the stated query; between-point support,
body clearance and changing geometry remain untested. The plotting tool read
the retained report without rerunning queries. Source/asset/tool and image
hashes, raw parsed rules, track keys and floor results are retained alongside
the figure. No game simulation, browser, Wine, save, test suite or build ran.
