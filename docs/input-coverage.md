# Browser input coverage and explicit UI boundaries

The supplied `kao.set` and `read_me_eng.rtf` establish fourteen gameplay actions;
Pause adds a fifteenth browser action. `src/platform/input.js` maps each to a
keyboard key and a standard controller button. The touch overlay has all fourteen
gameplay actions (the four directions on the movement stick, the rest as buttons), with a separate Pause button. Directional controller input stays
digital and preserves the original run/backward/turn semantics. Vehicle controls
reuse those actions; this audit did not find an additional unmapped vehicle action.

**Movement modes (PD097, 2026-10-29).** By default the directions drive the original camera-relative mode (`kao.ini` `CameraRelativeControll`, adapter `0046ba60`).
- **Keyboard and D-pad** send the original ±1000 direction bits.
- **The controller's left stick and the touch stick** also send analog axes in the original joystick units: ±1000, with dead-zone rescaling per axis. Per axis, the source with the largest deflection is used.
- **Tank controls (original PC)**, chosen under Options → Movement controls, ignore the axes and restore the original turning semantics exactly.

The CPU audit recorded four concrete browser defects before this patch:

| Path | Observed defect | Correction |
| --- | --- | --- |
| Held controller Start | Clearing input on pause created a new press at every poll, alternating pause/resume | Explicit clears suppress each currently held pad action until that pad releases it; keyboard repeat is similarly suppressed |
| Controller Options | Focus could reach select/range elements, but controller directions did not change values; Customize controls was omitted | Visible enabled buttons, selects, ranges and summaries participate in navigation; left/right adjust select/range and emit `input` and `change`; confirmation activates button/summary |
| Abandoned keyboard capture | Closing Options left capture armed, so the next gameplay key changed a binding | Back, successful Save, native dialog cancel/close, Restore keys and focus/orientation loss cancel capture |
| Touch cancellation | Logical input cleared, but held styling and pointer capture remained after rotation/focus loss | Every explicit clear also releases tracked touch captures and visual state; releasing one of two fingers on a button keeps the other active |
| Collapsed binding section | After opening and closing Customize controls, navigation selected an invisible binding instead of Save | Navigation excludes descendants of closed `details` elements except their first summary |

These are browser UI adaptations, not changes to the original controller graph.
Release suppression is attached only to existing explicit `input.clear()` calls
at UI/focus/loading boundaries. Ordinary `consume()` does not suppress held input.
The source-backed checkpoint retry/bootstrap path still copies physically held
actions with empty edges and does not clear them. A fresh DOM keydown can recover
a key whose release happened outside the tab. A disconnected controller removes
only its own input and suppression state.

Modal dialogs consume Pause/Back and clear their held inputs on dismissal. They
cannot resume gameplay behind the dialog or pass held controller confirmation
into the underlying menu. The accepted key in a keyboard-binding capture is also
suppressed until release, preventing its auto-repeat from becoming a game action.
Native keyboard Enter/Space activation of a button or summary is not duplicated
by the action-menu helper.

`tools/audit_input_coverage.mjs` imports the real input/menu modules and executes
selected actual main UI handlers in a minimal synthetic DOM. The original report
is retained as `evidence/input-coverage-audit-before-fixes.json`; the corrected
report is `evidence/input-coverage-audit.json`. `tests/input.test.js` has 24 focused
checks, including real pause/resume, dialog dismissal, settings/save handlers,
all-action mapping and multi-source release behavior. Together with the existing
10 platform checks, **34 CPU tests pass**; output is preserved in
`evidence/input-coverage-tests.txt`.

The first Chromium batch on `TU7z1OEN` passed 15 of 16 tests. The new controller
Options test exposed a browser-specific visibility case missing from the CPU
DOM fixture: a binding inside a closed `details` element retained one layout
rectangle, but could not receive focus. The standalone browser diagnostic
records `getClientRects().length === 1`, `checkVisibility() === false`, and focus
remaining on the summary after the hidden button's `focus()` call. The failed
test, trace, screenshot, source and bundle are preserved in
`evidence/browser/input-surface-initial-TU7z1OEN/`.

`tests/browser/input-devices.spec.js` covers held Start across pause/resume,
controller navigation and persistence of options, opening/closing bindings,
abandoned key capture, and simultaneous forward/jump touch cancellation. Gamepad
data is injected through the browser API boundary; orientation uses a controlled
event and touch uses CDP. These checks do not establish physical controller or
phone/tablet behavior, or complete gameplay on those devices.

At that historical checkpoint, `7Ff1pqH5` passed all three dedicated input browser tests and the
full 17-check Chromium regression batch. Its options test saves 640×480 at
105% (672×504 effective pixels), retains master volume 0.99 after reload, and
confirms that cancelling capture leaves the forward binding at ArrowUp.

This is not a claim that7Ff1pqH5 is the current build. The retained standalone
input-controller-pause/options and input-touch-orientation JSON reports now
identify a later DSZTXMt6 run, also with no reported errors/missing assets.
Neither set verifies physical devices or every original native-page controller
flow added later. Current non-full-campaign requirements and proposed focused
checks are separated in `noncampaign-ui-verification-ledger.md`.
