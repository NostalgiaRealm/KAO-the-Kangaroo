# Dynamic particle producer audit

The historical inventory labeled every defined class0..52 implemented, but its
class11 label was premature: scene dispatch sent CLASS_RING to the class10-only
electricity handler. PD008 now provides the separate original ring kernel and
focused evidence in [native-ring-particles.md](native-ring-particles.md). The old
inventory is retained as historical evidence. This remains a bounded source
inventory; it does not establish full campaign, visual or callsite parity. Four numeric entries deliberately create no group:

| Class | Both native creators |
| --- | --- |
|2,20|Undefined class error, then return−1.|
|12|Return0 without allocating a group.|
|27|Return−1 silently.|

`particle-dispatch-inventory.json` reconciles all five native switches: primary
creator4764e0, internal/replay creator477a10, named-emitter reset475bd0,
enable4916c0 and checkpoint restoration4922e0. It records45 primary and27
internal creator references,50 constructors, and358 direct branch occurrences
including entry thunks. A bytewise E8/E9 scan of every executable section finds
no unmatched constructor/creator branch after exporting two previously
unanalyzed helpers. Arbitrary computed-call targets remain outside this proof.

Only two constructor calls lie outside the five switches: laser48b200 directly
creates electrical hurt24 at48b47e; footprint41 directly creates40 at48dbb0.
Both are implemented. All1412 decoded authored records have known class
labels; none requests2,12,20,26 or27. Character43cb50 and vehicle42a550
producers select classes from parsed configuration rather than numeric literals;
they have separate attachment/vehicle modules and tests.

The two additionally recovered bodies are checkpoint15 helper41b2b0 and lava18
helper46d550. Recursive direct-jump scans identify their entry thunks401636 and
401ec4, but find no callers or absolute pointer references to either body or
thunk anywhere in the PE. They are retained unreferenced helpers in this static
audit. They are not labelled live gameplay or demo-replay producers without
further evidence. `audit_particle_helper_refs.py` reproduces that check.

Recently reconciled dynamic paths:

| Classes | Source producers and implementation |
| --- | --- |
|4→7,8|Enemy409560/409dc0/40b420/40c6a0 and hazard474830; synchronous descriptors preserve source order.4 uses the documented lifetime100 correction.|
|15|4678f0 collectible type, extra255 for health overflow;41b9a0 checkpoint254.|
|16,26|Boss4 sparks41c930 and pooled shield41c4e0, including actor handle reset on native archive restore.|
|25,5,6,27|4689f0 water entry, native child bubbles/rings and27 no-op.|
|28,45|Anvil41de70 ring and41da80 stun stars; initial undefined heap/pose guards are documented separately.|
|33–36,48|Configured rideable effects42a550 and shared ground/audio state.|
|42,18|Live player movement/ice/lava producers;46d4b0 is separately identified DW2 replay handling.|
|46,0|421560 boss animation cues and flying-boss fall/impact/rain producers; rain descriptor velocity is stored but unused by its update kernel.|
|47,52|Flying-boss debris41f1f0 and shield-boss death plume421900.|
|49,51|Thrown glove465cb0 and player-animation manager477610.|

The common enemy descriptor409560 uses current motion/frame bounds, rotates
their center by `(actorYawIndex+4096)<<3`, adds actor position and updates
actor+1ec/+1f0/+1f4. Class4 receives this center in descriptor min (+0c), whereas
7/8 receive position (+0). Other native stack bytes are undefined and are not
invented. Contact40c6a0/41de70 uses playerY+64. Diagnostic event arrays are not
a second dispatch mechanism.

Evidence and reproduction are in `tools/native/audit_particle_dispatch.py`,
`ExportParticleAudit.java`, `particle-producer-gaps-emulated.json`, and the
individual family documents. The kernel inventory is complete for the known
class switches; native full-campaign validation and remaining presentation
comparisons remain separate work.
