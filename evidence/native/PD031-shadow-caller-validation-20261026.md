# PD031 focused validation

The ordinary production caller now uses the existing cached movement plane and departure scale, and suppresses the hero shadow while a vehicle is attached. It retains the displayed/interpolated/retry position and the existing body/angel/Look visibility expression. The source change is limited to a pure adapter in `src/shadows.js` and its import/call in `src/main.js`; the geometry kernel, floor producers, physics and original assets are unchanged.

Four new caller checks passed on their first execution (133.940416 ms), followed by only the two existing hero geometry/fog checks (64.298579 ms). Zero failures or retries occurred. The fixtures reuse two supplied Level10/EXTRA attached, nonhidden controlled states, and original departure scales1,0.5,0. They exercise the actual shadow geometry, cached-plane identity, no fresh floor access, explicit vehicle exclusion, unchanged caller visibility, and null/zero/retry handling. All product JS and test hashes stayed unchanged during execution.

These are component/source checks. No original native code, browser, Wine, campaign, build or full suite was run. They do not establish complete original culling, disabled-player policy, demo playback or pixel parity. The missing-floor/NoGravity presentation-plane follow-up is separately proposed and was not implemented or tested here.
