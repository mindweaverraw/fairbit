# FAIRBIT — PHASE D.4C: FINAL MONETARY CONSENSUS CONVENTION REVIEW, MAX_MONEY ANALYSIS AND OWNER DECISION PREPARATION

Date: 2026-12-18
Mode: documentation, inspection, verification and decision preparation only.
Working directory: `/home/fairbitdev/projects/fairbit`

Status labels used in this report:

- **OWNER SELECTED — PRODUCTION SPECIFICATION**: selected by the owner as the intended production direction. Not implemented.
- **PENDING OWNER APPROVAL**: needs an explicit owner decision. A recommendation is not an approval.
- **INDEPENDENTLY VERIFIED**: calculated in this phase with integer-only arithmetic and assertions.
- **EXISTING IMPLEMENTATION**: code currently in the working tree. Its Fairbit values are provisional test-chain values unless stated otherwise.
- **NOT AUTHORIZED / NOT IMPLEMENTED**: no implementation permission and no production implementation exist.

## 1. Executive Summary

Phase D.4C completes the technical review needed to prepare two remaining monetary consensus decisions for explicit owner approval:

1. The production block-height subsidy convention: Interpretation A or Interpretation B.
2. The final production `MAX_MONEY` value and its consensus role.

Both owner decisions remain **PENDING OWNER APPROVAL**. This report does not approve either decision and does not authorize implementation.

Key findings:

- Phase D.4B records the owner's selection of Option A as the intended production monetary direction: 210,000,000 FBT maximum intended supply, 100 FBT initial subsidy, 1,050,000 eligible-block halving interval, 60-second target spacing, 8 decimal places, zero genesis subsidy and no premine.
- The Phase C approval record marks the height convention and final `MAX_MONEY` as **RECOMMENDED, NOT YET APPROVED**. Phase D.4B correctly left both open.
- Independent integer-only verification confirms Interpretation A: 34 nonzero eras, last nonzero block 35,700,000 with 1 satoshi, first zero-subsidy block 35,700,001, total scheduled issuance 20,999,999,988,450,000 satoshis (209,999,999.8845 FBT), unissued rounding remainder 11,550,000 satoshis (0.1155 FBT).
- Independent verification confirms Interpretation B: 34 nonzero eras, last nonzero block 35,699,999 with 1 satoshi, first zero-subsidy block 35,700,000, total scheduled issuance 20,999,989,988,450,000 satoshis (209,999,899.8845 FBT), unissued rounding remainder 10,011,550,000 satoshis (100.1155 FBT).
- Interpretation B issues exactly 100 FBT less than Interpretation A (10,000,000,000 satoshis). Both remain below the 210,000,000 FBT maximum.
- The current global Bitcoin-derived `MAX_MONEY` is 21,000,000 FBT equivalent (`21'000'000 * COIN` = 2,100,000,000,000,000 satoshis) in `src/consensus/amount.h`. The current provisional Fairbit chains use `nMaxMoney = 210'000'000 * COIN` = 21,000,000,000,000,000 satoshis in `src/kernel/chainparams.cpp`.
- Technical recommendation: Interpretation A for the height convention and `MAX_MONEY = 210,000,000 * COIN` = 21,000,000,000,000,000 satoshis. Both recommendations require owner approval.
- Existing source and tests still implement the provisional 500 FBT / 210,000-block / 600-second Fairbit test-chain schedule. They do not implement or verify the selected 100 FBT / 1,050,000-block / 60-second production schedule. Those files were not changed in this phase.
- The production monetary specification is **PARTIALLY DEFINED — FINAL CONVENTIONS PENDING**. Production implementation is **NOT AUTHORIZED** and **NOT IMPLEMENTED**.

## 2. Phase D.4C Scope and Authority

This phase is documentation, inspection, verification and decision preparation only.

In scope:

- Reconstruct the exact Phase C approval language and status.
- Define Interpretations A and B mathematically.
- Independently verify both schedules with integer arithmetic and two independent total-issuance methods.
- Compare the interpretations for genesis semantics, boundaries, issuance, mining, validation, maintainability and consensus compatibility.
- Inspect current `MAX_MONEY`, `MoneyRange`, monetary validation and cross-component dependencies.
- Search for hidden monetary assumptions.
- Recommend values and prepare a decision sheet and risk register.
- Describe future implementation prerequisites.

Out of scope:

- Production code, consensus code, tests, build files, chain parameters or historical report edits.
- Implementing Interpretation A or B.
- Changing `MAX_MONEY`, `MoneyRange`, subsidy logic or transaction validation.
- Selecting ASERT parameters, generating a production genesis block, defining production network identity or activation heights.
- Authorizing Phase D.4 implementation.
- Staging, committing, pushing, resetting, cleaning, stashing or switching branches.

The only file created by this phase is this report.

## 3. Repository Identity and Preservation Baseline

Identity checks were run before writing this report.

| Item | Verified value |
|---|---|
| Working directory (`pwd -P`) | `/home/fairbitdev/projects/fairbit` |
| Git repository root | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin remote | `https://github.com/mindweaverraw/fairbit.git` |
| Modified tracked files before this report | 82 |
| Untracked entries before this report | 58 |
| Staged files before this report | 0 |
| `git diff --stat` | 82 files changed, 678 insertions(+), 189 deletions(-) |
| `git diff --cached` | empty |
| `git diff --check` | exit 0 |
| Zero-byte root file `5` | present, size 0 bytes, mtime epoch 1797513982, untouched |
| D.4B report present | `fairbit-docs/PHASE_D4B_PRODUCTION_MONETARY_SPECIFICATION_OWNER_APPROVAL.md` |
| Existing build binaries | `build/bin/test_bitcoin`, `bitcoind`, `bitcoin-cli`, `bitcoin-tx`, `bitcoin-wallet` preserved; no build command run |

All identity values match the required values. No identity correction was attempted. The baseline status was saved outside the repository only for temporary comparison and was removed before completion.

## 4. Authoritative Source Documents

The following repository files were inspected directly. Earlier summaries were not used in place of the source text.

| Document | Inspected content used |
|---|---|
| `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md` | Complete approval record, Sections 1–7; approved parameters, height convention, `MAX_MONEY`, statuses and next gates |
| `fairbit-docs/PHASE_D4B_PRODUCTION_MONETARY_SPECIFICATION_OWNER_APPROVAL.md` | Complete D.4B report; owner selection, independent calculation, provisional/production distinction and open points |
| `fairbit-docs/PHASE_D2_IMPLEMENTATION_REPORT.md` | Provisional test-chain implementation, schedule, genesis and test scope |
| `fairbit-docs/PHASE_D2_MONETARY_VERIFICATION.md` | Provisional 500 FBT schedule formulas, boundaries, totals and limitations |
| `fairbit-docs/PHASE_D3_1_FINAL_CLOSURE_REPORT.md` | Historical verification results, monetary call-site audit, build/test results and limitations |
| `fairbit-docs/PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md` | Baseline preservation state, build artifacts and safeguards |
| `fairbit-docs/PHASE_D4_SCOPE_AND_IMPLEMENTATION_PLAN.md` | Roadmap review, missing official D.4 definition, conditional work packages and open questions |
| `fairbit-docs/PHASE_D4A_OWNER_DECISION_REGISTER.md` | Decisions D4-DEC-001 to D4-DEC-009, monetary conflict evidence and required owner approvals |
| `fairbit-docs/PHASE_C_MONETARY_POLICY_ANALYSIS.md` | Schedule 1 formulas, tables, height-convention ambiguity and totals |
| `fairbit-docs/PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md` | Read-only audit and `MAX_MONEY` risk notes |

Relevant code inspected directly:

- `src/consensus/amount.h`
- `src/consensus/monetary.h`
- `src/consensus/params.h`
- `src/consensus/tx_check.cpp`
- `src/consensus/tx_verify.cpp`
- `src/primitives/transaction.cpp`
- `src/validation.cpp`
- `src/kernel/chainparams.cpp`
- `src/util/chaintype.h`
- `src/node/miner.cpp`, `src/node/mempool_args.cpp`, `src/node/mining_args.cpp`, `src/node/psbt.cpp`
- `src/rpc/util.cpp`, `src/rpc/blockchain.cpp`, `src/rpc/rawtransaction.cpp`, `src/rpc/rawtransaction_util.cpp`
- `src/util/moneystr.cpp`, `src/util/moneystr.h`, `src/common/types.h`
- `src/script/sign.cpp`, `src/script/sign.h`
- `src/wallet/wallet.cpp`, `src/wallet/receive.cpp`
- `src/net_processing.cpp`, `src/bitcoin-tx.cpp`
- `src/ipc/capnp/mining.capnp`, `src/ipc/test/ipc_tests.cpp`
- `src/test/monetary_tests.cpp`, `src/test/fairbit_tests.cpp`, `src/test/validation_tests.cpp`, `src/test/transaction_tests.cpp`, `src/test/feerounder_tests.cpp`, `src/test/util/cluster_linearize.h`
- `test/functional/feature_fairbit_regtest.py`, `test/functional/feature_fairbit_testnet.py`, `test/functional/test_framework/messages.py`, `test/functional/test_framework/compressor.py`

Limitations disclosed:

- This phase did not re-run builds or tests. Historical D.2/D.3.1 results were read as records, not re-verified in this phase.
- GUI is configured off (`BUILD_GUI=OFF`) and was not compiled or tested.
- IPC is configured off (`ENABLE_IPC=OFF`) and `capnp` was not installed. IPC source and schema were inspected as text only.
- Fuzz is configured off (`BUILD_FUZZ_BINARY=OFF`). Fuzz sources were inspected by search only.
- The five auxiliary CTest entries recorded in D.3.1 remain unverified in this documentation-only phase.
- No production `ChainType::FAIRBIT`, production genesis block, production network identity, activation schedule or ASERT implementation exists in the inspected repository.

## 5. Phase C Approval Language and Status Reconstruction

The Phase C approval source is `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`, dated 2026-12-16. Section 1 states that the owner approved "Schedule 1 — Halving-based issuance" and that "The approval covers exactly the parameters and rules listed in section 2. It does not approve any other monetary rule, any source-code change, any genesis constant, or the start of Phase D."

### 5.1 Evidence table

| Decision item | Exact Phase C position (short quote and location) | Approval status | D.4B treatment | D.4C finding |
|---|---|---|---|---|
| Initial subsidy | "Initial block subsidy | 100 FBT"; "100 * COIN = 10,000,000,000 satoshis" (Section 2) | OWNER APPROVED | Recorded in Option A production direction | Confirmed as selected production direction; existing code still uses 500 FBT |
| Maximum intended supply | "Theoretical maximum supply | 210,000,000 FBT"; `MAX_SUPPLY = 210,000,000 * COIN = 21,000,000,000,000,000` (Section 2) | OWNER APPROVED | Recorded in Option A production direction | Confirmed as intended supply ceiling; distinct from actual issuance and from unapproved final `MAX_MONEY` constant |
| Halving interval | "Halving interval | 1,050,000 eligible blocks" (Section 2) | OWNER APPROVED | Recorded in Option A production direction | Confirmed; height mapping for this interval is still pending |
| Target block spacing | "Target block interval | 60 seconds" (Section 2) | OWNER APPROVED | Recorded in Option A production direction | Selected production direction; requires independent spacing/difficulty review and ASERT decisions; existing test chains use 600 s |
| Decimal precision | "COIN = 100,000,000 satoshis per FBT" (Section 2); rounding to whole satoshis | OWNER APPROVED representation | D.4B records 8 decimal places | Confirmed: 8 decimal places via `COIN = 100,000,000`; no finer consensus precision |
| Genesis subsidy | "Genesis reward | 0 FBT" (Section 2) | OWNER APPROVED | Recorded in Option A production direction | Confirmed; both interpretations need height 0 / non-positive guard |
| Premine | "Premine | None" (Section 2) | OWNER APPROVED | Recorded in Option A production direction | Confirmed; no premine allocation |
| Height convention | Section 4: "The owner did not separately approve how the block height maps to an era." | PENDING / "REQUIRES FURTHER OWNER APPROVAL" | Explicitly recorded as open | Still pending owner approval; recommendation is Interpretation A only |
| Interpretation A | Section 4: `subsidy(0) = 0`; for height >= 1: `era = (height - 1) // 1,050,000`; `subsidy(height) = INITIAL_SUBSIDY >> era` | RECOMMENDED, not approved | Calculated and described as documented convention | Independently verified; recommended; still pending owner approval |
| Interpretation B | Section 4: `subsidy(0) = 0`; for height >= 1: `era = height // 1,050,000`; `subsidy(height) = INITIAL_SUBSIDY >> era` | Alternative, not approved | Calculated as comparison | Independently verified; not recommended; still pending owner approval |
| `MAX_MONEY` | Section 5 under "RECOMMENDED, NOT YET APPROVED": "`MAX_MONEY = 210,000,000 * COIN = 21,000,000,000,000,000` satoshis." | RECOMMENDED, not approved | Explicitly recorded as open | Recommended candidate exact 210,000,000 FBT; still pending owner approval |
| Integer-satoshi rounding | "Right shift"; "Rounding | Downward to whole satoshis"; "Residual rounding dust | Remains unissued" (Section 2) | OWNER APPROVED | Recorded in Option A production direction | Confirmed; all verification uses integer shifts and integer division only |
| Approval boundary | Section 4: "Phase D must not implement either convention until this confirmation is recorded." Section 1: approval "does not approve ... any source-code change" | Explicit restriction | Preserved | D.4C preserves restriction; no implementation authorized |
| Explanatory note | Section 4: Interpretation B "issues exactly 10,000,000,000 satoshis (100 FBT) less than Interpretation A" | Explanatory, not a decision | Reflected in comparison | Independently confirmed exactly |

