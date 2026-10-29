# Level11 cadence sensitivity gate

`run_earned_level11_section.py` accepts optional `--model-cadences 5,10`.
The default remains5. Values must be distinct comma-separated integers1–16.
Each model uses the same captured actual pause and route, with its own verified
frozen product workspace. Every requested model must execute successfully and
return `result.ok === true` before the wrapper can call the live input driver.
A failed model never triggers a retry or live movement. All requested models
are attempted once; each has a retained log, outcome and receipt entry.

Cadence5 keeps the historical model JSON and log names. Other cadences append
`-cadenceN` before `.json` / `.log`. All requested output/log paths are checked
for existing evidence before prediction. The receipt records `modelCadences`
and `models`; the old `model` field remains for cadence5 compatibility.
The planner records its cadence and the wrapper verifies that it matches.

This screens sensitivity to the detached controller's observation interval.
It does not simulate actual browser/key-delivery timing or establish that a
route is safe. Existing ordinary-input, final support/owner and no-retry guards
remain necessary. Do not interpret two passing predictions as earned traversal.

Argument shape (not executed as part of this change):

```sh
python3 tools/run_earned_level11_section.py earned-level11-RUN BEFORE ROUTE SECTION AFTER \
  --bundle index-D7-wt8RR.js --model-cadences 5,10
```

Focused checks: `python3 tests/level11_model_cadences_test.py` passes three pure
tests for bounds/duplicates, historical and distinct output names, and the
all-requested-models pass gate. Python compilation and planner syntax checks
pass. No live wrapper, browser, frozen route model or game input was run to
validate this small tool change.
