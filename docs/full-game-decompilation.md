# Complete original-game decompilation and port comparison

Started 2026-10-26 after the source-proven portal correction was completed in
`index-Dz42124S.js`. The full campaign check is stopped. Its browser has closed;
last observed Level11 tick21319 is historical, while the genuine durable save
remains completed Level10. No snapshot is being promoted into a save.

The recovered code lives in [`recovered-source/`](../recovered-source/README.md).
The available-corpus export and integrity audit are frozen in
`recovered-source/verification/pipeline-status-final-20261026.json`: 11 analysis
views, 9,331 discovered function records, 9,330 C outputs, and zero integrity
errors. Counts across views are not unique original functions. This is recovered
analysis code, not the original developer source repository. Exact input
identities, assembly, function outcomes, unresolved coverage and genuine
protected-code overlaps are retained. Port comparison is now active.

The later targeted startup/shutdown review adds seven original main-executable
entries,111 instructions and322 bytes in a separate supplement. Only those
seven routines were decompiled in a copied project; all prior3,987 main bodies,
initialized program memory and canonical exports remained unchanged. The
[consolidated recovery index](../recovered-source/verification/recovery-index-20261026.json)
binds the base and supplement, totaling9,338 function records and9,337 C outputs
across the overlapping views plus supplement. The extra routines establish no
missing port behavior. See the
[supplement reader](../recovered-source/supplements/installed-kao-startup-exit-20261026/README.md)
for reachability, independent verification and remaining boundaries.

## Scope

The initial supplied-file inventory identifies seven distinct original PE
binaries: installed `kao.exe`, installed `rdx6f.dll` 1.18.6, `Kaodll32.dll`, disc
`autorun.exe`, `input.dll`, `sound.dll` and disc `rdx6f.dll` 1.18.0. The installed
renderer is the gameplay authority. Original installation and disc inputs are
read-only; all extraction and analysis occurs inside this project.

The inventory also records legacy protection support, installer utilities and
compressed InstallShield payloads. Cabinet inventory/extraction is complete for
valid members; no additional distinct game PE was found. Invalid/deleted member
slots and installer redistributables are retained in the inventory. Original
game code, protection machinery,
installer infrastructure and the later D7VK wrapper remain distinguishable.
Previously retained decrypted protection-DLL memory is a separately identified
runtime-derived view, with capture provenance retained.

## Completion evidence required

- Hash-bound inventory, including cabinet listing/extraction outcomes.
- A retained export outcome for every discovered function in each analyzed view.
- C and assembly, symbols, strings, references/calls and executable byte coverage.
- Failed attempts, retries, unresolved executable ranges and decompiler warnings.
- Independent checks of exported function indexes, instruction bytes and hashes.
- A source-address-to-port correspondence register that distinguishes a reference
  from reviewed behavioral agreement.
- A final consolidated record stating exactly what was recovered and what remains
  uncertain. No whole-game parity claim based only on export counts.

## Change control

The requested separate document is
[`post-decompilation-changes.md`](post-decompilation-changes.md). Each demonstrated
port difference will be entered there before correction, then updated with the
changed files, relevant checks, outcome and remaining limits. Existing deliberate
platform adaptations will be preserved. Only checks relevant to a correction or
newly uncovered gap will run.