### 5.2 Ambiguities and conflicts identified without inventing intent

1. **Approved interval versus unapproved height mapping.** Section 2 approves "1,050,000 eligible blocks" per halving interval, while Section 4 says the owner did not separately approve how height maps to an era. These are not contradictory if the interval is an approved parameter and the era-index convention is treated as a separate implementation rule. They do leave an unresolved convention: Interpretation B makes era 0 contain only 1,049,999 eligible blocks, while Interpretation A makes every full era contain 1,050,000 eligible blocks.
2. **Approved theoretical maximum supply versus unapproved final `MAX_MONEY`.** Section 2 approves a theoretical maximum supply of 210,000,000 FBT. Section 5 nevertheless lists final `MAX_MONEY = 210,000,000 * COIN` under "RECOMMENDED, NOT YET APPROVED." The report treats "intended maximum supply" as an approved policy ceiling and "final consensus `MAX_MONEY` constant/parameter" as still pending owner approval.
3. **Recommendation versus approval.** Section 4 recommends Interpretation A but explicitly says it is not settled consensus until the owner confirms it. D.4B did not convert that recommendation into approval. D.4C does not do so either.
4. **Genesis zero-reward rule versus era formulas.** Both formulas define a positive subsidy for era 0 and require a separate rule for height 0. The approved "Genesis reward | 0 FBT" therefore depends on a height-zero special case in both interpretations; neither formula is safe without the non-positive-height guard.

## 6. Established Production Monetary Direction

The following direction is **OWNER SELECTED — PRODUCTION SPECIFICATION**, based on the D.4B owner decision and Phase C approval record. It is **NOT IMPLEMENTED — IMPLEMENTATION NOT AUTHORIZED**.

| Property | Owner-selected production direction | Current repository implementation | Status distinction |
|---|---:|---|---|
| Maximum intended supply | 210,000,000 FBT = 21,000,000,000,000,000 satoshis | Fairbit test chains set `nMaxMoney = 210'000'000 * COIN` | Supply direction selected; final `MAX_MONEY` still pending approval |
| Initial block subsidy | 100 FBT = 10,000,000,000 satoshis | Fairbit test chains use `500 * COIN` = 50,000,000,000 satoshis | Production direction differs from provisional implementation |
| Halving interval | 1,050,000 eligible blocks | Fairbit test chains use `210'000` eligible blocks | Production direction differs from provisional implementation |
| Target block spacing | 60 seconds | Fairbit test chains set `nPowTargetSpacing = 10 * 60` = 600 seconds | Production direction differs from provisional implementation |
| Decimal precision | 8 decimal places; `COIN = 100,000,000` satoshis per FBT | Same `COIN` constant | Shared representation |
| Genesis subsidy | 0 FBT | Fairbit test genesis coinbase output is 0 | Shared rule in provisional test chains |
| Premine | None | No premine in provisional test chains | Shared rule |
| Subsidy schedule | Integer-satoshi right shift, downward truncation, residual unissued | `MonetaryRules::GetSubsidy()` uses integer right shift; provisional interval/subsidy | Arithmetic mechanism exists; production values not implemented |
| Height convention | Pending owner decision; Phase C documented and recommended A | `FAIRBIT_ELIGIBLE_BLOCKS` currently implements A-style `(height - 1) / interval` for test chains | Code is evidence of an implementation choice, not owner approval |
| Final `MAX_MONEY` | Pending owner decision; Phase C recommended exact 210M FBT | Per-chain Fairbit test-chain `nMaxMoney` is 210M FBT; global `MAX_MONEY` remains Bitcoin 21M FBT | Recommendation is not approval; production implementation absent |

The existing Fairbit test-chain implementation (500 FBT, 210,000 blocks, 600 seconds) remains historical provisional test-network implementation. Its earlier test results do not verify the selected 100 FBT schedule. This report preserves that distinction.

## 7. Interpretation A — Exact Definition

**Interpretation A: Post-genesis eligible-block counting.**

Let:

```text
COIN             = 100,000,000 satoshis per FBT
INITIAL_SUBSIDY  = 100 * COIN = 10,000,000,000 satoshis
HALVING_INTERVAL = 1,050,000 eligible blocks
```

For integer block height `h`:

```text
subsidy_A(h) = 0                                      if h <= 0
era_A(h)     = (h - 1) / 1,050,000                   if h >= 1  (integer division)
subsidy_A(h) = 0                                      if era_A(h) >= 64
subsidy_A(h) = 10,000,000,000 >> era_A(h)            otherwise
```

Because `h >= 1` in the era branch, `(h - 1)` is non-negative and C++ truncation toward zero equals floor division. The `era >= 64` guard is defensive because the subsidy already becomes zero at era 34.

| Property | Interpretation A value |
|---|---|
| Height 0 | 0 satoshis |
| Negative heights | 0 satoshis |
| First eligible subsidy height | 1 |
| First eligible subsidy | 10,000,000,000 satoshis = 100 FBT |
| Height 2 | 10,000,000,000 satoshis |
| Era 0 | heights 1 through 1,050,000, inclusive; exactly 1,050,000 blocks |
| First halving height | 1,050,001 (era 1 begins) |
| Era 1 | heights 1,050,001 through 2,100,000 |
| First halving block subsidy | 5,000,000,000 satoshis = 50 FBT |
| Second halving height | 2,100,001 (era 2 begins) |
| Second halving block subsidy | 2,500,000,000 satoshis = 25 FBT |
| General halving boundary | era `n` begins at height `n * 1,050,000 + 1`, for `n >= 1` |
| Era 33 (last nonzero era) | heights 34,650,001 through 35,700,000 |
| Last nonzero subsidy height | 35,700,000 |
| Last nonzero subsidy amount | 1 satoshi |
| First zero-subsidy height | 35,700,001 (era 34) |

Genesis consistency: `subsidy_A(0) = 0` is an explicit special case. The approved zero genesis subsidy is respected. The first production block, height 1, receives 100 FBT. Without the `h <= 0` guard, a C++ expression `(0 - 1) / interval` would truncate toward zero and could incorrectly produce era 0 and pay 100 FBT at height 0. The guard is therefore essential.

Possible off-by-one errors:

- Using `era = h / 1,050,000` instead of `(h - 1) / 1,050,000` changes the convention to Interpretation B.
- Starting era 0 at height 0 without a guard could pay genesis.
- Making the first halving at 1,050,000 instead of 1,050,001 reduces era 0 by one block and changes the total by 100 FBT.
- Forgetting the terminal zero rule or `era >= 64` guard risks invalid shifts or undefined behavior at extreme heights.

## 8. Interpretation B — Exact Definition

**Interpretation B: Conventional absolute-height division.**

With the same constants:

```text
subsidy_B(h) = 0                                      if h <= 0
era_B(h)     = h / 1,050,000                         if h >= 1  (integer division)
subsidy_B(h) = 0                                      if era_B(h) >= 64
subsidy_B(h) = 10,000,000,000 >> era_B(h)            otherwise
```

| Property | Interpretation B value |
|---|---|
| Height 0 | 0 satoshis |
| Negative heights | 0 satoshis |
| First eligible subsidy height | 1 |
| First eligible subsidy | 10,000,000,000 satoshis = 100 FBT |
| Height 2 | 10,000,000,000 satoshis |
| Era 0 | heights 1 through 1,049,999, inclusive; only 1,049,999 blocks |
| First halving height | 1,050,000 (era 1 begins) |
| Era 1 | heights 1,050,000 through 2,099,999 |
| First halving block subsidy | 5,000,000,000 satoshis = 50 FBT |
| Second halving height | 2,100,000 (era 2 begins) |
| Second halving block subsidy | 2,500,000,000 satoshis = 25 FBT |
| General halving boundary | era `n` begins at height `n * 1,050,000`, for `n >= 1` |
| Era 33 (last nonzero era) | heights 34,650,000 through 35,699,999 |
| Last nonzero subsidy height | 35,699,999 |
| Last nonzero subsidy amount | 1 satoshi |
| First zero-subsidy height | 35,700,000 (era 34) |

Genesis consistency: `subsidy_B(0) = 0` is also an explicit special case. Without it, `0 / 1,050,000 = 0` would assign era 0 and pay 100 FBT at genesis, violating the approved zero genesis subsidy. The first production block, height 1, receives 100 FBT.

Possible off-by-one errors:

- Because height 1,050,000 is already in era 1, the first halving occurs at the 1,050,000th absolute block height. Era 0 has only 1,049,999 eligible blocks because height 0 is genesis with zero subsidy.
- Using `(h - 1) / interval` changes the convention to Interpretation A.
- Treating height 0 as ordinary era 0 could pay genesis; explicit `h <= 0` handling is essential.
- The last nonzero block and first zero block occur one block earlier than in Interpretation A.

## 9. Independent Mathematical Verification

### 9.1 Method

A temporary Python 3 script used only Python arbitrary-precision integers. It used no floating-point values and no decimal intermediate arithmetic. The script was written outside the repository, run in WSL, and removed after execution. No permanent calculation script was added to the repository.

For each interpretation the script:

- Defined the height domain explicitly, including height 0, negative heights, `INT_MIN`, and `INT_MAX`.
- Implemented integer division and integer right shift directly.
- Asserted critical boundary values.
- Summed every nonzero era independently.
- Used two separate total-issuance methods and required exact equality.

Method 1 (per-era sum):

```text
total = sum over all nonzero eras e of (era_subsidy[e] * era_block_count[e])
```

For Interpretation A every nonzero era has 1,050,000 blocks. For Interpretation B era 0 has 1,049,999 blocks and every later nonzero era has 1,050,000 blocks.

Method 2 (closed-form identity):

```text
sum_{e >= 0} (INITIAL_SUBSIDY >> e)
    = 2 * INITIAL_SUBSIDY - popcount(INITIAL_SUBSIDY)
    = 2 * 10,000,000,000 - 11
    = 19,999,999,989 satoshis per full era group

Interpretation A: 19,999,999,989 * 1,050,000
                = 20,999,999,988,450,000 satoshis

Interpretation B: 19,999,999,989 * 1,050,000 - 10,000,000,000
                = 20,999,989,988,450,000 satoshis
```

### 9.2 Verified results for both interpretations

