# Isolated production retry fixture

`tests/browser/checkpoint-retry.spec.js` contains two production-browser tests:
a fresh Normal game without a placed flag, and the same game with a checkpoint
placed using trusted Enter. Both use the ordinary startup and New Game UI.
Original `41b9a0(0)` automatically archives the post-initialization world at0
without spending an item or displaying a flag. The first case retries that
automatic archive; it does not represent an absent checkpoint archive.
The only test response modification appends `c_Denis.vHurt(200):80` to the
original Level1 initialization script. The existing event scheduler invokes
that original command at tick320, after release-mode damage protection ends.
Spawn, geometry, running scripts, clocks and runtime objects are untouched.

The read-only RAF observer records `retryDispatch`, local player phase,
particle clocks, the retained draw latch and subsequent simulation. It checks
the source distinction between one tick0 bootstrap and a nonzero saved tick
rendered without a world update, then verifies latch release and phase
progress from the actual number of subsequent logical updates. It does not
assume a particular display refresh rate or require every8ms update to be
visible in a browser frame.

Both cases check the detached initial-entry record: dispatch0 completed,
next/player tick1, local phase1, particle tick0 and entry cooldown125. The
zero retry case expects checkpoint time0 and last-load time0, while the carried
flag count remains1. The separate asynchronous-loading case in
`tests/browser/platform.spec.js` also holds initialization paused, proving
the first visible state has exactly that one bootstrap and remains unchanged
until trusted Resume.

Each case normally needs about9.4seconds of gameplay plus startup/loading.
An18-second gameplay observation bound and45-second total test timeout prevent
an indefinite wait. Reports are separate:

- `evidence/browser/checkpoint-retry-zero.json`
- `evidence/browser/checkpoint-retry-nonzero.json`

They include the original scene response hash, exact appended command, bundle
name, observed states and browser errors. This is a test-triggered death and
archive integration check, not an earned hazard route or native pixel match.
Preparing or listing these tests is not evidence that they passed in a browser.

The CPU tests in `tests/checkpoint-retry-fixture.test.js` verify that the fixture
preserves every original scene field except the appended command, and that
the real event scheduler/player damage handler applies it once at tick320.
Run the browser tests against the explicitly selected frozen build:

```sh
npx playwright test tests/browser/checkpoint-retry.spec.js
```

The test command does not rebuild the production site.
