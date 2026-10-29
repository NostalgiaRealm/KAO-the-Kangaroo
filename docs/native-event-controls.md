# Script control flow, sea activity and object attack range

The shipped corpus uses `vContinue` in bonus14/21, sea switches in levels04,
14,25,26,29, and `vAttackExplodeRange` in level20. These commands now resolve
in production; their runtime playthrough coverage remains separate.

`0043ef00` sets the event execution stop flag. `004429a0` checks that flag
before each subsequent rule, after finishing all actions in the current rule.
Every program dispatch resets it, so a delayed Continue dispatched by00443150
does not skip that tick's running program. In the shipped bonus scripts the
return-exit rule precedes Continue and remains available on repeat visits.

`0043f010/0043f030` write the runtime sea-active flag through0049ffa0. They do
not alter the configured `sea.enable` value. The render path004a0470 and
height query004a09f0 require both flags. `004a0a80` archives four bytes of
runtime activity. `scene.sea` is shared by the sea renderer, abyss recovery
and player water effects; SceneEvents preserves activity on world restoration.
The original height query tests only Y against point1Y, including in level29
where the visible grid slopes. Sea geometry/render verification is documented
separately.

`0043eee0` converts a signed integer argument to float32 in00578d8c.
`00465970` expands object attack bounds by range+10 in X/Z and range+30 in Y.
The production melee-object query now receives that player value. This does
not expand enemy melee or glove targeting. The full native hero reset00460600
clears it, including the reset performed by player archive load; it is not
saved as a checkpoint player field.

`tools/native/emulate_event_controls.py` executes the original handlers,
rule dispatcher, delayed dispatcher, sea query/archive and object attack
query without instruction hooks or patches. It records30 rule dispatch cases,
32 sea switch/query/archive cases and16 attack queries under FPCW007f.
`event-controls.test.js` compares these fixtures, both coordinate systems and
the actual bonus14/21 scripts. The original player archive fixture additionally
confirms range64 is not restored over the reset value0. The22 focused
integration tests pass in `evidence/native/event-controls-integration-tests.txt`.
