# FAIRBIT — Phase C Monetary Policy Analysis

**Status:** Schedule 1 is **OWNER APPROVED** (2026-12-16). The owner approval
record is `PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`. The height convention
(recommended Interpretation A) and final `MAX_MONEY` **require further owner
approval**. Schedules 2 and 3 are historical alternatives and are not approved.
**Date:** 2026-12-16
**Branch:** `fairbit`

**Simulation and verification:** `fairbit-docs/research/monetary_simulation.py`
and `fairbit-docs/research/monetary_verification.py` (Python 3.12.3, exact
integer arithmetic only; no floating point is used in any schedule calculation
or in either script). Reproduce with:

```text
python3 fairbit-docs/research/monetary_simulation.py
python3 fairbit-docs/research/monetary_verification.py --emit-vectors fairbit-docs/research/monetary_vectors.json
```

## 1. Units and Accounting Conventions

- `COIN = 100,000,000` atomic units per FBT (same precision as Bitcoin Core
  `src/consensus/amount.h`).
- `MAX_SUPPLY = 210,000,000 * COIN = 21,000,000,000,000,000` atomic units.
- Genesis height 0 has subsidy 0 (**Proposed**, see genesis document).
- Epoch 0 starts at height 1.
- All reward values below are in atomic units unless marked FBT.
- Integer division is floor division for positive values; the C++ expressions
  use unsigned/positive `int64_t` values, so C++ `/` truncation toward zero and
  floor division are identical for these non-negative amounts.
- The maximum supply cap is a hard bound. No schedule below reaches or exceeds
  `MAX_SUPPLY` under exact integer rounding.

## 2. Finding on the Original Proposed Numbers

The original working proposal was: 100 FBT initial reward, 4.32% reduction every
43,200 blocks. With exact rational math, the geometric sum is:

```text
initial_reward * epoch_length / (1 - 0.9568)
= 100 FBT * 43,200 / 0.0432
= 100,000,000 FBT
```

So those numbers produce a theoretical total of **100,000,000 FBT**, not
210,000,000 FBT. The 210,000,000 target requires changing at least one parameter.
The three schedules below show the main ways to correct it.

## 3. Schedule 1 — Scaled Halving (OWNER APPROVED 2026-12-16)

**Mechanism:** Bitcoin-style halving with a 60-second-block-scaled era length.

**OWNER APPROVED parameters:** initial subsidy 100 FBT; 1,050,000 eligible
blocks per halving era; integer-only right shift; truncate downward; residual
dust remains unissued; genesis reward 0; no premine. The formula below uses the
**RECOMMENDED** Interpretation A height convention, which **requires further
owner approval** (see section 3.1).

**Formula** (height `h >= 1`):

```text
era = (h - 1) / 1,050,000        (integer division)
subsidy(h) = (100 * COIN) >> era  if era <= 33
subsidy(h) = 0                    if era >= 34
subsidy(0) = 0
```

Parameters:

1. Initial block reward: 100 FBT = 10,000,000,000 atomic units.
2. Reduction mechanism: right shift by 1 bit every era (50% reduction).
3. Epoch length: 1,050,000 blocks. At 60 s target spacing, that is about
   730 days (2 years) per era.
4. Exact integer arithmetic: one right shift on `int64_t`. No floating point.
5. Atomic-unit rounding: right shift truncates toward zero (drops the low bit
   when the value is odd). This produces the rounding dust listed below.
6. Total theoretical issuance: 210,000,000 FBT exactly
   (`100 * COIN * 1,050,000 * 2`).
7. Total actual issuance under integer rounding:
   **20,999,999,988,450,000 atomic units = 209,999,999.8845 FBT**.
8. Remaining supply after each epoch: see table below; the cap is never
   exceeded.
9. Terminal reward behavior: reward is 0 from era 34. Last issuing height is
   `33 * 1,050,000 + 1,050,000 = 35,700,000`; height `35,700,001` gets 0.
10. Maximum supply enforcement: `ConnectBlock` requires coinbase output
    `<= nFees + subsidy(height)`. Since the subsidy function is deterministic
    and its infinite sum is `20,999,999,988,450,000 <= MAX_SUPPLY`, cumulative
    issuance can never exceed the cap. No cumulative-total state is required.

Simulation results (exact integers):

