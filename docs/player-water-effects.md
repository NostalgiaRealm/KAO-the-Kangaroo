# Original player water effects

`src/game/water-entry.js` implements native particle class25 from `484820`,
`4844c0` and `484600`. Its constructor consumes five shared random draws, creates
the original bubble group5, creates ring6, then allocates sixteen droplets.
Child initializers run before droplet initialization and use the same random
stream. The constructor uses the current hero position for bubble bounds and
the descriptor's maximum point for the water surface; those are different
inputs. Droplets use five random draws each, the original gravity, color,
size and velocity formula. Each finished droplet creates the existing native
`47a180` ring/line splash. The parent disappears when fifteen droplets have
finished, even if one remains alive.

The renderer uses the original `particle/ripple.bmp`, the common `4973e0`
billboard geometry and ONE+ONE blending. It respects native visibility and
retains source alpha/diffuse behavior. In particular, a finished droplet is
assigned zero alpha on the following update, but its RGB remains unchanged;
the native additive blend does not multiply source RGB by alpha. No substitute
fade is added. The constructor plays `engine/splash` without a position and
`engine/babelki` at the surface with ranges256/500. Audio assets and browser
output remain at their available precision and sample rate.

`src/game/player-water-effects.js` implements the material7 height cache from
`45f4b0` and the separate entry/wading producer `4689f0`. Entering material7, or
remaining there more than31 ticks after the previous probe, queries mask0 with
a150-unit upper allowance. Only a material6 hit updates the cached water
height. Misses retain that height. The underwater flag requires material7 and
resolved heroY strictly below the cache. No-gravity animations clear the
material bookkeeping but retain the underwater flag, matching the early return.

The producer has independent global-sea and material7 entry latches. Entering
the global sea creates25 at animated sea height plus10. Entering material7
water creates25 at the cached height and starts the looping `engine/brodzeni`.
Leaving material7 water stops an active loop and plays `engine/splash`. Every20
ticks while underwater, a mask0/+50 probe above the hero creates ring6; ticks
divisible by200 omit the accompanying small bubble group. The tick-zero
class27 request is explicitly recognized as the original no-op. Dead players
skip the complete `4689f0` producer, including sound cleanup.

`NativePlayerWaterEffects` attaches itself as `player.waterEffects`. Player
floor callbacks run its `floor` and `step` methods before sliding and movement
contact resolution. Vehicle hooks run before the obstacle query. An explicit
`heroPosition` in generated class25 descriptors records the position at that
phase, before the port commits the final collision result. The ordinary camera
target/origin use `max(heroY, cachedWaterHeight-HeadY)` underwater, as `46d050`
does. Angel targets bypass this clamp. Original body water-clipping/reflection
presentation is a separate renderer concern; these changes do not establish
that parity.

Player reset `60600` clears underwater/material/entry latches and the wading
loop callback flag. It does not stop the existing voice or clear cached height
`566a7c` / last-probe tick `565d58`. `reset()` preserves those facts and makes
no sound call. Native checkpoint restoration must not rewind this helper;
`capture/restore` exists for explicit deterministic replay only. Full world
audio reset remains responsible for stopping all voices.

## Runtime API

```js
new NativeWaterEntryParticles({
  random, coordinateZ, getPlayer, sounds, getTick,
  spawn: record => ambient.spawnEmitter(record),
  spawnSplash: (position, scale) => weather.spawnRainSplash(position, scale),
});
new NativePlayerWaterEffects(player, {
  random, sea, floorAt, sounds,
  spawn: record => particleManager(record.classId).spawnEmitter(record),
});
```

Register the water-entry manager with the shared scheduler before initial
emitter creation. Its standard `groups`, `spawnEmitter`, `stepGroup`, `remove`,
`capture` and `restore` methods match the other managers. Use
`createWaterEntryVisuals(scene, {signal})` for presentation. The existing ambient
and weather renderers draw the children.

## Evidence and reproduction

`tools/native/emulate_water_entry.py` executes the original constructor,
initializers and updates for25 and its children5/6/47a180 in native slot order.
Three complete sequences cover different water levels, random seeds and a
descriptor surface displaced from the current hero. RNG/discrete fields are
exact; floats use the existing2e-5 absolute or2e-7 relative comparison tolerance.
`tools/native/emulate_player_water.py` executes50 original floor-cache decisions
and43 complete4689f0 producer cases, including actual4a09f0 sea-height logic.
Their discrete records and defined output fields compare exactly. Uninitialized
stack descriptor fields are excluded unless the requested effect consumes them.
Runtime arithmetic uses the observed FPCW007f, with main sine initialization
027f. These isolated fixtures do not claim a complete native water-level replay.

The original executable SHA256 is
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.

```sh
re-python tools/native/emulate_water_entry.py /path/to/original/kao.exe
re-python tools/native/emulate_player_water.py /path/to/original/kao.exe
node --test tests/water-entry.test.js tests/player-water-effects.test.js
```
# Water enable initialization

The `waterEnabled` default is the literal1 assigned to native00566008 by
player configuration initialization461220. It is not a scene property or
anim3.def option. The original only reads it again in45f4b0's wading predicate.
