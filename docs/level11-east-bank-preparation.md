# Level11 island-to-east-bank preparation

These checks use exact archived D7 source through `tools/run_frozen_planner.py` and fresh actual course2 captures after the ordinary Bonus11 return. No browser, inspector, Wine, live state or save was accessed by the detached planner.

The actual bonus-return capture at10394 was on the island at[2004.099976,−307.631104,−2208],100health/573coins/1life. `rest-island-stage` passed the model and then actual input, ending actual10727 at[2195.523193,−307.891113,−2319.326660]. The separate `rest-third-stone-jump` then passed from that actual phase and landed ordinarily on pal3; actual pause11026 was[2431.256348,−418.397888,−2271.688965], grounded315876.

The original center-to-bank target[2660,−2530] was rejected by the next model: its345unit diagonal fell short and crossed minimumY at11251 near[2576.398,−544.527,−2437.621]. No corresponding live jump was sent.

`tools/plan_level11_rest_support.mjs` queried the frozen collision implementation with actual pal3 transforms and object state. `evidence/browser/level11-rest-bank-support.json` contains29queries. Pal3 supports[2485,−2320] but does not support[2500,−2305] or[2500,−2320]. The closer bank target[2610,−2480] has flat material0 support at−357.7545, owner203954. These are point checks, not swept-clearance proof; the subsequent full player models establish the bounded route predictions.

The supported edge walk in `tools/routes/level11-third-stone-edge.json` passed both detached and actual input. Actual pause11146 was[2482.127197,−345.176605,−2310.725830],100health/573coins/1life. The fresh `third-stone-edge` capture drives the final models:

- `level11-short-east-bank-jump.json`, section `short-east-bank-jump`: face[2610,−2480], neutral8, ordinary jump held75ticks, require landing, neutral24. The model ends11341 at[2615.357422,−357.754486,−2488.551270], grounded203954.
- `level11-east-bank-land-and-stage.json`, section `east-bank-land-and-stage`: same single jump and confirmed landing, then ordinary ground walk toward[2730,−2570] and neutral24. Model ends11456 at[2723.104004,−357.754578,−2565.828125], grounded203954. Minimum enabled-enemy horizontal distance282.11; all sampled health100, no fall, unchanged573coins/1life.

The latter is the recommended bounded live command. It neither chains a second jump nor initiates the next seal encounter. Its actual execution/landing must be recorded separately. Relevant reports are `level11-continuation-course2-latest-third-stone-edge-{short-east-bank-jump,east-bank-land-and-stage}-D7-wt8RR.json`. No product source was changed.
