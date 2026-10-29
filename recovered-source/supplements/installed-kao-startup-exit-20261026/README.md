# Startup and shutdown recovery supplement

This supplement adds seven demonstrated function entries to the frozen
[installed main executable export](../../modules/installed-kao.exe/attempt-0003/export/functions.tsv).
The original executable, canonical analysis project, existing 3,987 function
bodies and previous exports were preserved. Only these seven entries were
decompiled in a copied project, with global analysis disabled.

The [review proof](../../../evidence/native/main-startup-exit-gap-review-20261026.json)
binds the original executable SHA256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`,
all four explicit initializer/terminator arrays, and independently decoded
instruction boundaries. There are six nonzero table slots: one points to an
already recovered function, and five establish missing entries. A direct call
and a self-contained tail call establish two further helpers.

| Entry | Function | Explicit source evidence |
| --- | --- | --- |
| [004a68e0](export/functions/004a68e0.c) | Game global audio shim initialization | Pointer at `004cc104`; sets `ECX=00634cf8`, then jumps through `004027a2` to existing `0045c3c0` |
| [004b9c68](export/functions/004b9c68.c) | C runtime stream table initialization | Pointer at `004cc410` |
| [004b9d0d](export/functions/004b9d0d.c) | C runtime stream shutdown | Pointer at `004cc828` |
| [004b9070](export/functions/004b9070.c) | Flush-all wrapper | Direct call at `004b9d0d`; calls existing `004b9079(1)` |
| [004bf1da](export/functions/004bf1da.c) | Close-all helper | Tail jump at `004b9d1b`; own saved registers, complete body and return |
| [004be1cb](export/functions/004be1cb.c) | Install Windows exception filter | Pointer at `004cc51c`; resolved protected call at `004be1d0` |
| [004be1dc](export/functions/004be1dc.c) | Restore Windows exception filter | Pointer at `004ccb34`; resolved protected call at `004be1e2` |

Startup `004b55a8` calls `004b425a`, which passes `[004cc30c,004cc620)`
and `[004cc000,004cc208)` to iterator `004b4360`. It calls every nonzero
entry at `004b4371`. Exit dispatcher `004b42c7` conditionally passes
`[004cc724,004cc92c)` and always passes `[004cca30,004ccc38)` to the same
iterator. This is source-backed entry reachability; no prologue guesses or
padding scans were used.

The two exception-filter calls remain spelled `CallDLL` in the generated C.
The separately recovered
[protected import bindings](../../../evidence/native/full-game-kaodll-protected-import-bindings.tsv)
resolve both to `SetUnhandledExceptionFilter`: installation passes existing
callback `004be185` and stores the prior handler at `00647e04`; shutdown
restores it. No executable patch or invented import signature was used.

The [independent verification receipt](verification.json) checks all seven
function bodies, 111 instructions and 322 original bytes; seven nonempty C
files; all initialized program memory hashes; and unchanged baseline project
and selected frozen export/control files. Generated C includes the proven
tail-call implementations of `0045c3c0` and `004bf1da` where the decompiler
chooses to inline them. The 24 such p-code origins are recorded and checked
against their actual owners; none lies outside executable memory.

These files are inspection pseudocode, not original C/C++ source or a
buildable replacement. Names and signatures can be inferred. The frozen
corpus counts remain unchanged; this separately indexed supplement adds
seven entry records and seven C files. It does not prove complete indirect
target discovery, original-source recovery or port parity.

The earlier 305 decoded but unowned instruction bytes are separately
classified in the review proof: 301 bytes are already documented CRT
shared-frame/tail code, two are `INT3` padding, and two belong to instructions
already exported but whose database body bounds omit those bytes. The
202,854 undefined executable bytes remain a mixture of padding, data and
unresolved regions rather than an uncovered-routine count. Protected code,
overlapping paths, shared CRT/SEH bodies and runtime-managed callbacks retain
the frozen audit's limits.

The game wrapper clears byte `00634d08`, already in the PE's zero-filled data
tail. Its Windows audio-shim methods were already recovered. This addition
establishes no concrete missing game state in the port; no product change
was made. The other additions are platform runtime infrastructure.