| Metric | Value |
|---|---|
| Nonzero reward eras | 34 (eras 0..33) |
| Last issuing height | 35,700,000 |
| Theoretical total | 21,000,000,000,000,000 atomic units = 210,000,000 FBT |
| Actual total | 20,999,999,988,450,000 atomic units = 209,999,999.8845 FBT |
| Rounding loss vs theoretical | 11,550,000 atomic units = 0.1155 FBT |
| Cap remaining | 11,550,000 atomic units = 0.1155 FBT |
| Cap exceeded | NO |

Selected epoch boundaries:

| Era | Start height | End height | Reward/block (FBT) | Era issuance (FBT) | Cumulative (FBT) | Remaining to cap (FBT) |
|---|---|---|---|---|---|---|
| 0 | 1 | 1,050,000 | 100.00000000 | 105,000,000.00000000 | 105,000,000.00000000 | 105,000,000.00000000 |
| 1 | 1,050,001 | 2,100,000 | 50.00000000 | 52,500,000.00000000 | 157,500,000.00000000 | 52,500,000.00000000 |
| 2 | 2,100,001 | 3,150,000 | 25.00000000 | 26,250,000.00000000 | 183,750,000.00000000 | 26,250,000.00000000 |
| 3 | 3,150,001 | 4,200,000 | 12.50000000 | 13,125,000.00000000 | 196,875,000.00000000 | 13,125,000.00000000 |
| 5 | 5,250,001 | 6,300,000 | 3.12500000 | 3,281,250.00000000 | 206,718,750.00000000 | 3,281,250.00000000 |
| 11 | 11,550,001 | 12,600,000 | 0.04882812 | 51,269.52600000 | 209,948,730.46350000 | 51,269.53650000 |
| 23 | 24,150,001 | 25,200,000 | 0.00001192 | 12.51600000 | 209,999,987.41050000 | 12.58950000 |
| 33 | 34,650,001 | 35,700,000 | 0.00000001 | 0.01050000 | 209,999,999.88450000 | 0.11550000 |

Boundary checks passed in the simulation:

- height 0 -> 0; height 1 -> `100 * COIN`.
- height 1,050,000 -> `100 * COIN`; height 1,050,001 -> `50 * COIN`.
- height `1 + 33 * 1,050,000` -> 1 atomic unit.
- height `1 + 34 * 1,050,000` = 35,700,001 -> 0.

### 3.1 Height-Convention Ambiguity (REQUIRES FURTHER OWNER APPROVAL)

The owner approved a 1,050,000 eligible-block halving interval and a 0-reward
genesis block, but did not separately approve how height maps to era. Two
interpretations were independently verified in `monetary_verification.py`:

**Interpretation A — Post-genesis eligible-block counting (RECOMMENDED):**
`subsidy(0) = 0`; for `h >= 1`, `era = (h - 1) // 1,050,000`. Era 0 is heights
1 through 1,050,000 (exactly 1,050,000 eligible blocks). Era 1 starts at
1,050,001; era 2 starts at 2,100,001; era 33 starts at 34,650,001; final
nonzero block is 35,700,000 (1 satoshi); first zero block is 35,700,001.
Actual total: **20,999,999,988,450,000 satoshis = 209,999,999.8845 FBT**;
residual: **11,550,000 satoshis = 0.1155 FBT**.

**Interpretation B — Conventional absolute-height division:** `subsidy(0) = 0`;
for `h >= 1`, `era = h // 1,050,000`. Era 0 is heights 1 through 1,049,999
(only 1,049,999 eligible blocks). Era 1 starts at 1,050,000; era 2 starts at
2,100,000; last nonzero block is 35,699,999; first zero block is 35,700,000.
Actual total: **20,999,989,988,450,000 satoshis = 209,999,899.8845 FBT**;
residual: **10,011,550,000 satoshis = 100.1155 FBT**. It issues exactly 100 FBT
less than Interpretation A.

Recommendation: **Interpretation A**, because it gives every full era exactly
1,050,000 eligible blocks as approved. It is **RECOMMENDED** and **requires
owner confirmation** before Phase D implementation. The previous wording in
this document used the Interpretation A formula; that formula is not settled
consensus until the confirmation is recorded.

## 4. Schedule 2 — Smooth Geometric, 100 FBT Start, 90,720-Block Epochs

**Mechanism:** a 4.32% reduction per epoch, with epoch length scaled up to
reach 210M while keeping the 100 FBT initial reward.

