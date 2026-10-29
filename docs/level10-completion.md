# Level10 earned completion

The Normal campaign completed the original snowboard course on immutable
`index-CRP2wjzP.js`, through ordinary browser controls. The original exit
returned to the world map at tick19526 and unlocked Level11. All ten original
ten-coin pickups are committed:100main coins,10items, collected mask1023.
The run finished with100health,544total coins,0gloves and0reserve lives.

Current and ordinary named Slot1 contain identical1296-byte native-format saves:
`27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357`.
One clean browser restart passed Continue and named LoadSlot1 against the exact
same bundle, map, inventory and save hash, with no browser/network errors.
Slot9 remains the verified Level09 save. The earlier1184-byte Slot1 was exported
before reuse (`earned-level10-crp-pre-named-save-slot1.sav`, SHA256
`bd9c818d095f31e4bfe2b12285ba4b11cc47fbb5c022019bd33acd0ee1984cce`).
The closed completed profile is preserved at
`.local/reference/earned-level10-crp-completed-profile`.

## Actual traversal and failures

Three earlier actual deaths are retained: an external arrival-circle miss and
two rock collisions. Ordinary retries retained the first two pickups and spent
three reserve lives. The third retry completed without further damage, falls,
death or injected state. Later guarded arrival misses paused safely and resumed
from their actual positions. Separate failed source predictions were never
counted as live traversal. See `level10-playthrough.md` for the full route ledger.

The narrow elevated section passed using the original Space snowboard action,
whose `boardjmp`/`jump` animations are enabled in the shipped definition. No jump
height, collision, pickup, steering, life or campaign rules were changed. Helpers
now stop pickup targets on observed inventory and can send that original jump
action. Sampled proxy-box clearances guide routes; they do not certify swept
triangle collision, especially during airborne rock passes.

The final forest passed17805, final bend18502, finish channel18824 and finish
ramp18949. Original surface8330 safely detached the board at18954 (fatal:false),
with100health. Ordinary walking entered the exit, played `leave`, and completed
at19526. The saved snowboard time is18697simulation ticks. This is an earned
completion record, not a fastest-time claim.

## Evidence and limits

`evidence/browser/earned-level10-crp-completion-summary.json` contains the map,
parsed committed record and exact save digest; `earned-level10-crp-reload.json`
contains the clean restart results. The original harness record is
`earned-level10-course1-crp.json`. Route reports preserve inputs, observations,
guard stops and failures. The completion manifest hashes these retained reports
and snapshots of the helpers/documentation used for this milestone.

Only new bounded route models, corresponding live browser controls, a focused
retained-observation helper check, and the new save/restart check were run.
No product rebuild, full test suite or Wine replay was performed. This milestone
establishes earned Linux Chromium traversal and persistence; native Level10
audiovisual/matched-input comparison, other browsers/devices, later campaign,
earlier optional deficits and the complete ending remain outstanding.
