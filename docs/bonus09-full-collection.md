# Bonus09 full earned collection and original exit

Recorded 2026-10-25 on immutable `index-CRP2wjzP.js`, owned run
`earned-level09-course2-crp`. This is ordinary browser gameplay from the
earned Level08 save through Level09 and its original bonus portal. No live
state, collectible, inventory or save injection was used.

## Observed result

Bonus entry126 carried20health/364coins/2lives. All60 original pickup flags
were collected by15605, with20health/424coins/3lives and zero fall/death ticks.
No actual bonus damage, fall or retry occurred. The fifty-coin life award
occurred naturally at400 total coins.

The ordinary exit required jumping onto its raised stand. The retained
trusted-key route traversed it and restored Level09. Parent observation13810
records active mainCoins39, bonusCoins60, bonusItemCount60, inventory424coins/
0gloves/3lives, and bonus bitfields4294967295/268435455. The original entry
animation settled by13955, and ordinary cave traversal reached14673.

These collections are staged until Level09 completes. Current and Slot8
still match the prior1272-byte Level08 save, SHA256
`9c52ba6ad1e0ec9d17b837079dbf6670f49323ee74b56dab9f87893ad3cd754f`.
Returning to the map would discard unfinished progress. This report does
not claim durable Level09 completion or native audiovisual parity.

## Bounded route evidence

Actual milestones (bonus tick / collected coins):417/1,1052/4,1810/6,
2057/8,2542/10,3144/13,3566/15,4047/16,4574/18,5209/19,6696/29,
6985/31,7818/37,8174/39,8617/41,10816/43,11826/46,13134/53,
14273/56,14737/58,15605/60. Individual contexts, routes, model results,
trusted input reports and step receipts are retained separately.

Rejected planning candidates include a neutral wait near the Trap3 rim,
walking/diagonal Trap9 approaches that missed the required coin, and the
final walking Trap8 approach. Revised ordinary jumps and outside-footprint
approaches were checked from fresh actual pauses before use. Pickup margins,
collision geometry and player physics were unchanged.

The continuation adapter now preserves captured grounded run animation,
handles zero-length geometric route segments, and explicitly validates static
jump versus declared moving-platform segments. These changes affect route
planning only. The scene-entry watcher now ignores temporary loading tick0
until valid player state and lifecycle exist; its earlier safety pause at13810
was retained and ordinary Continue settled the original parent animation.

No full test suite, product rebuild or new native Wine replay was needed.
The companion manifest hashes the original observations, exact route inputs,
section receipts, retained failures, helper source and this document snapshot.

## Durable parent completion follow-up

The later ordinary Level09 exit reached world map26254 and committed all60
bonus coins alongside59main coins. Current/Slot9 now match the1292-byte save
`7344c8e2cca22a89bdb89261c000af364e0d861325dbd99529ed8b4aa01d33fc`.
The earlier visit/return manifest remains an immutable record of that boundary;
`earned-level09-crp-completion-summary.json` supplies the later durable proof.