**Formula** (height `h >= 1`):

```text
epoch = (h - 1) / 90,720          (integer division)
R_0 = 100 * COIN
R_{e+1} = (R_e * 598) / 625        (floor integer division)
subsidy(h) = R_epoch if R_epoch > 0, else 0
```

`598 / 625 = 0.9568`, exactly `1 - 0.0432`.

Parameters:

1. Initial block reward: 100 FBT.
2. Reduction mechanism: multiply by 598/625 per epoch, floor after each epoch.
3. Epoch length: 90,720 blocks (about 63 days at 60 s).
4. Exact integer arithmetic: `R * 598` fits in `int64_t` for `R <= 210 FBT`
   (`2.1e10 * 598 = 1.26e13`), then integer division by 625.
5. Atomic-unit rounding: floor at each epoch transition.
6. Total theoretical issuance: 210,000,000 FBT exactly
   (`100 * COIN * 90,720 * 625 / 27`).
7. Actual total: **20,999,999,522,678,400 atomic units =
   209,999,995.226784 FBT**.
8. Remaining supply: see simulation output; never exceeds the cap.
9. Terminal reward: 0 from epoch 464; last issuing height 42,094,080.
10. Maximum supply enforcement: same coinbase bound rule; infinite sum of the
    deterministic subsidy function is below `MAX_SUPPLY`.

Simulation results:

| Metric | Value |
|---|---|
| Nonzero reward epochs | 464 (epochs 0..463) |
| Last issuing height | 42,094,080 |
| Theoretical total | 21,000,000,000,000,000 atomic units = 210,000,000 FBT |
| Actual total | 20,999,999,522,678,400 atomic units = 209,999,995.226784 FBT |
| Rounding loss vs theoretical | 477,321,600 atomic units = 4.773216 FBT |
| Cap remaining | 477,321,600 atomic units = 4.773216 FBT |
| Cap exceeded | NO |

Selected epoch boundaries:

| Epoch | Start height | End height | Reward/block (FBT) | Epoch issuance (FBT) | Cumulative (FBT) | Remaining to cap (FBT) |
|---|---|---|---|---|---|---|
| 0 | 1 | 90,720 | 100.00000000 | 9,072,000.00000000 | 9,072,000.00000000 | 200,928,000.00000000 |
| 1 | 90,721 | 181,440 | 95.68000000 | 8,680,089.60000000 | 17,752,089.60000000 | 192,247,910.40000000 |
| 2 | 181,441 | 272,160 | 91.54662400 | 8,305,109.72928000 | 26,057,199.32928000 | 183,942,800.67072000 |
| 11 | 997,921 | 1,088,640 | 61.52233820 | 5,581,306.52150400 | 86,384,396.19438720 | 123,615,603.80561280 |
| 47 | 4,263,841 | 4,354,560 | 12.54858709 | 1,138,407.82080480 | 184,786,374.46318560 | 25,213,625.53681440 |
| 95 | 8,618,401 | 8,709,120 | 1.50664454 | 136,682.79266880 | 206,972,728.35543360 | 3,027,271.64456640 |
| 191 | 17,327,521 | 17,418,240 | 0.02171905 | 1,970.35221600 | 209,956,358.48402880 | 43,641.51597120 |
| 383 | 34,745,761 | 34,836,480 | 0.00000442 | 0.40098240 | 209,999,987.20713600 | 12.79286400 |
| 463 | 42,003,361 | 42,094,080 | 0.00000001 | 0.00090720 | 209,999,995.22678400 | 4.77321600 |

Rounding note: the iterative recurrence loses more dust than the exact rational
floor `floor(R_0 * 598^e / 625^e)`. At epoch 10 the iterative value is
6,430,010,264 versus exact-floor 6,430,010,267 (difference 3 atomic units); the
difference stays small. The recurrence is chosen because it needs only 64-bit
arithmetic per step, but any implementation must follow the same recurrence
exactly.

## 5. Schedule 3 — Smooth Geometric, 210 FBT Start, 43,200-Block Epochs

**Mechanism:** keeps the proposed 30-day epoch length and 4.32% reduction, and
scales the initial reward from 100 FBT to 210 FBT to reach 210M.

**Formula** (height `h >= 1`):

```text
epoch = (h - 1) / 43,200
R_0 = 210 * COIN
R_{e+1} = (R_e * 598) / 625
subsidy(h) = R_epoch if R_epoch > 0, else 0
```

