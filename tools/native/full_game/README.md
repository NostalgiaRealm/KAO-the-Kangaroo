# Audited original-module export tooling

Run from the project root. These tools do not execute the Windows binaries.
The original installation, retained runtime capture and existing Ghidra project
are hashed before and after work. Analysis occurs in owned projects below
`recovered-source/`; the existing project's symbols, stack-probe correction and
function annotations are copied into the main-executable project.

```sh
python3 tools/native/full_game/workflow.py plan
python3 tools/native/full_game/workflow.py prepare
python3 tools/native/full_game/workflow.py run
python3 tools/native/full_game/workflow.py verify
```

`plan` only reads. `prepare` refuses to overwrite a corpus or reserved output
directory; a top-level reader guide may already exist. `run --module ID` selects
an exact ID from `corpus.json`. Modules run sequentially with two Ghidra analysis
workers by default. Set `--max-cpu 1` when sharing the machine. Each export gets
`modules/ID/attempt-NNNN/`; `latest.json` identifies the newest attempt. Verified
unchanged exports are skipped; `--new-attempt` retains them and creates another.
The first function timeout is 45 seconds, with a cache-flushed 180-second retry.
Neither a failed function nor a failed process deletes earlier evidence.
Every attempt freezes the exact Java/Python tool sources and any reviewed input
manifest before launch. Its job records the original and owned project file
hashes before and after analysis, the command, output file hashes, and independent
verification results. A `latest.json` pointer is usable only when its state is
`export_verified`; a newer failed attempt is not silently replaced by an older
success.

Evidence-backed corrections use `--reviewed-entries FILE`, `--reviewed-data FILE`,
`--reviewed-boundaries FILE` or `--reviewed-switches FILE`, each with one exact
`--module ID`. Data definitions
and exact byte-proven unowned instruction boundary repairs run before function
admission. They do not patch input bytes. Every requested row must have a complete,
matching audit, and admitted functions must appear in the export. Ghidra can exit
zero after a script exception, so exit status alone is deliberately insufficient.
Old partial attempts and their diagnostics remain available.
Reviewed switch edges run after entry admission; the verifier requires the exact
owner/branch/target audit and independently checks each target belongs to its
declared exported function body. Cases are never admitted as invented functions.
`--reviewed-continuations FILE` handles a source-proven sequential NOP run within
an existing function. It verifies the exact bytes, prior instruction fallthrough,
and resulting target ownership. It does not erase overlapping instructions or
decrypt opaque disk bytes. Genuine protected-code overlap is retained separately
as a byte-verified CFG rather than forced into a single nonoverlapping listing.

Every module includes individual C where recovery succeeded, assembly for
every discovered function, a combined C file, functions/calls/references/symbols/
imports/exports/string indexes, bookmarks, per-attempt failure records, and
instruction/data/undefined executable-range partitions. The independent verifier
compares each instruction byte with the immutable PE, reconciles per-function
assembly and combined C, verifies table counts and file sets, and recomputes the
coverage partitions. An export can be internally valid while retaining failed
decompilations or unresolved executable regions; these remain explicit findings.
The executable denominator is independently compared with original PE section
extents (or a declared raw-view extent). All initialized memory block hashes are
checked against original bytes or PE zero-fill; loader-created memory outside the
source image is identified separately. `audit_pcode_bodies.py` identifies recovered
p-code origins outside a function's declared body, retaining thunk identities and
existing instruction owners so that switch blocks are not mistaken for functions.

The captured `Kaodll32-live.bin` is retained verbatim and also reconstructed into
a separate PE file-layout **derived runtime view**. Only raw section pointers,
sizes and checksum change; mapped section bytes are compared exactly. This view
does not replace the original protected disk DLL, and cannot establish execution
or recovery of protection paths absent from that capture.

The initial inventory has seven distinct original visible PE images. Disc and
installed `rdx6f.dll` have equal size but different content/version; both are
included. The later d7vk wrapper is outside the original-game corpus.
Supplementary InstallShield extraction is recorded in
`evidence/native/installer-inventory-20261026/inventory.json`. Its valid payloads,
duplicate game images, vendor installer code, deleted table slots, and opaque
support files remain separate from first-party game analysis. `extend-support`
adds the original DOS `NOMOUSE.COM` protection helper and a separately identified
relocated file-offset-0x20 view. `add-dos-rebased` adds a byte-identical normalized
CS=0x1000 view to retain the Ghidra zero-address workaround. The real historical
DOS load segment is unknown; the failed zero-based decompilation remains recorded.

Focused tool integrity checks, without binary analysis or gameplay:

```sh
python3 -m unittest discover -s tools/native/full_game -p 'test_workflow.py'
```

Generated C contains inferred identifiers/types and decompiler diagnostics. It
is inspection pseudocode, not the original source or a buildable reconstruction.
Export completion is neither full binary coverage nor port parity. Undefined
ranges, indirect calls, protected code and source-to-port behavior require the
separate adjudication and comparison records.
