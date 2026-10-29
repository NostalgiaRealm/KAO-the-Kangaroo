# Prepared supervised waterchain runner — not executed

The user stopped campaign traversal on2026-10-25. This tool is retained
preparation, not authorization to resume the current paused profile. Root owns
state preservation. Development performed no browser connection, model run,
live wrapper invocation, ordinary game input, save write or checkpoint restore.

`run_level11_waterchain.py` delegates all eventual movement to the existing
`run_earned_level11_section.py` wrapper. It defaults to static dry-run, one
crossing and one phase candidate. Execution requires an explicit `--execute`.
The supplied plan pins D7, the owned label, cadences5/10, exact route hashes,
section names, source owners and target owners. Different chains require a
separate explicit starting capture; the runner never crosses their intervening
land or infers a new starting platform.

| Chain | Explicit prepared owner sequence |
|---|---|
|First, remaining from pal6|328714 →334216 →336050 →bank69930|
|Second, from pal9|339718 →343386 →341552 →319544 →337884 →bank14552|
|Upper, from pal14|321378 →317710 →326880 →314042 →bank1490|

The plan uses stable-candidate edge stages and jump90-aligned moving targets.
Bank jump bases use the reviewed deeper jump60-settled routes from
`level11-bank-settlement-candidates.json`; upper uses its separate
`level11-upper-bank-settlement-candidates.json` to retain minimumY−305.
These bank targets have static support-probe evidence, not traversal proof.

For each explicit crossing the runner:

1. Checks the retained actual capture's provenance, tick, paused state, health,
   fall/death counters and source support. The wrapper rechecks the same live
   pause before accepting that capture and predicts both cadences.
2. Runs the ordinary edge section only if both models pass; requires the
   wrapper's actual success plus captured grounded source owner afterward.
3. Generates phase candidates from that actual edge capture with the existing
   phase helper. It reads the printed route/first section, checks the target
   owner, and sends each chosen candidate through the same two-cadence wrapper.
4. Considers a later phase candidate only when every previous model executed
   successfully but at least one rejected, the receipt records the unchanged
   actual pause, and there is neither live evidence nor a live-driver command.
   The next wrapper must reverify the same pause. Tool errors or actual failures
   stop immediately. `--phase-candidates` explicitly bounds this at1–3.
5. After actual success, checks the final Pause and separate after-capture
   agree, are grounded on the intended target, and have health>0/fall0/death0.
   Only then updates its progress JSON and considers the next explicit crossing.

No automatic actual retry, Load, New Game, death recovery or checkpoint request
exists. The wrapper releases held keys in its ordinary driver cleanup. The
runner sends no independent keys. Progress JSON is an evidence journal, **not
a game checkpoint/save**. Existing output namespaces, receipts, captures,
models and logs reject; original evidence is not overwritten.

Static example, safe while the campaign remains stopped:

```sh
python3 tools/run_level11_waterchain.py tools/routes/level11-supervised-waterchains.json \
  --chain first --start pal7 --before pal7-center-land \
  --run-id future-water-review --max-crossings 2 --phase-candidates 2
```

This does not inspect the live page or assert that its example before-tag exists.
The checks performed were three pure plan/endpoint/rejection tests, Python syntax,
all24 supplied route-section parses, dry-run validation of all three plans, and
a read-only guard check against retained actual pal6 tick23047. No prediction or
live route was run. Timing sensitivity and static support probes are not safety
or earned-completion claims.
