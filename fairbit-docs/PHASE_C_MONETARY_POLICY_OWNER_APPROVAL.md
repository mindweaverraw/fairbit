# FAIRBIT — Monetary Policy Owner Approval Record

**Status:** Approval record. This document records the owner's explicit
approval of FAIRBIT monetary policy Schedule 1. It does not authorize source
code changes or Phase D implementation.
**Date of approval:** 2026-12-16
**Branch:** `fairbit`
**Baseline:** Bitcoin Core v32.1 at `f0de87f040621468b956f01f526a43a010310501`

## Status Labels Used in FAIRBIT Documents

- **OWNER APPROVED** — explicitly approved by the owner. Do not change silently.
- **RECOMMENDED** — proposed by the research work, still awaiting owner approval.
- **PROPOSED** — a concrete design choice awaiting owner approval.
- **UNRESOLVED** — no choice has been made.
- **REQUIRES FURTHER OWNER APPROVAL** — must be approved before use in code or
  tests that depend on it.

## 1. Owner Approval

On **2026-12-16**, the owner explicitly approved the FAIRBIT monetary policy
design named **Schedule 1 — Halving-based issuance**.

The approval covers exactly the parameters and rules listed in section 2. It
does not approve any other monetary rule, any source-code change, any genesis
constant, or the start of Phase D.

## 2. OWNER APPROVED Monetary Parameters and Rules

| Parameter or rule | Approved value | Status |
|---|---|---|
| Initial block subsidy | 100 FBT | OWNER APPROVED |
| Initial block subsidy in atomic units | `100 * COIN = 10,000,000,000` satoshis | OWNER APPROVED |
| Halving interval | 1,050,000 eligible blocks | OWNER APPROVED |
| Target block interval | 60 seconds | OWNER APPROVED |
| Theoretical maximum supply | 210,000,000 FBT | OWNER APPROVED |
| Genesis reward | 0 FBT | OWNER APPROVED |
| Premine | None | OWNER APPROVED |
| Subsidy calculation | Integer-only | OWNER APPROVED |
| Halving operation | Right shift | OWNER APPROVED |
| Rounding | Downward to whole satoshis | OWNER APPROVED |
| Residual rounding dust | Remains unissued | OWNER APPROVED |
| Issuance schedule name | Schedule 1 — Halving-based issuance | OWNER APPROVED |

Defined constants:

```text
COIN              = 100,000,000 satoshis per FBT
INITIAL_SUBSIDY   = 100 * COIN = 10,000,000,000 satoshis
HALVING_INTERVAL  = 1,050,000 eligible blocks
MAX_SUPPLY        = 210,000,000 * COIN = 21,000,000,000,000,000 satoshis
```

Intended subsidy sequence (per eligible block):

- Era 0: 100 FBT = 10,000,000,000 satoshis.
- Era 1: 50 FBT = 5,000,000,000 satoshis.
- Era 2: 25 FBT = 2,500,000,000 satoshis.
- Era 3: 12.5 FBT = 1,250,000,000 satoshis.
- Era 4: 6.25 FBT = 625,000,000 satoshis.
- Continue right shift by one bit per era until the subsidy is 1 satoshi.
- The next shift produces 0 satoshis; from then on the subsidy is permanently 0.
- The subsidy is never negative and never increases.

## 3. Independent Verification Results (Exact Integer Arithmetic)

Calculated independently by `fairbit-docs/research/monetary_verification.py`
and cross-checked by `fairbit-docs/research/monetary_simulation.py`. Both use
Python arbitrary-precision integers only. Neither script uses floating point.

Under recommended Interpretation A (see section 4):

| Metric | Value in satoshis | Value in FBT |
|---|---:|---:|
| Initial subsidy | 10,000,000,000 | 100.00000000 |
| Nonzero subsidy eras | 34 (eras 0 through 33) | — |
| Last nonzero subsidy height | 35,700,000 (subsidy 1 satoshi) | — |
| First zero-subsidy height | 35,700,001 | — |
| Theoretical maximum issuance | 21,000,000,000,000,000 | 210,000,000.00000000 |
| Actual integer-rounded issuance | 20,999,999,988,450,000 | 209,999,999.88450000 |
| Residual unissued rounding dust | 11,550,000 | 0.11550000 |
| Cap exceeded | No | No |

The independent closed-form check is:

```text
sum_{era>=0} (INITIAL_SUBSIDY >> era) = 2 * INITIAL_SUBSIDY - popcount(INITIAL_SUBSIDY)
                                      = 20,000,000,000 - 11
                                      = 19,999,999,989 satoshis per era-length group
```

Multiplied by `HALVING_INTERVAL = 1,050,000` eligible blocks per era:

```text
19,999,999,989 * 1,050,000 = 20,999,999,988,450,000 satoshis
```

This matches the two target figures supplied by the owner:
**209,999,999.8845 FBT** actual issuance and **0.1155 FBT** residual dust.

## 4. Height Convention — RECOMMENDED, Requires Further Owner Approval

The owner approved a halving interval of **1,050,000 eligible blocks** and a
**zero-reward genesis block**. The owner did not separately approve how the
block height maps to an era. The two possible interpretations produce
different issuance by exactly one 100 FBT block.

### Interpretation A — Post-genesis eligible-block counting (RECOMMENDED)

```text
subsidy(0) = 0
for height >= 1:
    era = (height - 1) // 1,050,000
    subsidy(height) = INITIAL_SUBSIDY >> era
```

| Boundary | Height |
|---|---:|
| Genesis height | 0 |
| First eligible block | 1 |
| Last block of era 0 | 1,050,000 |
| First block of era 1 | 1,050,001 |
| Last block of era 1 | 2,100,000 |
| First block of era 2 | 2,100,001 |
| First block of era 33 (last nonzero era) | 34,650,001 |
| Final nonzero subsidy block | 35,700,000 (1 satoshi) |
| First zero-subsidy block | 35,700,001 |