Parameters:

1. Initial block reward: 210 FBT = 21,000,000,000 atomic units.
2. Reduction mechanism: multiply by 598/625 (floor) per epoch.
3. Epoch length: 43,200 blocks (about 30 days at 60 s).
4. Exact integer arithmetic: `210 * COIN * 598 = 1.2558e14`, fits in `int64_t`.
5. Atomic-unit rounding: floor each epoch.
6. Total theoretical issuance: 210,000,000 FBT exactly
   (`210 * COIN * 43,200 * 625 / 27`).
7. Actual total: **20,999,999,761,876,800 atomic units =
   209,999,997.618768 FBT**.
8. Remaining supply: see table; never exceeds cap.
9. Terminal reward: 0 from epoch 480; last issuing height 20,736,000.
10. Maximum supply enforcement: same coinbase bound rule.

Simulation results:

| Metric | Value |
|---|---|
| Nonzero reward epochs | 480 (epochs 0..479) |
| Last issuing height | 20,736,000 |
| Theoretical total | 21,000,000,000,000,000 atomic units = 210,000,000 FBT |
| Actual total | 20,999,999,761,876,800 atomic units = 209,999,997.618768 FBT |
| Rounding loss vs theoretical | 238,123,200 atomic units = 2.381232 FBT |
| Cap remaining | 238,123,200 atomic units = 2.381232 FBT |
| Cap exceeded | NO |

Selected epoch boundaries:

| Epoch | Start height | End height | Reward/block (FBT) | Epoch issuance (FBT) | Cumulative (FBT) | Remaining to cap (FBT) |
|---|---|---|---|---|---|---|
| 0 | 1 | 43,200 | 210.00000000 | 9,072,000.00000000 | 9,072,000.00000000 | 200,928,000.00000000 |
| 1 | 43,201 | 86,400 | 200.92800000 | 8,680,089.60000000 | 17,752,089.60000000 | 192,247,910.40000000 |
| 11 | 475,201 | 518,400 | 129.19691028 | 5,581,306.52409600 | 86,384,396.20665600 | 123,615,603.79334400 |
| 47 | 2,030,401 | 2,073,600 | 26.35203299 | 1,138,407.82516800 | 184,786,374.62980800 | 25,213,625.37019200 |
| 95 | 4,104,001 | 4,147,200 | 3.16395364 | 136,682.79724800 | 206,972,728.73481600 | 3,027,271.26518400 |
| 191 | 8,251,201 | 8,294,400 | 0.04561010 | 1,970.35632000 | 209,956,359.32150400 | 43,640.67849600 |
| 383 | 16,545,601 | 16,588,800 | 0.00000934 | 0.40348800 | 209,999,989.15632000 | 10.84368000 |
| 479 | 20,692,801 | 20,736,000 | 0.00000001 | 0.00043200 | 209,999,997.61876800 | 2.38123200 |

## 6. Comparison

| Criterion | Schedule 1: Halving | Schedule 2: Smooth, 100 start, 63-day epoch | Schedule 3: Smooth, 210 start, 30-day epoch |
|---|---|---|---|
| Predictability | Very high; fixed 50% steps at known heights, every 2 years | High; small known step every 63 days | High; small known step every 30 days |
| Implementation complexity | Very low; one right shift, same pattern as upstream `GetBlockSubsidy` (though parameterized) | Medium; 464-step rational recurrence or exact big-integer formula; more consensus surface | Medium; 480-step recurrence; larger initial reward |
| Auditability | Excellent; closed-form total `100*COIN*1,050,000*2` and 34 nonzero eras | Good; exact sum verified by script, but recurrence rounding needs careful cross-implementation checks | Good; same as Schedule 2 |
| Rounding dust | 0.1155 FBT (smallest) | 4.773216 FBT | 2.381232 FBT |
| Mining incentives | Strong early issuance (first era is 50% of supply), abrupt 50% cuts every ~2 years, proven Bitcoin-like model | Smoother incentive decay, smaller shocks, but lower early reward per block | Smooth decay, same early epoch issuance as Schedule 2/6, higher initial per-block reward |
| Long-term issuance | Ends at ~68 years (35.7M blocks); tail mostly zero | Ends at ~80 years (42.1M blocks) | Ends at ~39 years (20.7M blocks); shortest tail of the three |
| Number of distinct nonzero eras | 34 | 464 | 480 |
| Risk of implementation divergence | Lowest | Higher (recurrence rounding, many epochs) | Higher |
| Relation to owner's original numbers | Changes epoch length to 1,050,000 blocks; keeps 100 FBT start | Keeps 100 FBT start and 4.32% rate; changes epoch to 90,720 blocks | Keeps 4.32% rate and 43,200-block epoch; changes initial reward to 210 FBT |