| # | Required metric | Interpretation A | Interpretation B |
|---:|---|---:|---:|
| 1 | Subsidy at height 0 | 0 sat | 0 sat |
| 2 | Subsidy at height 1 | 10,000,000,000 sat = 100 FBT | 10,000,000,000 sat = 100 FBT |
| 3 | Subsidy immediately before first halving | height 1,050,000: 10,000,000,000 sat | height 1,049,999: 10,000,000,000 sat |
| 4 | Subsidy at first halving | height 1,050,001: 5,000,000,000 sat | height 1,050,000: 5,000,000,000 sat |
| 5 | Subsidy immediately after first halving | height 1,050,002: 5,000,000,000 sat | height 1,050,001: 5,000,000,000 sat |
| 6 | Subsidy at second halving | height 2,100,001: 2,500,000,000 sat | height 2,100,000: 2,500,000,000 sat |
| 7 | Number of nonzero eras | 34 (eras 0–33) | 34 (eras 0–33) |
| 8 | Last nonzero subsidy height | 35,700,000 | 35,699,999 |
| 9 | Last nonzero subsidy amount | 1 satoshi | 1 satoshi |
| 10 | First zero-subsidy height | 35,700,001 | 35,700,000 |
| 11 | Total scheduled issuance in satoshis | 20,999,999,988,450,000 | 20,999,989,988,450,000 |
| 12 | Total scheduled issuance in FBT | 209,999,999.88450000 FBT | 209,999,899.88450000 FBT |
| 13 | Difference from 210,000,000 FBT | 11,550,000 sat = 0.11550000 FBT unissued | 10,011,550,000 sat = 100.11550000 FBT unissued |
| 14 | Halvings producing a nonzero subsidy | 33 nonzero-to-nonzero halvings; 34 nonzero eras total | 33 nonzero-to-nonzero halvings; 34 nonzero eras total |
| 15 | Halvings after which subsidy becomes zero | 1 (transition to era 34) | 1 (transition to era 34) |

Note on row 14: The script counted 34 nonzero eras and 33 halving transitions from one nonzero era to another, followed by 1 transition to zero at era 34. This removes ambiguity in the phrase "halvings that produce a nonzero subsidy."

### 9.3 Assertions and cross-check

The script asserted all of the following and passed:

- Height 0, height -1, `INT_MIN`, and `INT_MAX` return 0 in both interpretations.
- Height 1 and height 2 return 100 FBT in both interpretations.
- First-halving boundaries match the tables in Sections 7 and 8.
- Second-halving boundaries match the tables in Sections 7 and 8.
- Every era first block and last block returns the expected era subsidy.
- Last nonzero height returns exactly 1 satoshi and the next height returns 0.
- Method 1 equals Method 2 exactly for both interpretations.
- Interpretation A minus Interpretation B equals 10,000,000,000 satoshis (100 FBT).
- Both totals are strictly below `21,000,000,000,000,000` satoshis.

Verified output values:

```text
Interpretation A: method1 = method2 = 20,999,999,988,450,000 sat
Interpretation B: method1 = method2 = 20,999,989,988,450,000 sat
A - B = 10,000,000,000 sat = 100.00000000 FBT
ALL ASSERTIONS PASSED
```

## 10. Side-by-Side Subsidy Schedule Comparison

| Height | Interpretation A era | A subsidy (sat) | Interpretation B era | B subsidy (sat) |
|---:|---:|---:|---:|---:|
| 0 | n/a (guard) | 0 | n/a (guard) | 0 |
| -1 | n/a (guard) | 0 | n/a (guard) | 0 |
| 1 | 0 | 10,000,000,000 | 0 | 10,000,000,000 |
| 2 | 0 | 10,000,000,000 | 0 | 10,000,000,000 |
| 1,049,999 | 0 | 10,000,000,000 | 0 | 10,000,000,000 |
| 1,050,000 | 0 | 10,000,000,000 | 1 | 5,000,000,000 |
| 1,050,001 | 1 | 5,000,000,000 | 1 | 5,000,000,000 |
| 1,050,002 | 1 | 5,000,000,000 | 1 | 5,000,000,000 |
| 2,099,999 | 1 | 5,000,000,000 | 1 | 5,000,000,000 |
| 2,100,000 | 1 | 5,000,000,000 | 2 | 2,500,000,000 |
| 2,100,001 | 2 | 2,500,000,000 | 2 | 2,500,000,000 |
| 34,650,000 | 32 | 2 | 33 | 1 |
| 34,650,001 | 33 | 1 | 33 | 1 |
| 35,699,999 | 33 | 1 | 33 | 1 |
| 35,700,000 | 33 | 1 | 34 | 0 |
| 35,700,001 | 34 | 0 | 34 | 0 |

Summary comparison:

| Property | Interpretation A | Interpretation B | Difference |
|---|---:|---:|---:|
| Era 0 eligible blocks | 1,050,000 (heights 1–1,050,000) | 1,049,999 (heights 1–1,049,999) | A has 1 more block in era 0 |
| First halving height | 1,050,001 | 1,050,000 | B is 1 block earlier |
| Second halving height | 2,100,001 | 2,100,000 | B is 1 block earlier |
| Last nonzero height | 35,700,000 | 35,699,999 | B is 1 block earlier |
| First zero height | 35,700,001 | 35,700,000 | B is 1 block earlier |
| Nonzero eras | 34 | 34 | None |
| Total issuance (sat) | 20,999,999,988,450,000 | 20,999,989,988,450,000 | A has 10,000,000,000 more |
| Total issuance (FBT) | 209,999,999.88450000 | 209,999,899.88450000 | A has 100.00000000 more |
| Unissued remainder (sat) | 11,550,000 | 10,011,550,000 | B has 10,000,000,000 more unissued |
| Unissued remainder (FBT) | 0.11550000 | 100.11550000 | B has 100.00000000 more unissued |
| Exceeds 210,000,000 FBT? | No | No | Neither exceeds |

## 11. Genesis and Height Convention Analysis

### 11.1 Genesis and first-block semantics

- The chain model treats genesis as block height 0. This matches the existing chain-height model and Bitcoin's genesis conventions.
- The selected production direction requires a zero genesis subsidy and no premine. Existing Fairbit test-chain genesis blocks in `src/kernel/chainparams.cpp` are created with reward `0` and unspendable `OP_RETURN` outputs; this proves the existing construction pattern can enforce zero genesis reward, but it is not a production genesis specification.
- Under both interpretations, `GetSubsidy(0)` returns 0 and the first issuance block is height 1 with 100 FBT. Therefore both interpretations are compatible with the approved zero genesis reward and first production block reward, provided the implementation includes the non-positive-height guard.
- A developer could accidentally pay the first subsidy at genesis if they implement `era = height / interval` without `height <= 0` handling (B), or `era = (height - 1) / interval` using C++ truncation without `height <= 0` handling (A). In C++, `-1 / positive_interval` truncates toward zero and can evaluate to 0, not -1. The existing `MonetaryRules::GetSubsidy()` has an explicit `if (height <= 0) return 0;` guard for the Fairbit branch and must keep an equivalent guard in production.
- A developer could accidentally delay the first subsidy to height 2 or more by adding an extra offset or starting eras at an off-by-one height. Tests must check heights 0, 1, 2 and every first halving boundary directly.
- The two interpretations do not disagree about height 0 or height 1; they disagree about whether the first height boundary is 1,050,000 (B) or 1,050,001 (A).

### 11.2 Comparison of convention clarity

Interpretation A treats height 0 as a separate zero-subsidy genesis and counts eligible issuance blocks starting at height 1. Era 0 contains exactly 1,050,000 eligible blocks, and each full nonzero era contains exactly 1,050,000 blocks. Its formula has a clear `height - 1` offset that directly expresses "post-genesis eligible-block counting."

Interpretation B uses the conventional absolute-height division `height / 1,050,000`, which is simple in isolation. However, because height 0 is special-cased to zero subsidy, era 0 contains only 1,049,999 eligible blocks. Height 1,050,000 is already in era 1 even though it is the 1,050,000th eligible issuance block. This creates an apparent mismatch with the approved phrase "1,050,000 eligible blocks" per halving era.

## 12. Halving Boundary Analysis

| Boundary question | Interpretation A | Interpretation B |
|---|---|---|
| Are boundaries easy to calculate? | Yes: era `n` starts at `n * 1,050,000 + 1` | Yes: era `n` starts at `n * 1,050,000` |
| First halving location | Height 1,050,001 | Height 1,050,000 |
| Does first halving match a natural "1,050,000 eligible blocks" reading? | Yes: heights 1 through 1,050,000 are era 0 | No: era 0 has only 1,049,999 blocks because height 1,050,000 is already era 1 |
| Later boundaries | Era `n` starts at `n * 1,050,000 + 1`; each full era has 1,050,000 blocks | Era `n` starts at `n * 1,050,000`; each full later era has 1,050,000 blocks |
| Off-by-one discrepancy? | Potential if `height - 1` or the guard is omitted | Present relative to "eligible blocks": era 0 is one block short by construction |
| Developer implementation clarity | Clear if the genesis special case and `(height - 1)` offset are documented and tested | Clear formula, but requires explaining why era 0 has 1,049,999 eligible blocks and why the first halving is at height 1,050,000 |
| Number of nonzero eras | 34 | 34 |
| Last nonzero block | 35,700,000 | 35,699,999 |
| First zero block | 35,700,001 | 35,700,000 |

Interpretation A gives a single consistent rule for every full nonzero era: 1,050,000 eligible blocks at a fixed subsidy. Interpretation B creates a one-block-short first era even though the owner approved a 1,050,000-eligible-block halving interval. Both are implementable without guesswork once the convention is fixed, but B needs an extra explanation for its first era and shifts all halving boundaries one block earlier than A.

## 13. Total Scheduled Issuance Analysis

| Metric | Interpretation A | Interpretation B |
|---|---:|---:|
| Initial subsidy | 10,000,000,000 sat = 100 FBT | 10,000,000,000 sat = 100 FBT |
| Nonzero eras | 34 | 34 |
| Total scheduled issuance | 20,999,999,988,450,000 sat | 20,999,989,988,450,000 sat |
| Total scheduled issuance in FBT | 209,999,999.88450000 FBT | 209,999,899.88450000 FBT |
| Maximum intended supply | 21,000,000,000,000,000 sat = 210,000,000 FBT | 21,000,000,000,000,000 sat = 210,000,000 FBT |
| Exceeds maximum intended supply? | No | No |
| Unissued rounding remainder to cap | 11,550,000 sat = 0.11550000 FBT | 10,011,550,000 sat = 100.11550000 FBT |
| Difference between A and B | — | A is 100.00000000 FBT higher |

The difference between the two interpretations is exactly one era-0 block at 100 FBT. Under A, all 34 eras have full era length 1,050,000. Under B, era 0 has 1,049,999 blocks and all later nonzero eras have 1,050,000 blocks.

Neither interpretation reaches the intended cap. Under A, the cap is 0.1155 FBT above scheduled integer-rounded issuance. Under B, the cap is 100.1155 FBT above scheduled issuance. The unissued remainder is not a premine, is not assigned to any address, and remains permanently unissued unless a future rule changed the schedule (which would be a separate consensus change). Actual circulating supply can be below scheduled issuance if miners claim less than the permitted coinbase reward; block validation only enforces an upper bound.

Under Interpretation A, the final nonzero subsidy block is height 35,700,000 and the first zero-subsidy block is height 35,700,001. Under Interpretation B, the final nonzero block is 35,699,999 and the first zero block is 35,700,000. Neither interpretation creates an extra nonzero subsidy after height 35,700,001 or after 35,700,000 respectively.

## 14. `MAX_MONEY` Current-State Inspection

### 14.1 Global Bitcoin-derived constant

`src/consensus/amount.h` defines:

- `typedef int64_t CAmount;` at line 12.
- `inline constexpr CAmount COIN{100'000'000};` at line 15.
- `inline constexpr CAmount MAX_MONEY{21'000'000 * COIN};` at line 26.
- `inline bool MoneyRange(const CAmount& nValue) { return (nValue >= 0 && nValue <= MAX_MONEY); }` at line 27.

Therefore the current global `MAX_MONEY` is:

```text
21,000,000 * 100,000,000 = 2,100,000,000,000,000 satoshis
```

This is the Bitcoin-derived default. It is not the Fairbit production candidate of 210,000,000 FBT. It remains unchanged and is subject to Bitcoin behavior preservation rules.

### 14.2 Chain-aware Fairbit monetary structure

- `src/consensus/monetary.h` defines `MonetaryRules` with defaults `max_money{21'000'000 * COIN}` at line 31, `initial_subsidy{50 * COIN}` at line 32, `halving_interval{210'000}` at line 33, and `schedule{BITCOIN_HALVING}` at line 34.
- `MonetaryRules::MoneyRange(CAmount)` is a chain-scoped range check using `value >= 0 && value <= max_money`.
- `MonetaryRules::IsValid()` requires `max_money > 0`, `max_money <= std::numeric_limits<CAmount>::max() / 2`, `initial_subsidy > 0`, `initial_subsidy <= max_money`, `halving_interval > 0`, and a supported `SubsidySchedule`.
- `src/consensus/params.h` has `nMaxMoney{MAX_MONEY}` at line 93, `nInitialSubsidy{50 * COIN}` at line 95, `subsidy_schedule{BITCOIN_HALVING}` at line 97, and `GetMonetaryRules()` at lines 133–135 returning `MonetaryRules{nMaxMoney, nInitialSubsidy, nSubsidyHalvingInterval, subsidy_schedule}`.
- `src/kernel/chainparams.cpp` sets Fairbit test-chain values at lines 698–701 (`FairbitTestNetParams`) and lines 791–794 (`FairbitRegTestParams`):
  - `nSubsidyHalvingInterval = 210'000`
  - `nMaxMoney = 210'000'000 * COIN`
  - `nInitialSubsidy = 500 * COIN`
  - `subsidy_schedule = FAIRBIT_ELIGIBLE_BLOCKS`
