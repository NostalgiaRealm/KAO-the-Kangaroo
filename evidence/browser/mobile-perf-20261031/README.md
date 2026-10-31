# Phone performance, level.01 (2026-10-31)

Benchmark: `tools/mobile-performance.mjs`, 800×360, DPR 2, 8× CPU throttle, Chrome 145 headless, SwiftShader.

- `baseline-DeBn_U0R-*.json`: before.
- `final-954x429-*.json`: `index-DpiFT5TT.js`. `final-C5H87eci-*.json`: final build.
- `scale-826x372-*.json`, `scale-1074x484-*.json`: the other pixel budgets tried.
- `trace-final.json`, `trace-baseline.json`, `trace.mjs`, `cmp.cjs`: per-tick gameplay comparison with the same input tick.
- `touch-controls-*.json`: touch cases. `webkit-*.json`: Playwright WebKit startup to level.01.

Details and limits: `docs/post-decompilation-changes.md`, PD101–PD155.
