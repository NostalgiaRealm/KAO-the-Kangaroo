# Orbiting stun stars (class45)

`NativeStunParticles` implements48eb10/48e7d0/48e960, using the original
`particle/starb.bmp` additive billboard. Eight16-unit stars orbit the descriptor
position; flags1 follows player position offset44 behind native yaw. The
constructor forces descriptor param1=100, sets shared latch5aaf88, and plays
`engine/cwirki` only for param2=1100. Each four-tick update draws the preceding
pose, rebuilds it from current group age and star index, then adds30 to param1.
It removes at param1>=param2; the group lifetime128 is not the expiry counter.

`spawnEmitter`, `updateEmitter`, `remove`, `stepGroup`, `capture`, and `restore`
follow the other shared-pool managers. `remove` intentionally retains the latch;
only natural expiry or `resetForLevel` clears it. A native checkpoint pool clear
therefore leaves the latch as native4790a0 does. Replay captures it. This may
suppress later stars until a natural expiry or full level reset and is preserved.

`afterSimulationBatch(tick,player,{gameplay,spawnParticle})` reproduces the
477610 tail after slot traversal and before class51. Source animation/frame are
00566044/40. SplashAni with frame<8 and clear latch creates45(flags1,param2=1100)
then46 at the player base with parameters25,80,400,16. PainFAni/PainBAni at frame6
with clear latch creates46 at44 forward with parameters16,64,400,32. The tail is
not suppressed by particle suspension; it requires enabled gameplay. The
callback descriptors use native XYZ. ImpactSmoke now prefers descriptor.position
for this source path, retaining its prior min alias for existing callers.

`NativeBosses` accepts `stunParticles`. First-boss anvil intersection41da80
spawns45 at actor emitter0 with flags0,param2=1101, before changing boss motion,
only if the boss is not already vulnerable and the shared handle is absent.
41e800 updates that handle's descriptor from the current anchor; a missing group
clears the stale handle. This handle is saved for deterministic replay; native
checkpoint pool clearing is detected on the next boss pass. Full boss reset
returns it to absent.

Original initializer48e7d0 reads particle age and index-phase before assigning
them;49a380 uses malloc without clearing. The port deliberately zero-initializes
these two fields instead of reproducing arbitrary heap contents. First-update
geometry can therefore differ from a particular native allocation. Subsequent
source math is unchanged. The original fixtures explicitly control zero heap
bytes; they do not prove the contents of a running native heap.

Six original creator/kernel cases cover both dispatchers, native flags0/1,
cardinal/noncardinal player yaw, moving descriptor, constructor sound and expiry.
`stun-particles-comparison.json` reports210 snapshots and1632 particle records
with no mismatch under007f and the live native sine table. Thirty-four original
477610 producer cases four41e800 handle cases and eight41da80 intersection cases validate ordering and guards.
Renderer/audio allocation are captured leaves, not native output comparisons.