## 7. Recommendation and Owner Approval

**OWNER APPROVED (2026-12-16): Schedule 1 (scaled halving).** The rationale
below was the recommendation presented before approval.

Reasons:

1. It has the smallest consensus surface. It reuses the right-shift structure
   already present in upstream `GetBlockSubsidy()` (`src/validation.cpp` line
   1833), with only the initial amount, era length, and start-height accounting
   changed.
2. It is the easiest to audit independently: the theoretical total is exactly
   `100 * COIN * 1,050,000 * 2 = 210,000,000 FBT`, and the actual total is
   verified by direct integer sum (209,999,999.8845 FBT).
3. It has the smallest rounding loss (0.1155 FBT) and only 34 nonzero eras.
4. Its 50% halving model is simple to explain to miners and users, and it
   avoids the recurring rational-multiplication recurrence that creates more
   implementation surface in consensus code.
5. Its trade-off is the abrupt 50% reward cut every ~2 years. This is a
   deliberate, predictable incentive structure, similar in shape to Bitcoin's.

Schedule 3 is the recommended alternative if the owner prioritizes small,
smooth reward changes every 30 days and accepts the extra recurrence complexity.
Schedule 2 keeps the 100 FBT start but stretches each epoch to about 63 days.

The owner approved Schedule 1, the 210,000,000 FBT cap, zero genesis reward, no
premine, integer-only right shift, downward rounding, and unissued residual
dust on 2026-12-16; see `PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`. The height
convention (recommended Interpretation A) and the final `MAX_MONEY` value still
require owner approval. Schedules 2 and 3 are historical alternatives and are
not approved.

## 8. Exact Maximum Supply Enforcement (All Schedules)

For any approved schedule, consensus enforcement is:

1. `GetBlockSubsidy(height)` is a pure deterministic integer function.
2. The schedule is proven and tested so that
   `sum_{h=1..infinity} GetBlockSubsidy(h) <= MAX_SUPPLY`.
3. In `ConnectBlock` (`src/validation.cpp` line 2608), the coinbase output value
   must be `<= nFees + GetBlockSubsidy(height)`; otherwise the block is invalid
   (`bad-cb-amount`).
4. Therefore no valid block can create more subsidy than the schedule, and the
   total of all subsidies is at most `MAX_SUPPLY`.
5. `MAX_MONEY` is set to the approved maximum so single outputs cannot exceed
   the total cap; its arithmetic uses must be audited for `int64_t` overflow.

No cumulative-supply counter is needed for these schedules because the
subsidy function itself is bounded. If the owner later adds a rule that mints
residual dust or changes issuance dynamically, cumulative accounting would be
needed and must be specified separately.

## 9. Unresolved Decisions and Corrections

- Schedule 1, cap, zero genesis reward, no premine, integer right shift,
  downward rounding, and unissued residual dust: **OWNER APPROVED 2026-12-16**.
- Height convention: **RECOMMENDED Interpretation A; REQUIRES FURTHER OWNER
  APPROVAL**. Interpretation B issues 100 FBT less and shifts all boundaries.
- Exact `MAX_MONEY` value: **RECOMMENDED `210,000,000 * COIN`; REQUIRES FURTHER
  OWNER APPROVAL**.
- Whether to make coinbase maturity or era parameters compile-time constants
  or `Consensus::Params` fields: **UNRESOLVED** (Recommended: fields only
  where needed for FAIRBIT chains; do not break shared Bitcoin tests).
- Recorded correction: an earlier Phase C draft described
  `MAX_MONEY = 210,000,000 * COIN` as about 0.44% of `INT64_MAX`; the correct
  ratio is about 0.23% (about 0.2277%). This does not change the monetary
  totals or the safety conclusion.
- Owner confirmation that no premine, founder allocation, treasury, or hidden
  issuance is allowed: **OWNER APPROVED** (premine: None).
