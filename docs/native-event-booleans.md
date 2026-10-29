# Native Boolean scripts and Level3 gate

The earned Normal Level3 run reached the two required pressure plates, but the
gate remained shut. `level03-switch-blocker.json` records the ordinary route and
its paused state. This was a port defect: Boolean `vXor` had no handler, while
full spellings such as `FALSE` were parsed as reference objects and coerced to
true by `vSet` and other Boolean consumers.

Original `00441100` accepts `T`, `TRUE`, `F` and `FALSE` without case sensitivity.
It rejects longer lookalike names such as `trueish`. The registered Boolean
handlers are `bValue` at43ea50, `vSet` at43ea70, `vCopy` at43eaa0, `vXor` at43ead0,
`vAnd` at43eb10, `vOr` at43eb50 and `vNot` at43eb90. Copy and binary operations
take a variable index and read that variable when executed; they do not freeze
its current value when queued. Native Boolean storage starts at5435b4 with an
eight-byte record stride. Mutation handlers return1.

`emulate_event_booleans.py` executes12 literal cases and56 handler cases directly
from the supplied executable, including self-references, without instruction
patches or hooks. `tests/event-booleans.test.js` compares every result and adds
delayed-reference coverage. It runs the actual Level3 scripts with controlled
plate-standing and pause observations at the source four-tick script cadence:
plate2 at0, plate3 at4, gate unpause at264, and both plate latches reset after
their80-frame pauses. Stepping onto plate2 again toggles it off.

This regression verifies script semantics and scheduling. It does not substitute
for the pending normal replay through the physical plates, gate and level exit.
The old blocked run remains preserved; no runtime variable was changed to force
progress. The fix also applies to full Boolean spellings passed to cameras,
moving objects and other existing scene handlers.

```sh
re-python tools/native/emulate_event_booleans.py '/path/to/original/kao.exe'
node --test tests/events.test.js tests/event-booleans.test.js
```