- Both constructors call `assert(consensus.GetMonetaryRules().IsValid());`.
- `static_assert(MonetaryRules{}.IsValid());` and `static_assert(BitcoinMonetaryRules().max_money == MAX_MONEY);` are in `src/consensus/monetary.h`.
- `src/consensus/monetary.h` lines 78–89 currently implement Interpretation A-style era calculation (`era = (int64_t(height) - 1) / halving_interval`) for `FAIRBIT_ELIGIBLE_BLOCKS`, with `height <= 0` returning 0. This is existing provisional code, not a new owner approval of Interpretation A.

### 14.3 Current global `MAX_MONEY` and Fairbit per-chain `nMaxMoney` are different

| Scope | Current value | Source | Status |
|---|---:|---|---|
| Global Bitcoin-derived `MAX_MONEY` | 2,100,000,000,000,000 sat = 21,000,000 FBT-equivalent | `src/consensus/amount.h:26` | Unchanged Bitcoin default; not Fairbit production limit |
| Global Bitcoin `MoneyRange()` | 0 to `MAX_MONEY` | `src/consensus/amount.h:27` | Unchanged Bitcoin helper |
| Fairbit provisional test-chain `nMaxMoney` | 21,000,000,000,000,000 sat = 210,000,000 FBT | `src/kernel/chainparams.cpp:699`, `:792` | Existing provisional implementation; final approval still pending |
| Bitcoin mainnet/testnet/regtest `nMaxMoney` | Inherits `MAX_MONEY` default | `src/consensus/params.h:93` | Preserved Bitcoin behavior |
| IPC schema `maxMoney` | 2,100,000,000,000,000 sat = Bitcoin default | `src/ipc/capnp/mining.capnp:15` | IPC disabled, uncompiled; tied by static assertion line 29 to global `MAX_MONEY` |

### 14.4 Existing validation paths using chain monetary rules

| File and location | Current behavior |
|---|---|
| `src/consensus/tx_check.cpp:37` | Rejects `txout.nValue > money.max_money` with `bad-txns-vout-toolarge` |
| `src/consensus/tx_check.cpp:39` | Rejects accumulated output sum `nValueOut > money.max_money - txout.nValue` before addition with `bad-txns-txouttotal-toolarge` |
| `src/consensus/tx_verify.cpp:191` | Checks each input with `money.MoneyRange(coin.out.nValue)` and pre-addition accumulation bound with `nValueIn > money.max_money - coin.out.nValue`; rejects `bad-txns-inputvalues-outofrange` |
| `src/consensus/tx_verify.cpp:201` | Uses `tx.GetValueOut(money.max_money)` |
| `src/consensus/tx_verify.cpp:209` | Checks fee with `money.MoneyRange(txfee_aux)` |
| `src/primitives/transaction.cpp:98–108` | `GetValueOut(CAmount max_money)` checks each output and running sum before addition; throws on out-of-range |
| `src/validation.cpp:1834–1837` | `GetBlockSubsidy()` delegates to `consensusParams.GetMonetaryRules().GetSubsidy(nHeight)` |
| `src/validation.cpp:2534` | Rejects accumulated fees with `!money.MoneyRange(txfee) || txfee > money.max_money - nFees` |
| `src/validation.cpp:2602–2606` | Computes `blockReward = nFees + GetBlockSubsidy(pindex->nHeight, params.GetConsensus())`; checks `coinbase_value_out > blockReward` and rejects `bad-cb-amount`; obtains coinbase value via `GetValueOut(money.max_money)` |
| `src/validation.cpp:5835` | UTXO snapshot deserialization checks `money.MoneyRange(coin.out.nValue)` |
| `src/node/miner.cpp:190` | Constructs coinbase reward with `nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())` |
| `src/node/miner.cpp:455` | Validates wait-for-fee threshold against `GetConsensus().GetMonetaryRules().max_money`, with `INT64_MAX` as a separate disabled sentinel |
| `src/node/mempool_args.cpp:47` | Passes chain `max_money` to `ParseMoney` for fee arguments |
| `src/node/mining_args.cpp:67` | Passes chain `max_money` to `ParseMoney` for `-blockmintxfee` |
| `src/rpc/blockchain.cpp:2179`, `:2223` | Uses chain `money.MoneyRange(txfee)` and chain-aware `GetBlockSubsidy()` for stats/subsidy reporting |
| `src/net_processing.cpp:5319` | Uses chain `MoneyRange(newFeeFilter)` for fee-filter protocol check |
| `src/index/coinstatsindex.cpp:110` | Uses chain-aware `GetBlockSubsidy()` for block subsidy accounting |
| `src/wallet/receive.cpp:34,47,83,96,154` | Uses chain `MoneyRange` and chain `max_money` for credits, change and output values |
| `src/wallet/wallet.cpp:1741,2220,2264,3016,3037,3053,3066,3081,3093,3111` | Uses chain monetary rules for debits, signing, fee arguments and fallback; line 3016 falls back to global `MAX_MONEY` only when no chain context exists |

The inspected consensus path uses `Consensus::MonetaryRules` from the active chain parameters, not global `MAX_MONEY`. Bitcoin chain parameters inherit the Bitcoin defaults. The global `MAX_MONEY` and global `MoneyRange()` remain unchanged.

## 15. `MAX_MONEY` Candidate Evaluation

### 15.1 Candidate value

The candidate is:

```text
210,000,000 FBT * 100,000,000 satoshis per FBT
= 21,000,000,000,000,000 satoshis
```

This is an exact integer and fits both `CAmount` (`int64_t`) and `MonetaryRules::IsValid()`'s limit:

```text
INT64_MAX                        = 9,223,372,036,854,775,807
INT64_MAX / 2 (integer division) = 4,611,686,018,427,387,903
candidate                        = 21,000,000,000,000,000
remaining below INT64_MAX / 2    = 4,590,686,018,427,387,903
```

The candidate is well below `INT64_MAX / 2`, so single-step addition/subtraction checks in the existing validation code retain a large safety margin. The candidate is also safe for `uint64_t` compression and serialization because transaction output compression accepts non-negative `CAmount` values and the candidate is far below `UINT64_MAX`.

### 15.2 Distinct monetary quantities

| Quantity | Interpretation A / value | Interpretation B / value | Meaning |
|---|---:|---:|---|
| Maximum intended supply | 21,000,000,000,000,000 sat = 210,000,000 FBT | Same | Policy cap selected by owner; upper bound on issuance |
| Total scheduled subsidy issuance | 20,999,999,988,450,000 sat = 209,999,999.88450000 FBT | 20,999,989,988,450,000 sat = 209,999,899.88450000 FBT | Sum of all block subsidies under the selected convention; below cap |
| Maximum permitted monetary amount under candidate `MAX_MONEY` | 21,000,000,000,000,000 sat = 210,000,000 FBT | Same | Consensus per-output and aggregate/range ceiling; not a supply counter |
| Actual circulating supply | Not fixed by specification; <= scheduled issuance minus unclaimed subsidy | Same | Depends on actual mined blocks and coinbase claims |
| Spendable supply | Not fixed; <= actual supply minus unspendable, lost or immature coins | Same | Depends on UTXO state, scripts, maturity and keys |
| Unissued remainder to intended cap | 11,550,000 sat = 0.11550000 FBT | 10,011,550,000 sat = 100.11550000 FBT | Scheduled rounding remainder that remains unissued |

These quantities are not interchangeable. In particular, `MAX_MONEY` is not the circulating supply, and the scheduled issuance is not the same as actual supply.

### 15.3 Evaluation against required criteria

| Criterion | Assessment of candidate `MAX_MONEY = 210,000,000 * COIN` |
|---|---|
| Consistency with stated maximum intended supply | Exact match: 210,000,000 FBT in atomic units |
| Consistency with Interpretation A issuance | Candidate exceeds 20,999,999,988,450,000 sat; all scheduled issuance fits under the ceiling |
| Consistency with Interpretation B issuance | Candidate exceeds 20,999,989,988,450,000 sat; all scheduled issuance fits under the ceiling |
| Integer-satoshi representation | Exact integer 21,000,000,000,000,000; no floating point |
| Monetary range validation | Fits `MonetaryRules::IsValid()` (`<= INT64_MAX / 2`); allows current Bitcoin default to remain unchanged |
| Per-output transaction validation | CheckTransaction accepts values <= candidate and rejects candidate + 1; existing pre-addition checks prevent overflow at candidate |
| Aggregate transaction output validation | CheckTransaction and GetValueOut reject aggregate sums > candidate before signed overflow |
| Fee calculation and validation | Fee is input sum minus output sum; chain `MoneyRange` enforces 0 <= fee <= candidate; Accumulated fee check at validation.cpp:2534 prevents overflow |
| Coinbase reward validation | `coinbase_out <= fees + subsidy(height)` remains enforced; candidate range permits Fairbit-sized fees and rewards while retaining boundary checks |
| Wallet balance and amount handling | Chain-aware wallet uses `getMonetaryRules().max_money`; candidate allows the Fairbit range and rejects values above it |
| RPC and JSON amount handling | Chain-aware RPC callers pass `getMonetaryRules().max_money`; candidate is exactly 210,000,000 FBT in 8-decimal JSON representation |
| Address-independent amount representation | `CAmount` values are address-independent; candidate works with all output types and scripts |
| Potential overflow and underflow | Candidate is far below `INT64_MAX / 2`; existing pre-addition checks and `GetValueOut` reject malformed sums; negative values rejected |
| Compatibility with Bitcoin-derived code | Global `MAX_MONEY` and Bitcoin chain defaults stay unchanged; Fairbit uses chain-scoped `MaxMoney` parameter; legacy/offline defaults need explicit handling if used for Fairbit |
| Code assuming original 21M BTC limit | Global constant, offline `bitcoin-tx`, single-argument legacy parsing/signing defaults, IPC schema/static assert, test framework and Bitcoin tests still assume global `MAX_MONEY`; these do not become Fairbit consensus limits when chain-aware paths pass Fairbit rules, but they need review before production release |
| Tests with hard-coded old range | Yes: Bitcoin unit tests, functional framework `MAX_MONEY = 21000000 * COIN`, compressor vector, fee rounder test, cluster linearization test, IPC static assertion, and provisional Fairbit tests with 500 FBT values; see Section 17 |

### 15.4 Monetary safety margin and recommendation

A strict maximum supply ceiling is the monetary policy limit of 210,000,000 FBT. A validation ceiling is a consensus sanity bound used to reject negative or oversized outputs, aggregate outputs, inputs, fees and coinbase values. A display or application-level maximum is a user-interface or RPC convenience limit. These are different roles even when they use the same numeric value.

Recommendation: use `MAX_MONEY = 210,000,000 * COIN = 21,000,000,000,000,000` satoshis as the final Fairbit production range value. There is no protocol reason to add arbitrary headroom above the intended maximum supply. A higher value would permit valid per-output or aggregate monetary values above 210,000,000 FBT even though the subsidy schedule cannot mint them, weakening consistency with the selected monetary policy and creating unnecessary divergence from the intended ceiling. A lower value would reject valid monetary amounts between that lower bound and the approved intended maximum and could reject legitimate transaction amounts or fees even though the schedule never issues that much.

The candidate does not itself enforce the supply cap. Cumulative issuance is constrained by the deterministic subsidy schedule and the coinbase rule `coinbase_out <= fees + GetBlockSubsidy(height)`, plus transaction conservation (`nValueIn >= value_out`). Because the infinite integer-rounded schedule sum is below the cap under both conventions, no cumulative-supply state argument is required for this schedule, but the schedule and coinbase validation must be implemented exactly.

## 16. Monetary Validation and Cross-Component Dependency Analysis