Era 0 contains exactly 1,050,000 eligible blocks (heights 1 through
1,050,000). Every later full era also contains exactly 1,050,000 blocks.
Genesis (height 0) is excluded because its reward is 0.

Actual issuance under Interpretation A:
**20,999,999,988,450,000 satoshis = 209,999,999.8845 FBT**.
Residual dust: **11,550,000 satoshis = 0.1155 FBT**.

### Interpretation B — Conventional absolute-height division

```text
subsidy(0) = 0
for height >= 1:
    era = height // 1,050,000
    subsidy(height) = INITIAL_SUBSIDY >> era
```

| Boundary | Height |
|---|---:|
| Genesis height | 0 |
| First eligible block | 1 |
| Last block of era 0 | 1,049,999 |
| First block of era 1 | 1,050,000 |
| Last block of era 1 | 2,099,999 |
| First block of era 2 | 2,100,000 |
| First block of era 33 | 34,650,000 |
| Final nonzero subsidy block | 35,699,999 (1 satoshi) |
| First zero-subsidy block | 35,700,000 |

Era 0 contains only 1,049,999 eligible blocks because height 1,050,000 is
already era 1. Actual issuance under Interpretation B:
**20,999,989,988,450,000 satoshis = 209,999,899.8845 FBT**.
Residual dust: **10,011,550,000 satoshis = 100.1155 FBT**.
Interpretation B issues exactly 10,000,000,000 satoshis (**100 FBT**) less than
Interpretation A.

### Recommendation

**RECOMMENDED: Interpretation A.** It is the only convention under which every
full era contains exactly the approved **1,050,000 eligible blocks**, and it
gives genesis its approved zero reward as a special case before era counting
starts. Interpretation B makes era 0 one block short and treats height
1,050,000 as the first halving despite that block being the 1,050,000th
eligible issuance block.

**Status: REQUIRES FURTHER OWNER APPROVAL.** Interpretation A is not settled
consensus until the owner explicitly confirms it. Phase D must not implement
either convention until this confirmation is recorded.

## 5. What Is Approved and What Is Not Approved

### APPROVED

- Schedule 1 halving schedule and all parameters in section 2.
- Zero genesis reward and zero premine.
- Integer-only subsidy with right shift and downward truncation.
- Residual rounding dust remains unissued.

### RECOMMENDED, NOT YET APPROVED

- Interpretation A height convention for era calculation.
- `MAX_MONEY = 210,000,000 * COIN = 21,000,000,000,000,000` satoshis.
- Implementing the schedule as a chain-parameterized `GetBlockSubsidy()`
  function that preserves upstream Bitcoin behavior for Bitcoin chain types.
- Keeping upstream coinbase validation rule
  `coinbase_out <= fees + GetBlockSubsidy(height)` unchanged.
- No cumulative-supply state argument (the subsidy schedule sum is below the
  cap).

### UNRESOLVED / REQUIRES FURTHER OWNER APPROVAL

- Confirmation of the height convention (section 4).
- Final `MAX_MONEY` value and the overflow audit actions in
  `PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md`.
- Whether schedule parameters are compile-time constants or
  `Consensus::Params` fields.
- All non-monetary Phase C decisions: ASERT parameters, genesis constants,
  network identity, chain layout, activation heights, seeds, and test-chain
  layout.

### NOT AUTHORIZED BY THIS APPROVAL

This approval does **not** authorize:

- Editing any file under `src/`.
- Editing any file under `test/`.
- Editing CMake or build configuration.
- Editing consensus implementation code.
- Changing chain parameters or network configuration.
- Changing genesis parameters or generating a final genesis block.
- Changing Bitcoin Core upstream behavior.
- Modifying existing upstream tests.
- Starting Phase D implementation.
- Installing dependencies.
- Committing, staging, pushing, rebasing, resetting, or deleting files.

The owner approval record is documentation only. All source-code directories
remain protected.

## 6. Required Next Approval Gates

1. **Gate 1 — Height convention:** owner confirms Interpretation A or selects
   Interpretation B (with its different issuance total and residual).
2. **Gate 2 — MAX_MONEY and audit acceptance:** owner approves
   `MAX_MONEY = 210,000,000 * COIN` and the required actions in the
   implementation audit.
3. **Gate 3 — Phase D implementation authorization:** owner approves the
   implementation specification and the exact scope of source changes,
   including parameterization that preserves Bitcoin chain behavior and
   existing upstream tests.
4. **Gate 4 — Other consensus decisions:** owner approves the still-open ASERT,
   genesis, network, chain layout, and activation decisions listed in
   `PHASE_C_CONSENSUS_SPECIFICATION.md`.
5. **Gate 5 — Test vector freeze:** owner approves the monetary test vectors
   and cross-implementation comparison procedure before consensus code uses
   them as fixed expectations.

No gate is bypassed by the Schedule 1 approval.

## 7. References

- `fairbit-docs/PHASE_C_MONETARY_POLICY_ANALYSIS.md` — analysis and simulation.
- `fairbit-docs/PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md` — code audit and risk
  register.
- `fairbit-docs/PHASE_C_CONSENSUS_SPECIFICATION.md` — master specification.
- `fairbit-docs/PHASE_C_TEST_STRATEGY.md` — test plan and vector strategy.
- `fairbit-docs/research/monetary_simulation.py` — simulation script.
- `fairbit-docs/research/monetary_verification.py` — independent verification
  script.
- `fairbit-docs/research/monetary_vectors.json` — machine-readable test vectors.
