# KAO the Kangaroo: recovered code

This directory contains the local decompilation of the supplied Windows game,
its original renderer and launcher components, and explicitly identified support
artifacts. Work started on 2026-10-26 after the portal correction was completed.

**Status: frozen base exports plus a verified targeted supplement,2026-10-26.**
The [consolidated recovery index](verification/recovery-index-20261026.json)
links both stages. The [base index](verification/pipeline-status-final-20261026.json) links the
independent byte/index/memory audit and all latest module outputs. There are
9,331 discovered function records and 9,330 C outputs across 11 analysis views;
these counts include multiple views of the same original protection code.
Every integrity check passed. This does not establish that every original
function or protected path has been recovered.

A subsequent [startup/shutdown supplement](supplements/installed-kao-startup-exit-20261026/README.md)
adds seven demonstrated missing entries without changing the base exports or
rerunning the other functions. Together these contain9,338 function records and
9,337 C outputs, including3,994 main-executable entries. The retained DOS failure
and all protected-code/coverage limits remain explicit. Supplement instruction
bytes and output hashes passed a separate targeted review.

The C files are decompiler-generated analysis code. They are not the developers'
original source repository, are not guaranteed to compile, and do not recover
lost comments, original names, exact types or build settings. Assembly and exact
input hashes are retained so ambiguous decompilation can be checked against the
supplied executable. A successful decompilation does not prove the port agrees.

## Reading the results

| Original module or analysis view | Recovered C | Function index |
| --- | ---: | --- |
| [installed-kao.exe](modules/installed-kao.exe/attempt-0003/export/full_decompilation.c) | 3,987 / 3,987 | [Addresses and listings](modules/installed-kao.exe/attempt-0003/export/functions.tsv) |
| [disc-autorun.exe](modules/disc-autorun.exe/attempt-0003/export/full_decompilation.c) | 3,462 / 3,462 | [Addresses and listings](modules/disc-autorun.exe/attempt-0003/export/functions.tsv) |
| [disc-data-input.dll](modules/disc-data-input.dll/attempt-0002/export/full_decompilation.c) | 148 / 148 | [Addresses and listings](modules/disc-data-input.dll/attempt-0002/export/functions.tsv) |
| [disc-data-rdx6f.dll](modules/disc-data-rdx6f.dll/attempt-0002/export/full_decompilation.c) | 452 / 452 | [Addresses and listings](modules/disc-data-rdx6f.dll/attempt-0002/export/functions.tsv) |
| [disc-data-sound.dll](modules/disc-data-sound.dll/attempt-0003/export/full_decompilation.c) | 129 / 129 | [Addresses and listings](modules/disc-data-sound.dll/attempt-0003/export/functions.tsv) |
| [installed-kaodll32.dll](modules/installed-kaodll32.dll/attempt-0003/export/full_decompilation.c) | 262 / 262 | [Addresses and listings](modules/installed-kaodll32.dll/attempt-0003/export/functions.tsv) |
| [installed-rdx6f.dll](modules/installed-rdx6f.dll/attempt-0002/export/full_decompilation.c) | 452 / 452 | [Addresses and listings](modules/installed-rdx6f.dll/attempt-0002/export/functions.tsv) |
| [derived-kaodll32-live](modules/derived-kaodll32-live/attempt-0004/export/full_decompilation.c) | 392 / 392 | [Addresses and listings](modules/derived-kaodll32-live/attempt-0004/export/functions.tsv) |
| [nomouse-original](modules/nomouse-original/attempt-0001/export/full_decompilation.c) | 1 / 1 | [Addresses and listings](modules/nomouse-original/attempt-0001/export/functions.tsv) |
| [nomouse-relocated-file20](modules/nomouse-relocated-file20/attempt-0001/export/full_decompilation.c) | 22 / 23 | [Addresses and listings](modules/nomouse-relocated-file20/attempt-0001/export/functions.tsv) |
| [nomouse-relocated-cs1000](modules/nomouse-relocated-cs1000/attempt-0001/export/full_decompilation.c) | 23 / 23 | [Addresses and listings](modules/nomouse-relocated-cs1000/attempt-0001/export/functions.tsv) |

Counts include overlapping analysis views. The original DOS file is the small
entry view; the CS1000 row contains the useful relocated routine export.
The table retains the full base-view counts. The seven additional main entries
are readable together in [supplement.c](supplements/installed-kao-startup-exit-20261026/export/supplement.c)
or through their [function index](supplements/installed-kao-startup-exit-20261026/export/functions.tsv).

- `corpus.json` identifies each input, original path, hash, role and analysis view.
- `inputs/` contains retained copies; the supplied installations remain unchanged.
- `modules/<module-id>/latest.json` and the final index identify the accepted
  attempt's `export/` directory. Each attempt retains its own directory rather
  than replacing failed output. Start with `full_decompilation.c` or the smaller
  files under `functions/`; exact instruction listings are under `assembly/`.
- `functions.tsv` links function addresses to C and assembly files and records
  decompilation outcomes. Generated names such as `FUN_00412340` identify an
  address, not an established semantic interpretation.
- Coverage records distinguish instructions, defined data and undefined executable
  ranges. Undefined space can be padding, data, unresolved code or protected code;
  it is not silently classified as successfully recovered code.
- `projects/` retains the analysis projects. The pre-existing annotated main-game
  project is copied, with its stack-probe correction preserved.
- `snapshots/`, `logs/` and `verification/` retain provenance, attempts and checks.

The installed renderer version 1.18.6 is the gameplay comparison authority. The
separate version 1.18.0 renderer on the disc belongs to the launcher corpus and
must not silently replace it. The later D7VK wrapper is reference infrastructure,
not an original game module.

The disk protection DLL and a previously captured decrypted memory image are
separate analysis views. The runtime capture describes that specific capture;
it does not establish every possible protected execution path.

The [protected import cross-reference](analysis/protected-import-bindings.md)
resolves 331 original protected call sites to 118 original import slots. A
separate captured-byte listing retains 568 resolver instructions and 30 genuine
overlapping pairs that a conventional Ghidra body cannot fully represent.
Encrypted disk regions, undefined executable ranges and indirect execution
remain explicitly qualified. Undefined space includes padding and embedded data,
so it is not an automatic count of missing code.

One zero-address DOS entry retains a reproducible decompiler failure. The
byte-identical CS1000 analysis view exports all 23 discovered routines; this
workaround does not establish the historical load segment or complete protection
execution. The installer cabinet inventory found no additional distinct game PE;
redistributable/installer infrastructure is listed separately.

## Port comparison

Proposed and implemented changes are tracked separately in
[`docs/post-decompilation-changes.md`](../docs/post-decompilation-changes.md).
Each correction must identify the original function/data, the port difference,
the planned change and focused validation. User-requested adaptations remain
listed in [`docs/intentional-differences.md`](../docs/intentional-differences.md).

Full campaign traversal is stopped under the user's current instruction. Prior
campaign observations and genuine saves are retained; decompiled code and
isolated checks are not substitutes for completed earned gameplay.