The following table classifies inspected dependencies. "Direct consensus" means a rule that can change block or transaction validity. "Indirect application" means wallet, RPC, mining template, GUI or protocol behavior that must agree with consensus but is not itself the block validity rule. "Test-only" means test or fuzz code. "Not applicable" means inspected and found not to depend on the monetary limit.

| Component / area | Inspected evidence | Impact classification | Current state and required follow-up |
|---|---|---|---|
| Consensus monetary rules | `src/consensus/monetary.h`, `src/consensus/params.h`, `src/kernel/chainparams.cpp` | Direct consensus | Chain-aware `MonetaryRules`; Fairbit provisional `nMaxMoney` is 210M FBT; final production value still pending approval |
| Block subsidy calculation | `src/validation.cpp:1834–1837`, `src/consensus/monetary.h:57–94` | Direct consensus | Uses chain rules; existing Fairbit branch implements Interpretation A style with provisional interval/subsidy; production schedule not implemented |
| Transaction output validation | `src/consensus/tx_check.cpp:31–44` | Direct consensus | Uses `money.max_money`, rejects negatives, oversized single outputs and oversized accumulated outputs before addition |
| Transaction input and fee validation | `src/consensus/tx_verify.cpp:164–218` | Direct consensus | Uses `money.MoneyRange`, pre-addition accumulation check, `GetValueOut(money.max_money)` and fee range check |
| Coinbase reward validation | `src/validation.cpp:2534,2602–2606` | Direct consensus | Checks accumulated fees and `coinbase_out > fees + subsidy(height)`; error `bad-cb-amount` |
| Transaction value retrieval | `src/primitives/transaction.cpp:98–108` | Direct consensus | `GetValueOut(max_money)` expresses explicit limit and prevents overflow; legacy callers may pass global default |
| Genesis construction | `src/kernel/chainparams.cpp` Fairbit test-chain constructors | Direct consensus / identity | Existing test genesis coinbase output is 0; no production genesis exists; production genesis specification remains unapproved |
| Mining and block template construction | `src/node/miner.cpp:190,455`; `src/node/mining_args.cpp:67` | Indirect application plus consensus-coupled mining output | Uses chain subsidy and chain max money; coinbase construction and fee threshold must be re-verified after production schedule implementation |
| Mempool argument parsing | `src/node/mempool_args.cpp:47`; `src/node/mining_args.cpp:67` | Indirect application | Passes chain max money to fee parsing; existing Fairbit tests cover provisional 210M range; production re-verification needed |
| Mempool transaction checks | `src/validation.cpp:5835`, `src/txmempool.cpp` via `CheckTxInputs` | Direct consensus / policy path | Uses chain rules; production boundary tests needed |
| Wallet amount and fee handling | `src/wallet/wallet.cpp:1741,2220,2264,3016,3037–3111`; `src/wallet/receive.cpp:34,47,83,96,154`; `src/wallet/rpc/coins.cpp:572–580`; `src/wallet/rpc/spend.cpp:228,573`; `src/wallet/rpc/transactions.cpp:773` | Indirect application | Chain-aware when wallet has chain context; wallet `LoadWalletArgs` falls back to global `MAX_MONEY` without chain context; re-verify production wallet behavior |
| RPC amount parsing and JSON | `src/rpc/util.cpp:104–134`; `src/rpc/util.h:117–134`; `src/rpc/rawtransaction_util.cpp:135,248,337`; `src/rpc/mempool.cpp:130,145,383,1446,1454`; `src/rpc/blockchain.cpp:2063,2179,2223` | Indirect application | Chain-aware RPC callers pass chain `max_money`; single-argument legacy overloads keep global `MAX_MONEY`; test RPC boundaries in production |
| RPC raw transaction/PSBT additive checks | `src/rpc/rawtransaction.cpp:1235,1608`; `src/node/psbt.cpp:48,112,118` | Indirect application, non-consensus | Inherited upstream `money.MoneyRange(a + b)` additive pattern; not block validity; future hardening should use pre-addition bound checks if this path is in scope; do not treat as consensus rule |
| Signing | `src/script/sign.cpp:41–48,69–70,1028–1073`; `src/script/sign.h:66–67,134`; `src/common/types.h:57`; `src/wallet/scriptpubkeyman.cpp:1346–1357` | Indirect application / consensus signature content | Default signing limit is global `MAX_MONEY`; chain-aware callers can pass explicit `max_money`; verify all production signing paths pass chain value |
| Offline `bitcoin-tx` | `src/bitcoin-tx.cpp:564` | Indirect/offline tool; not consensus | Uses global `MoneyRange` and has no chain context; documented limitation; do not claim Fairbit amounts above 21M FBT are supported by this tool |
| Kernel API | `src/kernel/bitcoinkernel.cpp:1566`; kernel headers/wrapper modified in existing tree | Indirect API / potential consensus consumer | Params overload uses `params.GetMonetaryRules()`; legacy default API preserves Bitcoin rules; verify production consumers use chain params |
| Networking fee filter | `src/net_processing.cpp:5319` | Indirect protocol / non-consensus | Uses chain `MoneyRange`; not a consensus validity rule; test Fairbit fee-filter boundary behavior |
| Indexing / stats | `src/index/coinstatsindex.cpp:110`; `src/rpc/blockchain.cpp:2223` | Indirect application | Uses chain `GetBlockSubsidy()`; verify production subsidy reporting after implementation |
| GUI / Qt | `src/qt/bitcoinunits.cpp:229`; `src/qt/transactionrecord.cpp:50`; `src/qt/transactiondesc.cpp:245`; `src/qt/psbtoperationsdialog.cpp:196,264`; existing Qt edits use `Params().GetConsensus().GetMonetaryRules()` | Indirect application, uncompiled | `BUILD_GUI=OFF`; no Qt in CMake cache; not compiled or tested; cannot claim GUI safety; future GUI build and tests required if GUI is in scope |
| IPC | `src/ipc/capnp/mining.capnp:15`; `src/ipc/test/ipc_tests.cpp:29` | Indirect application/integration, build-blocked | `ENABLE_IPC=OFF`; `capnp` missing; schema `maxMoney` is Bitcoin 2,100,000,000,000,000 and `static_assert` ties it to global `MAX_MONEY`; if IPC is enabled for Fairbit, schema and assertion need a chain-aware decision; not verified |
| Serialization / deserialization | `src/consensus/amount.h:12` (`CAmount = int64_t`); `src/compressor.h:40–42,103–109`; UTXO snapshot check `src/validation.cpp:5835` | Direct representation; no extra `MAX_MONEY` in serialization itself | CAmount width accepts 21 quadrillion satoshis; compression routines have no global `MAX_MONEY` bound; amount range checks happen in validation; test compression and serialization boundaries for candidate value |
| Amount formatting | `src/util/moneystr.cpp:22–44` (`FormatMoney`) | Indirect/display; no monetary bound | Uses `COIN` division and formatting, not `MAX_MONEY`; chain-aware parsing overload exists; formatting alone does not impose Bitcoin limit |
| Tests | `src/test/monetary_tests.cpp`, `src/test/fairbit_tests.cpp`, `src/test/validation_tests.cpp`, `src/test/transaction_tests.cpp`, `src/test/feerounder_tests.cpp`, `src/test/util/cluster_linearize.h`, functional framework files | Test-only | Many Bitcoin hard-coded 21M assumptions; Fairbit tests currently hard-code provisional 500 FBT / 210,000 values; new production vectors and updated chain tests required only in a later authorized phase |
| Documentation | `fairbit-docs/PHASE_C_*`, `PHASE_D2_*`, `PHASE_D3_1_*`, `PHASE_D4*` | Documentation-only | Historical reports must remain unchanged; this report records status distinctions and pending decisions |
| Bundled third-party / unrelated code | `src/minisketch/*` hex tables; unrelated test hex data (`src/test/net_tests.cpp`, linearization hex vectors, `src/test/data/sighash.json`) | Not applicable | Search matches are unrelated hex/table data, not monetary limits; no change needed |

Limitations: GUI was not compiled; IPC was not compiled; fuzz targets were not built; five auxiliary CTest entries were not run; this phase did not perform runtime integration tests. Any statement about those components is limited to source inspection.

## 17. Hidden Monetary Assumptions Search

### 17.1 Search coverage

Searches covered `src/`, `src/test/`, `test/functional/`, `fairbit-docs/`, `cmake/`, and `contrib/`. Search terms included:

`MAX_MONEY`, `MoneyRange`, `COIN`, `CENT`, `GetBlockSubsidy`, `GetBlockReward`, `nSubsidyHalvingInterval`, `nMaxMoney`, `nInitialSubsidy`, `initial subsidy`, `initial_subsidy`, `210000`, `210'000`, `1050000`, `1,050,000`, `500 * COIN`, `100 * COIN`, `50 * COIN`, `21,000,000`, `210,000,000`, `21000000`, `210000000`, `210'000'000`.

`cmake/` and `contrib/` returned no matches for the searched monetary terms.

### 17.2 Classification of relevant results

