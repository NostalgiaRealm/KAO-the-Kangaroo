# Installed Firefox validation

`node tools/validate_firefox.mjs` runs the system `/usr/bin/firefox` with an owned, isolated profile and a reflink copy of the current production `dist` directory. It starts a loopback HTTP server for that snapshot and uses Firefox's standard WebDriver BiDi endpoint. No geckodriver or patched Playwright browser is installed, and the user's browser profile is not opened.

The recorded Firefox158.0 run passes23 trusted pointer/key actions: startup video skip, original animated menu, Normal game entry, checkpoint placement, movement, BackToMap, named slot1 save, page reload, Continue through the map, manual KAO1.SAV loading, and normal level entry with100 health and1 checkpoint. The original menu has94 geometries and12 textures; level1 has no missing models. WebGL2 renders at1280×960 without a lost context. The renderer string is Firefox's masked label, so it is not evidence of a particular graphics-card model or backend.

The run records0 page errors and0 unexpected network failures. Firefox reports `NS_BINDING_ABORTED` when the map music request is intentionally replaced; this remains in `mediaCancellations`, separate from unexpected failures. The earlier build showed the corresponding rejected playback promise as a status message. The corrected generation-aware audio handling is verified by an empty status after saving. No autoplay policy or audio preference was changed, but audible output/synchronization was not measured.

`evidence/browser/firefox-validation.json` contains the browser build, production index/bundle hashes, UI steps, state observations, errors, media cancellation and process cleanup. The menu, level1, saved-map and reloaded screenshots use the same `firefox-` prefix. Both owned browser and server PIDs are verified gone after the run. Earlier `*-probe-*` records describe harness corrections, not product failures; `firefox-before-audiofix-*` retains the expected music cancellation result before correction.

This is a bounded Linux headless browser flow, not full campaign, device, cross-OS, visual parity, physical controller or sound synchronization validation. Production snapshots and disposable profiles are retained under `.local/reference/firefox-*` for inspection.

The protocol follows Mozilla's [BiDi connection documentation](https://developer.mozilla.org/en-US/docs/Web/WebDriver/How_to/Create_BiDi_connection). Trusted key codes follow the [WebDriver keyboard actions specification](https://w3c.github.io/webdriver/#keyboard-actions): U+E006 sends physical Enter; U+E007 represents NumpadEnter. Script evaluation only reads the application's UI/debug state; pointer/key actions perform navigation and gameplay.

The refreshed `firefox-player-presentation-validation.json` repeats the23-action
flow on `index-CqcRLjOD.js`: Firefox158.0, zero page/unexpected network errors,
RGB8/8/8, stencil8,48,000Hz device audio and the source-derived hero-position
listener. Both owned processes are gone after cleanup. This refresh includes
the integrated hurt/accessory lifecycle; it does not exercise a space-level
route or measure audible output.

## Managed audio and HUD refresh

Build `index-d7GSns6o.js` passes the same23 trusted Firefox158 actions with
zero JavaScript or network failures: startup/menu, Normal Level1 entry,
checkpoint, movement, Back to Map, named save, reload, Continue and named load.
The renderer reports RGB8/8/8 with stencil8; real-time audio uses48000Hz.
The source listener check at the stationary entry passes after moving the
mixer to its documented prephysics phase. Both owned Firefox and HTTP-server
processes are closed. See `firefox-managed-audio-validation.json`; no full
campaign or native waveform equality is claimed.

## Entry and retry boundary refresh

`FIREFOX_TEST_TAG=firefox-CSdXgknD node tools/validate_firefox.mjs` passes the same
23 trusted actions on `index-CSdXgknD.js`, with zero page errors and unexpected
network failures. RGB8/8/8, stencil8 and48000Hz output remain confirmed. This
build includes independent player phase, initial automatic checkpoint/bootstrap,
queued placement and distinct retry/bonus-return dispatch boundaries. The
Firefox flow exercises ordinary entry, placement and persistence; the deeper
retry/portal checks belong to the separate Chromium reports. Exact bundle hashes,
observations and cleanup are in `firefox-CSdXgknD-validation.json`.

## Input and surface correction refresh

`index-7Ff1pqH5.js` passes the same 23 trusted pointer/key actions in installed
Firefox 158 with no page or unexpected network errors. RGB8/8/8, stencil8 and
48000Hz device output are retained. The isolated owned browser/server both
exit, as recorded in `evidence/browser/firefox-7Ff1pqH5-validation.json`.
This checks keyboard/menu/save integration; synthetic Gamepad and touch
orientation cases remain scoped to the separate Chromium tests.

## Ice and speed-power refresh

`index-Bq65D7IE.js` passes the same23 trusted actions on installed Firefox158
with zero browser/unexpected network errors. RGB8/8/8, stencil8 and48000Hz device
output remain confirmed. Both owned processes exit. See
`evidence/browser/firefox-Bq65D7IE-validation.json`. The focused authored ice and
speed-pickup traversals run in Chromium; this Firefox check covers ordinary
entry, keyboard movement, checkpoint placement, menus and save persistence.
