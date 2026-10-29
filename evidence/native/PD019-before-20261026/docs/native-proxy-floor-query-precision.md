# Ordinary proxy floor-query arithmetic — prospective PD019

Prepared2026-10-26 before any product edits for this correction. PD017 covers
plane generation; this record concerns the separate triangle floor evaluator
using identical already captured original planes and vertices.

## Original behavior and evidence

Installed original`kao.exe` has SHA-256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
Ordinary dynamic-proxy reader`00444e90` admits upward faces, and source
two-sided downward faces, excludes face flag0x4000, then invokes`00444990`
when the owner's dynamic-plane flag is set and face flag0x40 is clear.
This helper reverses native face corners according to normalY, compares
three separately rounded edge products, then computes height with PC24
products, additions and division. It requires height greater than the current
best and no greater than the maximum height.

The port's`nativeFloorHit` currently accepts either winding through double
precision edge cross products and rounds only the completed plane-height
expression. Executing the entire unmodified`00444990` function on retained
PD017 world geometry at control word007f gives2,216 controlled queries over
21 cases: face centroids, three edge midpoints, three vertices and one outside
point per eligible face. Inputs and maximum height are float32. The fixture
sets the previous best to-1e30 and maximum to1e30 to isolate per-face evaluation;
it does not execute owner broadphase or competing-face selection.

There are1,595 original accepted queries. Current port evaluation differs on
seven edge admissions and595 heights where both accept. All seven admission
differences occur on original Bonus16`kolo7` wheel samples. A diagnostic using
the source instruction order agrees on every admission and accepted height bit
pattern, including negative zero. It is a candidate formula, not product code.

The largest height difference is36.088321685791016 on a nearly vertical
Level3 conveyor face at a controlled vertex. Such planes amplify cancellation
and are not a demonstrated player contact or gameplay defect. Restricting
these samples to abs(normalY)>0.05 gives a maximum0.00347137451171875 difference;
above0.8 it is0.00025177001953125. No live scene effect or broad prevalence is
inferred from deliberately selected geometric boundaries.

## Proposed boundary

After independent review, use a dedicated source-order floor helper only on
parts explicitly marked as ordinary original proxy planes by PD017. Keep
the existing general evaluator for unmarked, static/moving map and vehicle
geometry. Preserve face eligibility, requested minimum slope, owner masks,
triangle enumeration, floor ranking, support identity and broadphase policy.
Do not silently change quadrilateral evaluation or minimum/maximum query setup.

For a marked ordinary triangle, reflect prepared Z to native Z and use the
original A,C,B corner order, reversing for negative normalY. Compare separately
rounded products for each edge using<=. Compute the two X/Z products, their
sum, addition of plane distance and division by normalY with PC24 rounding;
negate the result as the original FCHS does. Return the existing output shape.
The general port handles winner ranking outside the helper; that contract is
unchanged and must be clearly distinguished from the bounded native fixture.

Before implementation, independently review the probe ABI, source winding,
caller eligibility and actual consumers. Focused validation should use the
2,216 original results through both helper and marked production adapter,
retain unchanged unmarked/vehicle/map behavior, and check affected moving
support integration only. Any need for extra maximum/best-height boundaries
must be source-driven and separately recorded. No campaign, Wine or full test
suite is planned.

## Retained investigation

- `tools/native/review_proxy_floor_queries.py`
- `tools/compare_proxy_floor_queries.mjs`
- `evidence/native/proxy-floor-queries-original-20261026.json`
- `evidence/native/proxy-floor-queries-comparison-20261026.json`
- `evidence/native/proxy-collision-planes-original-20261026.json`

The original fixture binds the executable, source exports, helper and retained
geometry. No pose or plane kernel was rerun. No product code was changed by
this investigation. Independent review and registration precede implementation.