| Category | Files and locations | Finding / contradiction |
|---|---|---|
| Active production code — Bitcoin defaults | `src/consensus/amount.h:12,15,26,27`; `src/consensus/monetary.h:17–34,57–104`; `src/consensus/params.h:93,95,97,133–135` | Global `MAX_MONEY` is Bitcoin 21M FBT-equivalent; `MonetaryRules` and `Params` defaults preserve Bitcoin 50 COIN / 210,000 / `MAX_MONEY`; `MonetaryRules::GetSubsidy()` implements Bitcoin and Fairbit schedule branches. No change made. |
| Active production code — provisional Fairbit implementation | `src/kernel/chainparams.cpp:698–701,791–794`; `src/kernel/chainparams.cpp` Fairbit classes `nPowTargetSpacing = 10 * 60` | Existing `fairbit-testnet` and `fairbit-regtest` use 500 FBT, 210,000 blocks, 210M FBT `nMaxMoney`, 600 s spacing; `FAIRBIT_ELIGIBLE_BLOCKS` uses Interpretation A-style formula. This contradicts the selected production 100 FBT / 1,050,000 / 60 s direction if mistaken for production. |
| Active production code — chain-aware consensus validation | `src/consensus/tx_check.cpp:37,39`; `src/consensus/tx_verify.cpp:191,201,209`; `src/primitives/transaction.cpp:98–108`; `src/validation.cpp:1834–1837,2534,2602–2606,5835` | Uses `money.max_money`, `money.MoneyRange()` and chain `GetBlockSubsidy()`. No Fairbit consensus path found using global `MAX_MONEY` directly in these inspected checks. |
| Active production code — mining/RPC/index/net | `src/node/miner.cpp:190,455`; `src/node/mempool_args.cpp:47`; `src/node/mining_args.cpp:67`; `src/rpc/blockchain.cpp:2179,2223`; `src/rpc/rawtransaction_util.cpp:135,248,337`; `src/rpc/mempool.cpp:130,145,383,1446,1454`; `src/index/coinstatsindex.cpp:110`; `src/net_processing.cpp:5319`; `src/bitcoin-util.cpp:170` | Chain-aware callers pass active chain rules for fee parsing, subsidy, mining threshold and fee filter. `bitcoin-util` reports `subsidy_halving_interval` from consensus params. Re-verification needed after production values change. |
| Active production code — legacy/offline defaults | `src/util/moneystr.cpp:47`; `src/util/moneystr.h:22–24`; `src/rpc/util.cpp:119,129`; `src/rpc/util.h:117–134`; `src/common/types.h:57`; `src/script/sign.h:66–67,134`; `src/script/sign.cpp:69–70,1058–1065`; `src/wallet/wallet.cpp:3016`; `src/bitcoin-tx.cpp:564` | Single-argument parsing, signing defaults, no-chain wallet fallback and offline `bitcoin-tx` retain Bitcoin `MAX_MONEY`. These are documented non-consensus/legacy limitations; production Fairbit callers must pass chain rules. |
| Active production code — IPC schema/assertion | `src/ipc/capnp/mining.capnp:15`; `src/ipc/test/ipc_tests.cpp:29` | `const maxMoney :Int64 = 2100000000000000` is Bitcoin's 21M FBT equivalent, not Fairbit's 210M FBT value; `static_assert(... == MAX_MONEY)` ties schema to global `MAX_MONEY`. IPC is disabled and uncompiled. This is a direct contradiction to resolve only if IPC enters Fairbit production scope. |
| Active production code — GUI sources | `src/qt/bitcoinunits.cpp:229`; `src/qt/transactionrecord.cpp:50`; `src/qt/transactiondesc.cpp:245`; `src/qt/psbtoperationsdialog.cpp:196,264`; other modified Qt files | Source calls chain rules, but GUI is not compiled (`BUILD_GUI=OFF`); no runtime verification; must not claim GUI behavior safe. |
| Active production code — wallet/RPC details | `src/wallet/receive.cpp:34,47,83,96,154`; `src/wallet/wallet.cpp:1741,2220,2264,3037–3111`; `src/wallet/rpc/coins.cpp:572–580`; `src/wallet/rpc/spend.cpp:228,573`; `src/wallet/rpc/transactions.cpp:773`; `src/rpc/rawtransaction.cpp:225,707,1136,1235,1608,2027`; `src/node/psbt.cpp:48,112,118` | Chain-aware wallet/RPC mostly passes explicit chain `max_money`; additive `MoneyRange(a + b)` patterns in non-consensus RPC/PSBT paths are inherited and are not block validity checks. Future hardening audit needed if policy scope includes them. |
| Historical/provisional Fairbit tests | `src/test/monetary_tests.cpp:50–59` (`FAIRBIT_MAX_MONEY = 210'000'000 * COIN`, `FAIRBIT_INITIAL_SUBSIDY = 500 * COIN`, `FAIRBIT_HALVING_INTERVAL = 210'000`, total `20'999'999'996'850'000`, remainder `3'150'000`); `src/test/fairbit_tests.cpp:38–39`; `test/functional/feature_fairbit_regtest.py:82,87,108,118` | These tests verify the provisional 500 FBT test-chain schedule and the 210M FBT range. They do **not** verify the production 100 FBT / 1,050,000 schedule. No test was modified in D.4C. |
| Historical Bitcoin tests with hard-coded 21M assumptions | `src/test/transaction_tests.cpp:881,1168,1237`; `src/test/validation_tests.cpp:27–64`; `src/test/validation_chainstate_tests.cpp:90`; `src/test/amount_tests.cpp:19–20,94`; `src/test/feerounder_tests.cpp:31–32`; `src/test/compress_tests.cpp:23,48`; `src/test/util/cluster_linearize.h:213`; `src/test/util/random.h:37`; `src/test/txospenderindex_tests.cpp:35`; `src/test/kernel/test_kernel.cpp:1371,1408,1416`; `src/test/util/mining.cpp:58` | These are Bitcoin regression/test assumptions. They must stay valid for Bitcoin while production Fairbit tests use chain-aware limits. `feerounder_tests` explicitly expects `fee_rounder.round(MAX_MONEY) == 9170997`; `cluster_linearize.h` has a static assertion based on `2 * 21000000 * 100000000`. Do not mechanically replace them. |
| Test fixtures / fuzz / wallet tests | `src/test/data/tx_valid.json:74,78`; `src/test/data/tx_invalid.json:42,46`; `src/test/fuzz/integer.cpp:74,77,98`; `src/test/fuzz/transaction.cpp:72`; `src/test/fuzz/fees.cpp:28`; `src/test/fuzz/mini_miner.cpp:74,75,99`; `src/test/fuzz/script_flags.cpp:48`; `src/test/fuzz/util/mempool.cpp:24`; `src/test/fuzz/util.cpp:31`; `src/test/fuzz/coins_view.cpp:332`; `src/test/fuzz/coinscache_sim.cpp:110`; `src/wallet/test/fuzz/coinselection.cpp:56–358`; `src/wallet/test/fuzz/spend.cpp:41,68`; `src/test/bench/duplicate_inputs.cpp:53` | Test-only/fuzz/benchmark code uses global `MAX_MONEY` and Bitcoin fixed data. Fuzz was not built; benchmark was not run. |
| Functional test framework / tests | `test/functional/test_framework/messages.py:46,722` (`MAX_MONEY = 21000000 * COIN`; `CTransaction.is_valid` limit); `test/functional/test_framework/compressor.py:58` (21M vector); `test/functional/data/invalid_txs.py:31,216,223`; `test/functional/p2p_ibd_txrelay.py:6,46`; `test/functional/feature_assumeutxo.py:25,151,156`; `test/functional/mempool_accept.py:27,253,262`; `test/functional/mempool_limit.py:258`; `test/functional/feature_fairbit_regtest.py:82,87,108,118` | Test-only. Functional framework's generic `MAX_MONEY` and `CTransaction.is_valid` still use Bitcoin's 21M limit; Fairbit functional test uses explicit `210000000.00000001` RPC rejection and provisional 500 FBT coinbase values. Production Fairbit functional tests need chain-specific fixtures; do not weaken generic tests. |
| Documentation and research | `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`; `fairbit-docs/PHASE_C_MONETARY_POLICY_ANALYSIS.md`; `fairbit-docs/PHASE_D2_*`; `fairbit-docs/PHASE_D3_1_*`; `fairbit-docs/PHASE_D4*`; `fairbit-docs/research/monetary_*.py`, `asert_reference.py`, `monetary_vectors.json` | Documentation/research only. Records both the Phase C 100 FBT/1,050,000/60 s approval and the D.2/D.3.1 provisional 500 FBT/210,000/600 s implementation. The historical conflict is preserved and not rewritten. |
| Unrelated occurrences | `src/minisketch/src/fields/*.cpp` (hex tables containing digits such as `210000`), random hex strings in tests (`src/test/net_tests.cpp:370`, linearization hex vectors, `src/test/data/sighash.json`) | Not monetary assumptions; no action needed. |

### 17.3 Key contradictions affecting future production implementation

1. **Selected production schedule versus current Fairbit test-chain implementation:** 100 FBT / 1,050,000 / 60 s versus 500 FBT / 210,000 / 600 s. The code lives in `src/kernel/chainparams.cpp` and tests in `src/test/monetary_tests.cpp`, `src/test/fairbit_tests.cpp`, `test/functional/feature_fairbit_regtest.py`.
2. **Production intended cap versus IPC schema:** production direction says 210,000,000 FBT; IPC `mining.capnp` and static assertion retain Bitcoin's 21,000,000 FBT value. IPC is disabled, so this is not a current consensus bug, but it must be resolved if IPC is in Fairbit production scope.
3. **Global Bitcoin limit versus Fairbit chain limit:** global `MAX_MONEY` is Bitcoin's 21M FBT equivalent while Fairbit provisional chain `nMaxMoney` is 210M FBT. Inspected chain-aware consensus paths use `MonetaryRules`, but legacy/offline defaults still use global `MAX_MONEY`; production call-site verification remains required.
4. **Fairbit tests versus production schedule:** existing Fairbit tests hard-code the provisional 500 FBT / 210,000 schedule and totals. They cannot be cited as verification of the production 100 FBT schedule.
5. **Height convention in existing code versus owner approval:** `FAIRBIT_ELIGIBLE_BLOCKS` currently computes `(height - 1) / halving_interval`, which is Interpretation A style. Implementation does not equal approval; Phase C still marks Interpretation A as requiring further owner approval.

## 18. Proposed Future Consensus Test Matrix

These tests are proposed only. None was implemented in Phase D.4C. They must be added in a later authorized phase with exact integer vectors.

### 18.1 `MAX_MONEY` and amount validation matrix

| ID | Test case | Layer | Expected result |
|---|---|---|---|
| T-01 | Amount 0 satoshis | Consensus / RPC / wallet | Accepted as valid zero value where transaction structure permits |
| T-02 | Amount 1 satoshi | Consensus / RPC | Accepted |
| T-03 | Single output equal to `MAX_MONEY` (21,000,000,000,000,000 sat) | `CheckTransaction`, `GetValueOut` | Accepted for Fairbit chain; rejected for Bitcoin chain with Bitcoin limit |
| T-04 | Single output `MAX_MONEY + 1` sat | `CheckTransaction`, `GetValueOut` | Rejected `bad-txns-vout-toolarge` / range exception |
| T-05 | Output -1 satoshi | `CheckTransaction` | Rejected `bad-txns-vout-negative` |
| T-06 | Outputs at negative values other than -1 | `CheckTransaction`, wallet/RPC | Rejected or invalid amount; no wrap-around |
| T-07 | Two outputs whose sum equals `MAX_MONEY` | `CheckTransaction`, `GetValueOut` | Accepted for Fairbit chain |
| T-08 | Two outputs whose sum equals `MAX_MONEY + 1` | `CheckTransaction`, `GetValueOut` | Rejected `bad-txns-txouttotal-toolarge` |
| T-09 | One input equal to `MAX_MONEY`, output below it | `CheckTxInputs` | Accepted; fee within range |
| T-10 | Input value `MAX_MONEY + 1` | `CheckTxInputs` | Rejected `bad-txns-inputvalues-outofrange` on Fairbit |
| T-11 | Accumulated inputs exceed `MAX_MONEY` through many inputs | `CheckTxInputs` | Rejected before signed addition; no overflow |
| T-12 | Valid fee amount at chain range boundary | `CheckTxInputs`, `ConnectBlock` | Accepted if `coinbase_out <= fees + subsidy` |
| T-13 | Invalid fee amount above `MAX_MONEY` or negative | `CheckTxInputs`, `ConnectBlock` | Rejected `bad-txns-fee-outofrange` / accumulated fee rejection |
| T-14 | Coinbase output equal to `fees + subsidy(height)` | `ConnectBlock` | Accepted |
| T-15 | Coinbase output equal to `fees + subsidy(height) + 1` sat | `ConnectBlock` | Rejected `bad-cb-amount` |
| T-16 | Coinbase output above `MAX_MONEY` in malformed block | `GetValueOut(max_money)` / `ConnectBlock` | Rejected; no overflow |
| T-17 | `GetValueOut(MAX_MONEY)` on aggregate exactly at limit and one above | `primitives/transaction.cpp` | Exact value returned at limit; exception above limit |
| T-18 | RPC/JSON parse exact 210,000,000.00000000 and 210,000,000.00000001 | RPC `AmountFromValue` | Exact accept and reject `Amount out of range` |
| T-19 | RPC/JSON parse negative and excessive-precision amounts | RPC | Reject negative; reject non-8-decimal precision |
| T-20 | Wallet signing at and above chain max | `SignTransaction`, `MutableTransactionSignatureCreator` | Accept valid at chain max; reject above max and negative |
| T-21 | Serialization/compression round-trip at 0, 1, `MAX_MONEY` | Serialization/compressor | Exact round-trip; no truncation or sign error |
| T-22 | UTXO snapshot/deserialization value at limit and above limit | Validation snapshot path | Accept limit; reject above limit |
| T-23 | Additive overflow attempt with repeated `MAX_MONEY` outputs and inputs | `CheckTransaction`, `CheckTxInputs`, `ConnectBlock` | Reject before overflow; never wrap signed `CAmount` |
| T-24 | Bitcoin regression at global `MAX_MONEY` and +1 | Bitcoin suites | Unchanged Bitcoin behavior: global `MAX_MONEY` unchanged; Bitcoin chain rejects Fairbit-only values |
| T-25 | Legacy single-argument parsing/signing/offline tool behavior | Legacy/offline tests | Remains Bitcoin default unless explicitly changed by separate authorization |

### 18.2 Subsidy height convention matrix

| ID | Test case | Expected in Interpretation A | Expected in Interpretation B |
|---|---|---|---|
| H-01 | Height 0 | 0 | 0 |
| H-02 | Negative heights, including `INT_MIN` | 0 | 0 |
| H-03 | Height 1 | 10,000,000,000 sat | 10,000,000,000 sat |
| H-04 | Height 2 | 10,000,000,000 sat | 10,000,000,000 sat |
| H-05 | Height immediately before first halving | height 1,050,000: 10,000,000,000 sat | height 1,049,999: 10,000,000,000 sat |
| H-06 | Height at first halving | height 1,050,001: 5,000,000,000 sat | height 1,050,000: 5,000,000,000 sat |
| H-07 | Height immediately after first halving | height 1,050,002: 5,000,000,000 sat | height 1,050,001: 5,000,000,000 sat |
| H-08 | Second halving | height 2,100,001: 2,500,000,000 sat | height 2,100,000: 2,500,000,000 sat |
| H-09 | Era 33 first and last blocks | 34,650,001 and 35,700,000: 1 sat | 34,650,000 and 35,699,999: 1 sat |
| H-10 | First zero-subsidy block | 35,700,001: 0 | 35,700,000: 0 |
| H-11 | Extremely large heights (`INT_MAX`) | 0 | 0 |
| H-12 | Total issuance from per-era method and closed-form method | 20,999,999,988,450,000 sat | 20,999,989,988,450,000 sat |
| H-13 | First production coinbase reward at height 1 | 100 FBT | 100 FBT |
| H-14 | Genesis coinbase output | 0 | 0 |

### 18.3 Chain and integration tests after production implementation

- Mining template coinbase value at heights 0, 1, era boundaries and last nonzero height.
- Coinbase overpayment rejection by exactly one satoshi at boundary heights.
- Wallet receive/spend/fee behavior at values above Bitcoin's 21M FBT limit and at Fairbit boundary.
- RPC `createrawtransaction`, `sendtoaddress`, `getblocktemplate`, `getblockstats`, `gettransaction` boundary behavior.
- Reorg across a halving boundary with identical subsidy rules on all nodes.
- Bitcoin regression: Bitcoin genesis, subsidy schedule, global `MAX_MONEY`, global `MoneyRange()` and Bitcoin chain parameters unchanged.
- Negative and malformed amount tests for overflow-sensitive paths.

## 19. Technical Recommendation — Height Convention

**Recommendation: Interpretation A.** This is a recommendation only. Interpretation A remains **PENDING OWNER APPROVAL** and is not yet settled consensus.

Reasons supported by evidence:

1. **Genesis semantics are explicit and consistent.** Both interpretations return zero at height 0, but A explicitly treats height 0 as a separate zero-subsidy genesis and starts eligible-block counting at height 1. This matches the approved "Genesis reward | 0 FBT" rule without making era 0 implicitly include a non-issuing genesis block.
2. **First eligible subsidy height is clear.** Height 1 receives 100 FBT under A. The first halving occurs at height 1,050,001 after exactly 1,050,000 eligible subsidy blocks.
3. **Halving boundaries match the approved interval wording.** The owner approved "1,050,000 eligible blocks" per halving interval. A gives every full nonzero era exactly 1,050,000 eligible blocks: heights 1 through 1,050,000 in era 0, 1,050,001 through 2,100,000 in era 1, and so on. B gives era 0 only 1,049,999 eligible blocks because height 1,050,000 is already era 1.
4. **Issuance arithmetic is clean.** A totals 20,999,999,988,450,000 satoshis, leaving 11,550,000 satoshis (0.1155 FBT) unissued below the 210,000,000 FBT cap. B totals 100 FBT less and leaves 100.1155 FBT unissued. Both are below the cap, but A is the only convention that preserves full era length in the first era.
5. **Implementation simplicity and auditability.** A's formula is simple once the height-zero guard is explicit. The current provisional Fairbit code already expresses A-style `(height - 1) / interval` arithmetic, so a production implementation would follow the same documented shape. That existing code does not approve the convention, but it shows the rule is straightforward to implement and test.
6. **Long-term maintainability and consensus safety.** A has fewer surprising special cases for audits: genesis is separate, and every full subsidy era has the same block count. It reduces the chance of an auditor or independent implementation assuming 1,050,000 eligible blocks in era 0 and disagreeing with B at height 1,050,000.
7. **Consensus compatibility lesson.** The choice must be fixed before launch. After launch, changing the convention would change subsidies and coinbase validity at halving boundaries, risking a chain split and disagreement between miners, nodes, wallets, explorers, indexers and independent implementations.

Consequences of selecting A: production era 0 has 1,050,000 eligible blocks; first halving at 1,050,001; final nonzero block 35,700,000; first zero block 35,700,001; scheduled issuance 20,999,999,988,450,000 satoshis; residual 11,550,000 satoshis; all future tests and vectors must use these boundaries.

Consequences of selecting B: production era 0 has 1,049,999 eligible blocks; first halving at 1,050,000; final nonzero block 35,699,999; first zero block 35,700,000; scheduled issuance 20,999,989,988,450,000 satoshis; residual 10,011,550,000 satoshis; every halving boundary is one block earlier than A and total issuance is 100 FBT lower.

## 20. Technical Recommendation — `MAX_MONEY`

**Recommendation: `MAX_MONEY = 210,000,000 * COIN = 21,000,000,000,000,000` satoshis for the Fairbit production chain.** This is a recommendation only. Final `MAX_MONEY` remains **PENDING OWNER APPROVAL**.

Technical justification:

1. **Exact match to selected maximum intended supply.** The owner-selected production direction states 210,000,000 FBT maximum. The exact atomic-unit value is 21,000,000,000,000,000 satoshis. Using the same value as the consensus monetary range ceiling avoids an unexplained mismatch between policy and validation.
2. **Fits existing integer and validation structure.** `CAmount` is `int64_t`; `MonetaryRules::IsValid()` allows up to `INT64_MAX / 2` = 4,611,686,018,427,387,903 satoshis. The candidate is far below that bound, leaving 4,590,686,018,427,387,903 satoshis of safety margin below the half-range guard.
3. **Consistent with both issuance interpretations.** Under A, scheduled issuance is 20,999,999,988,450,000 satoshis, 11,550,000 satoshis below the candidate. Under B, scheduled issuance is 20,999,989,988,450,000 satoshis, 10,011,550,000 satoshis below the candidate. Neither schedule exceeds the candidate.
4. **Does not require a cumulative supply counter.** `MAX_MONEY` is a per-output, aggregate, fee and coinbase validation bound, not a running supply total. Given the deterministic schedule sum below the cap and existing transaction conservation rules, the coinbase upper bound prevents issuance above the schedule sum; no cumulative-supply state argument is needed for this design.
5. **Avoids arbitrary headroom.** Setting `MAX_MONEY` above 210,000,000 FBT would accept outputs, fees or aggregates above the intended supply ceiling without a protocol reason. Setting it below 210,000,000 FBT would reject amounts in the intended range and create a policy/validation mismatch. Exact equality is the clearest defensible value.
6. **Preserves Bitcoin.** Global `MAX_MONEY = 21,000,000 * COIN` and global `MoneyRange()` remain unchanged in `src/consensus/amount.h`; Bitcoin chain parameters inherit the Bitcoin defaults. Production Fairbit must use chain-scoped `nMaxMoney = 210'000'000 * COIN` and `Consensus::MonetaryRules`, not change the global constant.

Relevant implementation dependencies: production chain parameters (`nMaxMoney`, `GetMonetaryRules()`), all consensus validation paths (`CheckTransaction`, `CheckTxInputs`, `ConnectBlock`, `GetValueOut`), mining/coinbase construction, wallet and RPC chain-aware paths, legacy signing/offline defaults, IPC schema if enabled, Qt if enabled, and test vectors. Existing provisional Fairbit chain constructors already set `nMaxMoney = 210'000'000 * COIN`; this is provisional implementation evidence, not owner approval of the final constant.

Consequences of selecting the recommendation: Fairbit accepts monetary values up to exactly 210,000,000 FBT, rejects 210,000,000 FBT plus one satoshi, keeps Bitcoin behavior unchanged, and requires updating production chain parameters, tests and call-site verification only in a later authorized phase.

Consequences of selecting an alternative: a lower value would reject intended-range amounts and contradict the selected maximum; a higher value would create an unjustified validation ceiling above the stated supply policy and would require re-auditing all overflow, wallet, RPC, IPC and test assumptions. Any alternative needs an explicit technical rationale in the owner decision.

## 21. Monetary Consensus Risk Register

| ID | Risk | Likelihood | Impact | Evidence | Mitigation | Owner decision required? |
|---|---|---:|---|---|---|---|
| R-01 | Height off-by-one error in implementation | Medium | Critical | A and B differ at height 1,050,000; existing code uses `(height - 1)` for test chains; C++ negative division can be surprising | Owner selects convention; exact boundary tests at heights 0, 1, 1,050,000, 1,050,001, 2,100,000, 2,100,001, 35,700,000, 35,700,001; independent integer vectors | Yes — D4C-001 |
| R-02 | Genesis subsidy ambiguity or accidental genesis reward | Medium | Critical | Both era formulas need explicit height 0 guard; genesis reward 0 is approved; test genesis code exists only for provisional chains | Keep `height <= 0` guard; assert genesis reward 0 and check genesis coinbase output; test negative and zero heights | Yes — confirm specification, then implementation gate |
| R-03 | Incorrect first subsidy height | Low | Critical | Height 1 must be first 100 FBT block; an extra offset could delay subsidy | Test height 0 = 0, height 1 = 100 FBT, height 2 = 100 FBT in unit and functional tests | No separate decision; covered by D4C-001 and implementation review |
| R-04 | Incorrect halving boundary | Medium | Critical | A boundaries are `n*1,050,000+1`; B boundaries are `n*1,050,000`; one-block error changes 100 FBT per era-0 block and shifts all later boundaries | Freeze exact vectors for every era start/end; compare independent implementation to repository tests before merge | Yes — D4C-001 |
| R-05 | Incorrect total scheduled issuance | Low | Critical | A total is 20,999,999,988,450,000 sat; B total is 20,999,989,988,450,000 sat; one-satoshi mismatch is a stop condition | Two independent calculation methods; assert exact total and residual; no floating point; stop on any one-satoshi mismatch | Yes — D4C-001 and later test-vector gate |
| R-06 | `MAX_MONEY` inconsistency | Medium | Critical | Global `MAX_MONEY` is 2.1 quadrillion sat (21M FBT); Fairbit provisional `nMaxMoney` is 21 quadrillion sat (210M FBT); final constant pending | Owner approves final value; keep global Bitcoin constant unchanged; set production chain `nMaxMoney` from approved decision; audit all call sites | Yes — D4C-002 |
| R-07 | Monetary validation mismatch between layers | Medium | Critical | Consensus uses chain `money.max_money`, but legacy parsing/signing defaults, wallet fallback, offline tool, IPC schema and test framework retain Bitcoin 21M limit | Audit production call paths; ensure chain-aware `MonetaryRules` passed through consensus, mining, wallet, RPC, PSBT, kernel; test boundary at 21M and 210M; record IPC/offline limitations | Partly — D4C-002; scope decisions for IPC/GUI/fuzz may be separate |
| R-08 | Wallet/RPC range mismatch | Medium | High | Chain-aware RPC/wallet paths exist; single-argument overloads and no-chain wallet fallback use global `MAX_MONEY`; additive `MoneyRange(a+b)` in non-consensus paths | Production integration tests for RPC/wallet at Fairbit boundary; ensure production callers pass chain max; review non-consensus additive checks without changing consensus | No separate consensus decision; implementation verification required |
| R-09 | Test coverage gaps | Medium | High | Production schedule not implemented or tested; GUI/IPC/fuzz not built; 5 CTest entries not run; functional test framework has 21M generic limit | Add production vectors and unit/functional tests in authorized phase; build and run required targets; disclose skipped/not-run tests; do not claim production coverage from provisional tests | Scope decision for GUI/IPC/fuzz; test-vector gate later |
| R-10 | Provisional implementation mistaken for production | High | Critical | Existing code and tests use 500 FBT / 210,000 / 600 s; Phase C/D4B selected 100 FBT / 1,050,000 / 60 s; historical reports preserve provisional values | Keep clear labels; require new production implementation and verification; do not cite provisional 500 FBT tests as production proof; owner decision sheet records pending status | Yes — explicit implementation authorization later |
| R-11 | Implementation proceeds before owner approval | Medium | Critical | Phase D.4 roadmap requires explicit authorization; D.4B/D.4C leave conventions pending; working tree uncommitted | Enforce gate: no production source/test/chain-param changes until D4C-001 and D4C-002 approved and Phase D.4 authorized; preserve baseline; report status not authorized | Yes — owner approval required |
| R-12 | IPC schema and static assertion contradiction | Low/Medium | Medium | `mining.capnp` `maxMoney` is Bitcoin 2.1 quadrillion sat; `static_assert` ties to global `MAX_MONEY`; IPC disabled, `capnp` missing | If IPC enters production scope, approve chain-aware schema or separate protocol range; build and test IPC in separate configuration; do not claim verified now | Yes if IPC in scope — D4-DEC-007 |
| R-13 | Bitcoin regression caused by global constant change | Low | Critical | Global `MAX_MONEY` and `MoneyRange()` are Bitcoin consensus defaults; tests assume 21M FBT | Never change global constant for Fairbit; use chain-scoped `MonetaryRules`; run Bitcoin regression tests after authorized implementation | No — standing rule; owner should preserve restriction |
| R-14 | Fee/policy arithmetic overflow or mismatch at 210M range | Low/Medium | Medium | Candidate fits `INT64_MAX/2`, but fee-rate/fee-fraction paths were not exhaustively audited at 210M range; prior D.2 notes non-consensus audit gap | Include boundary/overflow tests; audit fee arithmetic in authorized scope; do not change consensus range without evidence | No separate decision unless policy scope changes; implementation audit required |

Critical risks are R-01, R-02, R-04, R-05, R-06, R-07, R-10, R-11 and R-13 because a one-satoshi or height-convention mismatch can invalidate blocks, split nodes or create unintended issuance. R-10 and R-11 are process-critical: treating provisional code as production or starting implementation before approval defeats the consensus freeze.

## 22. Owner Decision Sheet

### Decision D4C-001 — Subsidy height convention

**Status: PENDING OWNER APPROVAL.**

| Item | Content |
|---|---|
| Interpretation A | `subsidy(0) = 0`; for `h >= 1`: `era = (h - 1) / 1,050,000`; `subsidy(h) = 10,000,000,000 >> era`; zero if `era >= 64`. Era 0 = heights 1–1,050,000. First halving at 1,050,001. Last nonzero height 35,700,000. First zero height 35,700,001. |
| Interpretation B | `subsidy(0) = 0`; for `h >= 1`: `era = h / 1,050,000`; `subsidy(h) = 10,000,000,000 >> era`; zero if `era >= 64`. Era 0 = heights 1–1,049,999. First halving at 1,050,000. Last nonzero height 35,699,999. First zero height 35,700,000. |
| Key differences | Era 0 length (1,050,000 vs 1,049,999 eligible blocks); first halving height (1,050,001 vs 1,050,000); final nonzero height (35,700,000 vs 35,699,999); total issuance (20,999,999,988,450,000 vs 20,999,989,988,450,000 sat); unissued remainder (11,550,000 vs 10,011,550,000 sat); difference exactly 100 FBT. |
| Independently verified calculations | Both verified with integer-only arithmetic and two agreeing total-issuance methods; all assertions passed. See Sections 9 and 10. |
| Technical recommendation | Interpretation A. |
| Consequences of selecting A | Every full era has exactly 1,050,000 eligible blocks; issuance 209,999,999.8845 FBT; residual 0.1155 FBT; first halving at 1,050,001; tests and vectors must use A boundaries. |
| Consequences of selecting B | Era 0 has 1,049,999 eligible blocks; issuance 209,999,899.8845 FBT; residual 100.1155 FBT; all halving boundaries one block earlier; tests and vectors must use B boundaries. |

`OWNER DECISION: PENDING`

No convention is selected on the owner's behalf by this report.

### Decision D4C-002 — Final `MAX_MONEY`

**Status: PENDING OWNER APPROVAL.**

| Item | Content |
|---|---|
| Current repository value | Global Bitcoin-derived `MAX_MONEY = 21'000'000 * COIN = 2,100,000,000,000,000` satoshis (`src/consensus/amount.h:26`). Provisional Fairbit test chains use `nMaxMoney = 210'000'000 * COIN = 21,000,000,000,000,000` satoshis (`src/kernel/chainparams.cpp:699,792`). |
| Recommended candidate | `210,000,000 * COIN` |
| Exact satoshi value | `21,000,000,000,000,000` satoshis |
| Technical justification | Exact atomic-unit representation of the 210,000,000 FBT intended supply; fits `CAmount` and `MonetaryRules::IsValid()`; both A and B scheduled issuance are below it; no arbitrary headroom; preserves global Bitcoin default. See Section 20. |
| Relationship to intended maximum supply | Equal to the selected maximum intended supply of 210,000,000 FBT; validation ceiling is not actual circulating supply and does not mint coins. |
| Relevant implementation dependencies | Production chain `nMaxMoney`, `MonetaryRules`, `CheckTransaction`, `CheckTxInputs`, `ConnectBlock`, `GetValueOut`, mining/coinbase, wallet, RPC, signing, kernel, IPC if enabled, Qt if enabled, tests. |
| Consequences of selecting the recommendation | Fairbit accepts values up to exactly 210,000,000 FBT and rejects 210,000,000 FBT plus one satoshi; Bitcoin global `MAX_MONEY` and Bitcoin chain behavior stay unchanged; production tests and call-site verification required in a later authorized phase. |
| Consequences of selecting an alternative | Lower value rejects intended-range amounts; higher value creates an unjustified validation ceiling above the stated supply policy and expands audit scope; any alternative needs a technical rationale. |

`OWNER DECISION: PENDING`

No `MAX_MONEY` value is approved on the owner's behalf by this report.

### Required status distinction

| Item | Status |
|---|---|
| Option A production monetary direction | **OWNER SELECTED** |
| Height convention | **PENDING OWNER APPROVAL** |
| Final `MAX_MONEY` | **PENDING OWNER APPROVAL** |
| Production monetary specification | **PARTIALLY DEFINED — FINAL CONVENTIONS PENDING** |
| Production implementation authorization | **NOT AUTHORIZED** |
| Production implementation status | **NOT IMPLEMENTED** |

Phase D.4C does not finalize the monetary specification and does not authorize implementation.

## 23. Future Implementation Dependencies

After the owner makes the two decisions in Section 22, implementation must not start automatically. The owner must issue a separate implementation authorization with scope, files and acceptance criteria.

| # | Dependency | Prerequisite or parallel condition | Status now |
|---:|---|---|---|
| 1 | Owner approval of height convention | Mandatory first gate; unlocks final monetary specification and consensus tests | Pending — D4C-001 |
| 2 | Owner approval of final `MAX_MONEY` | Mandatory first gate; unlocks final monetary specification, validation and wallet/RPC tests | Pending — D4C-002 |
| 3 | Consolidate final production monetary specification | After 1 and 2; prerequisite for all implementation | Not started; partially defined |
| 4 | Independent review of 60-second target block spacing | Can begin after 1/2 as a design review; prerequisite to difficulty, mining timing and production genesis; does not itself select ASERT parameters | Selected direction; review not performed |
| 5 | Difficulty adjustment algorithm and parameters, including ASERT if selected | After 3 and review 4; prerequisite to production genesis, mining and timing tests; owner decision D4-DEC-002 required; do not select ASERT parameters in this phase | Not approved; no ASERT code in `src/` |
| 6 | Production genesis block specification | After 3, 4 and 5; prerequisites include monetary schedule, spacing and difficulty anchor; owner decision D4-DEC-003 required; do not generate genesis in this phase | Not approved; no production genesis exists |
| 7 | Production network identity | Can proceed in parallel with 4–6 after 3 as an identity/value decision, but production chain parameters and release require it; owner decision D4-DEC-004 required; do not invent magic, ports, prefixes, seed or coin type values | Not approved; no production `ChainType::FAIRBIT` |
| 8 | Consensus activation rules | After 3 and preferably after 6/7 because activation heights and deployments must match the production chain layout; owner decision D4-DEC-005 required; do not invent activation heights | Not approved |
| 9 | Mining and coinbase behavior | After 1–3; final integration after 5–8; includes `GetBlockSubsidy` callers, `ConnectBlock` coinbase limit, templates, overpayment rejection and fee threshold checks | Existing provisional behavior only; production not implemented |
| 10 | Wallet and RPC compatibility | Can begin after 1–3 in parallel with difficulty/genesis design; final verification after production chain parameters exist; includes legacy defaults, IPC/GUI scope and boundary tests | Existing provisional Fairbit paths; production re-verification required |
| 11 | Consensus unit tests | Can begin after 1–3 alongside implementation; must use approved exact vectors; must include boundary, overflow and Bitcoin regression cases | Proposed matrix in Section 18; not implemented |
| 12 | Functional tests | After implementation of chain parameters and mining/wallet/RPC behavior; depends on 5–10 | Existing provisional Fairbit functional tests only |
| 13 | Regression tests | Continuous after code/test changes; full suite after integration; Bitcoin behavior must remain unchanged | Historical D.3.1 results only; not rerun in D.4C |
| 14 | Independent monetary calculation verification | Can begin after 1–2 and run in parallel with implementation; must verify both methods independently and freeze vectors before consensus code uses them (Phase C Gate 5) | D.4C verification complete for the two conventions; production implementation vectors not frozen |
| 15 | Full audit and release-readiness review | Last step; depends on 1–14 and all scope decisions; includes source diff, call-site audit, build/test results, skipped/not-run disclosure and independent review | Not started; not authorized |

Prerequisites are 1, 2 and 3 for any production monetary implementation. Work packages 4–10 may be planned in parallel only after their stated monetary/identity dependencies are resolved, but no work package is authorized by this report. Items 11–14 should run in parallel with implementation only after the final specification and owner authorization exist. Item 15 cannot begin until all preceding evidence is complete.

Unresolved matters that still prevent a fully locked production monetary specification and release plan include:

- Height convention (D4C-001) and final `MAX_MONEY` (D4C-002).
- Disposition of provisional test-chain values (`fairbit-testnet` and `fairbit-regtest` keep 500 FBT / 210,000 / 600 s or change to selected values).
- Difficulty algorithm/parameters, including ASERT or another choice (D4-DEC-002).
- Production genesis fields and hash (D4-DEC-003).
- Production network identity and default-chain policy (D4-DEC-004).
- Production consensus activation rules (D4-DEC-005).
- Test-chain spacing and confirmation of 60-second production spacing (D4-DEC-006).
- IPC, GUI and fuzz/auxiliary-test release scope (D4-DEC-007, D4-DEC-008, D4-DEC-009).
- Phase D.4 implementation authorization and acceptance criteria.
- Disposition of the zero-byte root file `5`.

## 24. Explicit Non-Implementation Declaration

Phase D.4C is documentation and decision preparation only.

- No production source file, consensus file, header, test, functional test, build configuration, chain parameter or monetary constant was modified.
- No existing Phase C, D.2, D.3.1, D.3.1A, D.4, D.4A or D.4B report was modified.
- `MAX_MONEY` was not changed.
- Global `MoneyRange()` and `MonetaryRules::MoneyRange()` were not changed.
- `src/consensus/monetary.h` subsidy logic was not changed.
- `src/kernel/chainparams.cpp` chain parameters were not changed.
- No test was added, deleted or weakened.
- No ASERT implementation was started.
- No production genesis block was generated.
- No production network identity, magic bytes, ports, address prefixes or activation parameters were defined.
- No temporary calculation script or generated calculation file remains in the repository or in `/tmp`.
- No commit, push, stage, unstage, reset, clean, stash, checkout, branch switch, rebase, cherry-pick or amend was performed.
- The zero-byte root file `5` was preserved.
- The existing uncommitted working tree and `build/` artifacts were preserved.

## 25. Final Verification and Repository Preservation

Verification performed after creating this report:

1. Report exists at `fairbit-docs/PHASE_D4C_FINAL_MONETARY_CONVENTION_AND_MAX_MONEY_DECISION_REVIEW.md`.
2. The complete report was inspected, including all 25 required sections.
3. All 25 required section headings are present.
4. Both interpretation formulas are documented with exact integer rules.
5. Independent calculations are reproducible by the formulas and assertions in Section 9.
6. Method 1 and Method 2 agree exactly for both interpretations.
7. All `MAX_MONEY` claims are grounded in inspected source locations in Sections 14–17.
8. Recommendations are clearly distinguished from owner approvals in Sections 19–22.
9. Both owner decisions remain `OWNER DECISION: PENDING`.
10. Production implementation remains NOT AUTHORIZED.
11. No source or test files changed.
12. No earlier report changed.
13. No temporary calculation files remain; temporary scripts were removed from the Windows temp area and WSL `/tmp`.
14. File `5` remains preserved at 0 bytes with unchanged mtime.
15. `git diff --check` exits 0.
16. No staged changes exist.
17. Branch `fairbit` and HEAD `f0ab1465925dae3a0bac3953e0a67793571cd4d0` remain unchanged.
18. The original 82 tracked modifications remain preserved with `git diff --stat` = 82 files changed, 678 insertions(+), 189 deletions(-).
19. The original untracked entries remain preserved, with exactly one additional untracked entry for this report: untracked count changes from 58 before to 59 after.
20. Comparison to the initial baseline status shows only the new D.4C report added; no other path added, modified, deleted or renamed.

Final status:

`PHASE D.4C: DOCUMENTATION AND DECISION PREPARATION COMPLETE — OWNER APPROVAL STILL REQUIRED — PRODUCTION IMPLEMENTATION NOT AUTHORIZED.`
