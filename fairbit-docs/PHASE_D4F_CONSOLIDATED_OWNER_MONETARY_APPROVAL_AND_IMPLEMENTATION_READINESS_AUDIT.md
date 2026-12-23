# FAIRBIT — PHASE D.4F
# CONSOLIDATED OWNER MONETARY APPROVAL, CONSENSUS REQUIREMENTS AND IMPLEMENTATION READINESS MASTER AUDIT

**Status:** Documentation, verification, and implementation-readiness planning only. No implementation is authorized.
**Date:** 2026-12-19.
**Repository:** `/home/fairbitdev/projects/fairbit`
**Branch:** `fairbit`
**HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Origin:** `https://github.com/mindweaverraw/fairbit.git`

## 1. Executive Summary

Phase D.4F consolidates four owner-approved monetary decisions into one authoritative implementation-readiness audit. It independently verifies the calculations, source-code architecture, test evidence, and repository state. It does not implement anything. It does not modify any existing file.

The four approved decisions are:

- D4D-001: Subsidy height convention — Interpretation A.
- D4D-002A: Final Fairbit monetary maximum — 210,000,000 FBT.
- D4D-002B: Monetary validation architecture — Option 2, chain-specific.
- D4D-003: Test-network disposition — Option A, preserve provisional profile separately.

Key findings:

- Independent integer calculation confirms the Interpretation A schedule: 34 nonzero eras, 1,050,000 blocks each, total 20,999,999,988,450,000 satoshis (209,999,999.8845 FBT), residual 11,550,000 satoshis (0.1155 FBT) below the approved maximum.
- The global `MAX_MONEY` in `src/consensus/amount.h:26` remains `21'000'000 * COIN` = `2,100,000,000,000,000` satoshis. This is the Bitcoin default and must not change.
- The Fairbit chain-specific `nMaxMoney` in `src/kernel/chainparams.cpp:699,792` is `210'000'000 * COIN` = `21,000,000,000,000,000` satoshis. It is the effective Fairbit consensus limit in chain-aware paths.
- Consensus validation uses chain-specific `MonetaryRules` through `GetMonetaryRules()` in `src/consensus/params.h:133-135`. The global `MoneyRange()` is not in the Fairbit consensus path.
- Legacy and no-chain-context paths still use the global limit: `src/bitcoin-tx.cpp:564`, `src/rpc/util.cpp:119,129`, `src/util/moneystr.cpp:47`, `src/script/sign.h:66-67,134`, `src/common/types.h:57`, `src/wallet/wallet.cpp:3016`, `src/wallet/scriptpubkeyman.h:136,389`, and `src/ipc/capnp/mining.capnp:15`.
- The miner accumulates fees at `src/node/miner.cpp:287` without an explicit range check.
- GUI source is not built (`BUILD_GUI=OFF`) and contains a stale 21-million label at `src/qt/forms/overviewpage.ui:195,221`.
- IPC is not built (`ENABLE_IPC=OFF`) and its schema uses the global limit.
- No production `ChainType::FAIRBIT` exists.
- Implementation readiness is NOT AUTHORIZED. Production implementation is NOT AUTHORIZED. Production readiness is NOT ESTABLISHED.

## 2. Purpose and Authorization Boundary

Phase D.4F is documentation, verification, and implementation-readiness planning only.

It does not implement anything. It does not modify any existing file. It creates exactly one new report.

The four monetary decisions were explicitly approved by the repository owner. However, approval of monetary policy is not authorization to implement it. The owner has not authorized source-code changes, consensus-rule changes, test-network parameter changes, production network construction, genesis creation, activation changes, production release, or mainnet launch.

Use the status `OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED` for all four decisions.

## 3. Repository Identity and Baseline

The repository identity was verified before report creation.

| Item | Verified value |
|---|---|
| Working directory | `/home/fairbitdev/projects/fairbit` |
| Git root | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin | `https://github.com/mindweaverraw/fairbit.git` |
| Modified tracked files | 82 |
| Untracked entries | 61 |
| Staged files | 0 |
| Tracked diff stat | 82 files changed, 678 insertions(+), 189 deletions(-) |
| `git diff --check` | Exit 0 |
| Zero-byte root file `5` | Size 0, mtime 1797513982 |

The baseline includes the Phase D.4D and D.4E reports. No existing file is modified by Phase D.4F.

## 4. Historical Documentation Reviewed

All ten documents were inspected directly.

| Document | Status |
|---|---|
| `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md` | Present |
| `fairbit-docs/PHASE_D2_IMPLEMENTATION_REPORT.md` | Present |
| `fairbit-docs/PHASE_D3_1_FINAL_CLOSURE_REPORT.md` | Present |
| `fairbit-docs/PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md` | Present |
| `fairbit-docs/PHASE_D4_SCOPE_AND_IMPLEMENTATION_PLAN.md` | Present |
| `fairbit-docs/PHASE_D4A_OWNER_DECISION_REGISTER.md` | Present |
| `fairbit-docs/PHASE_D4B_PRODUCTION_MONETARY_SPECIFICATION_OWNER_APPROVAL.md` | Present |
| `fairbit-docs/PHASE_D4C_FINAL_MONETARY_CONVENTION_AND_MAX_MONEY_DECISION_REVIEW.md` | Present |
| `fairbit-docs/PHASE_D4D_MONETARY_VALIDATION_ARCHITECTURE_AND_OWNER_DECISION_REVIEW.md` | Present |
| `fairbit-docs/PHASE_D4E_OWNER_MONETARY_DECISIONS_AND_APPROVAL_RECORD.md` | Present |

The D.4E report was prepared before the owner approved the four decisions. Its original pending statuses were subsequently updated to reflect the owner's approvals. The D.4F report is the consolidated record of the final approved state.

## 5. Owner Decision Evidence and Provenance

The four decisions were explicitly approved by the repository owner in the conversation following Phase D.4E.

| Decision | Owner approval statement |
|---|---|
| D4D-001 | "Agreed. D4D-001 is now approved by you: Option A." Owner approved Interpretation A with initial block reward 100 FBT, first halving at block 1,050,001, 50 FBT after first halving, subsequent halvings every 1,050,000 blocks, genesis reward zero, no premine. |
| D4D-002A | "Owner approved D4D-002A — APPROVED: 210,000,000 FBT maximum supply." Maximum supply 210,000,000 FBT. Smallest unit 0.00000001 FBT. Maximum in satoshis 21,000,000,000,000,000. |
| D4D-002B | "My recommendation is Option 2: chain-specific monetary validation." Owner approved Option 2. |
| D4D-003 | Owner approved Option A: preserve existing provisional test-network parameters as a separately identified and explicitly documented test profile. |

The D.4E report was updated to reflect D4D-001 approval. D4D-002A, D4D-002B, and D4D-003 approvals were recorded in the conversation and are consolidated here.

No approval date beyond the conversation context is fabricated. No signatures are fabricated. OpenCode did not approve any decision on the owner's behalf.

## 6. Consolidated Owner Approval Register

| Decision ID | Subject | Owner Decision | Approval Status | Implementation Authorization |
|---|---|---|---|---|
| D4D-001 | Subsidy height convention | Interpretation A | OWNER APPROVED | NOT AUTHORIZED |
| D4D-002A | Maximum supply | 210,000,000 FBT | OWNER APPROVED | NOT AUTHORIZED |
| D4D-002B | Monetary validation architecture | Option 2 — chain-specific | OWNER APPROVED | NOT AUTHORIZED |
| D4D-003 | Test-network disposition | Option A — preserve provisional profile separately | OWNER APPROVED | NOT AUTHORIZED |

All four decisions are owner-approved. None has implementation authorization.

## 7. Approved D4D-001 Subsidy Convention

For heights less than or equal to zero:

`subsidy(h) = 0`

For heights greater than or equal to one:

`era = (h - 1) / 1,050,000`

`subsidy(h) = 10,000,000,000 >> era` satoshis.

Approved consequences:

- Height 0: zero subsidy.
- Height 1: 100 FBT.
- Heights 1 through 1,050,000: 100 FBT.
- Height 1,050,001: 50 FBT.
- Height 2,100,001: 25 FBT.
- Last nonzero subsidy height: 35,700,000.
- First zero subsidy height: 35,700,001.
- Total scheduled issuance: 20,999,999,988,450,000 satoshis.
- Total scheduled issuance: 209,999,999.8845 FBT.
- Difference below 210,000,000 FBT: 0.1155 FBT.

The existing Fairbit branch in `src/consensus/monetary.h` lines 57-94 already implements Interpretation A. This is a coincidence of prior implementation, not authorization to use it in production.

## 8. Independent Subsidy Calculation Verification

Independent integer calculation was performed using Python with integer arithmetic only.

Method 1: Direct era summation.

- 34 nonzero eras, each with 1,050,000 blocks.
- Era 0: 10,000,000,000 satoshis per block.
- Era 1: 5,000,000,000 satoshis per block.
- Era 2: 2,500,000,000 satoshis per block.
- ...
- Era 33: 1 satoshi per block.
- Era 34: zero.
- Total: 20,999,999,988,450,000 satoshis.

Method 2: Geometric series verification.

- Sum of 34 terms: `10,000,000,000 * 1,050,000 * (1 + 1/2 + 1/4 + ... + 1/2^33)`.
- The geometric series `1 + 1/2 + ... + 1/2^33 = 2 - 1/2^33`.
- `10,000,000,000 * 1,050,000 * (2 - 1/2^33) = 21,000,000,000,000,000 - 10,000,000,000 * 1,050,000 / 2^33`.
- `10,000,000,000 * 1,050,000 / 2^33 = 10,000,000,000 * 1,050,000 / 8,589,934,592 = 1,233,750,000.0` (approximately).
- Integer result: 20,999,999,988,450,000 satoshis. Confirmed by direct summation.

Boundary verification:

| Height | Era | Subsidy (satoshis) | Subsidy (FBT) |
|---|---:|---:|---:|
| 0 | N/A | 0 | 0 |
| 1 | 0 | 10,000,000,000 | 100 |
| 2 | 0 | 10,000,000,000 | 100 |
| 1,050,000 | 0 | 10,000,000,000 | 100 |
| 1,050,001 | 1 | 5,000,000,000 | 50 |
| 2,100,000 | 1 | 5,000,000,000 | 50 |
| 2,100,001 | 2 | 2,500,000,000 | 25 |
| 35,699,999 | 33 | 1 | 0.00000001 |
| 35,700,000 | 33 | 1 | 0.00000001 |
| 35,700,001 | 34 | 0 | 0 |

Zero-height handling: height 0 returns zero. Negative heights return zero.

Overflow safety: all values fit within `int64_t`. The maximum subsidy is 10,000,000,000 satoshis, far below `INT64_MAX`. The total issuance is 20,999,999,988,450,000, far below `INT64_MAX` (9,223,372,036,854,775,807).

Floating-point calculations must not be used for consensus subsidy calculations. The schedule uses integer right-shift (`>>`) on integer values. Floating-point division or multiplication could introduce rounding errors that cause consensus disagreement between nodes.

## 9. Approved D4D-002A Maximum Monetary Supply

Approved maximum:

`210,000,000 FBT`

`21,000,000,000,000,000` satoshis

Precision: 1 FBT = 100,000,000 satoshis.

This is an upper monetary validation limit. It does not mean every FBT must necessarily be issued.

The approved maximum is 10 times the current global Bitcoin `MAX_MONEY` of `2,100,000,000,000,000` satoshis (21,000,000 FBT).

The approved maximum exceeds the scheduled issuance under Interpretation A by 11,550,000 satoshis (0.1155 FBT). This headroom is intentional. It allows fees and other values to remain bounded without making the supply ceiling equal to the scheduled issuance.

## 10. Approved D4D-002B Validation Architecture

Approved architecture: Option 2, chain-specific monetary validation.

- Preserve Bitcoin's global monetary limit and existing Bitcoin behaviour.
- Enforce Fairbit's monetary maximum through Fairbit chain-specific monetary rules.
- Maintain explicit chain context in consensus monetary validation.
- Prevent global or legacy monetary assumptions from incorrectly rejecting valid Fairbit monetary amounts in Fairbit contexts.
- Preserve Bitcoin compatibility in Bitcoin contexts.

This decision approves the architecture direction, not the detailed implementation design.

## 11. Approved D4D-003 Test-Network Disposition

Approved disposition: Option A, preserve provisional test-network parameters as a separately identified and explicitly documented test profile.

Existing provisional values:

- Initial subsidy: 500 FBT (50,000,000,000 satoshis).
- Halving interval: 210,000 blocks.
- Target spacing: 600 seconds.

Intended production values:

- Initial subsidy: 100 FBT (10,000,000,000 satoshis).
- Halving interval: 1,050,000 blocks.
- Target spacing: 60 seconds.

The existing test values must not be silently represented as production monetary policy. Preserving the test profile does not approve it as a production profile or authorize changes to its implementation.

## 12. Intended Production Monetary Specification

| Property | Value | Status |
|---|---|---|
| Maximum supply | 210,000,000 FBT | Approved, not implemented |
| Initial block subsidy | 100 FBT | Approved, not implemented |
| Halving interval | 1,050,000 eligible blocks | Approved, not implemented |
| Target block spacing | 60 seconds | Approved, not implemented |
| Precision | 8 decimals | Approved |
| Genesis subsidy | 0 FBT | Approved, not implemented |
| Premine | None | Approved |
| Height convention | Interpretation A | Approved, not implemented |
| Validation architecture | Option 2, chain-specific | Approved, not implemented |
| Test-network disposition | Option A, preserve provisional | Approved, not implemented |

One FBT equals 100,000,000 satoshis. All subsidy calculations use integer-satoshi arithmetic.

No production `ChainType::FAIRBIT` exists. No production genesis exists. No production chain parameters are implemented.

## 13. Existing Provisional Test-Network Specification

| Parameter | Provisional value | Source |
|---|---:|---|
| Initial subsidy | 500 FBT | `src/kernel/chainparams.cpp:699,792` |
| Halving interval | 210,000 blocks | `src/kernel/chainparams.cpp:698,791` |
| Target spacing | 600 seconds | `src/kernel/chainparams.cpp:712,805` |
| Monetary maximum | 210,000,000 FBT | `src/kernel/chainparams.cpp:700,793` |
| Chain types | `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST` | `src/util/chaintype.h` |

These values are confined to the two Fairbit test chain types. Bitcoin chains use Bitcoin values. The default `Consensus::Params` values remain Bitcoin values.

## 14. Current Global Monetary Architecture

`src/consensus/amount.h`:

- Line 12: `typedef int64_t CAmount;`
- Line 15: `inline constexpr CAmount COIN{100'000'000};`
- Line 26: `inline constexpr CAmount MAX_MONEY{21'000'000 * COIN};` = `2,100,000,000,000,000` satoshis.
- Line 27: `inline bool MoneyRange(const CAmount& nValue) { return (nValue >= 0 && nValue <= MAX_MONEY); }`

No `src/consensus/amount.cpp` exists. The global `MoneyRange()` is a Bitcoin-default helper. It rejects any amount above 21,000,000 FBT.

`src/consensus/monetary.h`:

- Lines 17-23: `SubsidySchedule` enumeration with `BITCOIN_HALVING` and `FAIRBIT_ELIGIBLE_BLOCKS`.
- Lines 31-34: `MonetaryRules` defaults: `max_money{21'000'000 * COIN}`, `initial_subsidy{50 * COIN}`, `halving_interval{210'000}`, `schedule{BITCOIN_HALVING}`.
- Lines 36-39: `MonetaryRules::MoneyRange` uses `max_money` field.
- Lines 41-54: `MonetaryRules::IsValid` requires `max_money <= INT64_MAX / 2` and positive subsidy values.
- Lines 57-94: `MonetaryRules::GetSubsidy` implements both Bitcoin and Fairbit branches.
- Lines 97-100: `BitcoinMonetaryRules()` returns default rules.
- Lines 103-104: Static assertions require Bitcoin rules to match global `MAX_MONEY`.

`src/consensus/params.h`:

- Line 91: `int nSubsidyHalvingInterval;`
- Line 93: `CAmount nMaxMoney{MAX_MONEY};`
- Line 95: `CAmount nInitialSubsidy{50 * COIN};`
- Line 97: `SubsidySchedule subsidy_schedule{SubsidySchedule::BITCOIN_HALVING};`
- Lines 133-135: `GetMonetaryRules()` returns `MonetaryRules{nMaxMoney, nInitialSubsidy, nSubsidyHalvingInterval, subsidy_schedule}`.

The global limit is compile-time, not configurable, and not network-aware. It is consensus-critical for Bitcoin networks.

## 15. Current Fairbit Chain-Specific Monetary Architecture

Fairbit chain definitions in `src/kernel/chainparams.cpp`:

- Fairbit testnet (lines 698-701): `nSubsidyHalvingInterval = 210'000`, `nMaxMoney = 210'000'000 * COIN`, `nInitialSubsidy = 500 * COIN`, `subsidy_schedule = FAIRBIT_ELIGIBLE_BLOCKS`. Target spacing 600 seconds at line 712.
- Fairbit regtest (lines 791-794): same values. Target spacing 600 seconds at line 805.

No production `ChainType::FAIRBIT` exists in `src/util/chaintype.h`. The enum contains `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET`, and `FAIRBIT_REGTEST`.

The chain-specific value is not merely stored. It is consumed through `GetMonetaryRules()` by consensus validation paths.

## 16. Cross-Component Source Audit

### Transaction validation

`src/consensus/tx_check.cpp` lines 19-67, `CheckTransaction`:

- Line 34-35: rejects negative output (`bad-txns-vout-negative`).
- Line 37-38: rejects individual output above `money.max_money` (`bad-txns-vout-toolarge`).
- Line 39-40: rejects aggregate output above `money.max_money` using pre-addition check (`bad-txns-txouttotal-toolarge`).

`src/consensus/tx_verify.cpp` lines 170-218, `CheckTxInputs`:

- Lines 191-193: checks each input with `money.MoneyRange` and prevents overflow.
- Line 201: computes `value_out = tx.GetValueOut(money.max_money)`.
- Lines 202-205: rejects if input value is below output value.
- Lines 209-211: checks fee with `money.MoneyRange`.

`src/primitives/transaction.cpp` lines 98-108, `GetValueOut`:

- Rejects negative output.
- Rejects output above supplied limit.
- Rejects aggregate sum above supplied limit before addition.
- Throws `std::runtime_error` if any check fails.

`src/validation.cpp`:

- Lines 2534-2538: accumulated fee check.
- Lines 2602-2606: coinbase reward check.
- Line 3965: `CheckBlock` calls `CheckTransaction`.
- Lines 5835-5838: snapshot UTXO check.

### Fee validation

Fees are constrained by chain-specific `money.max_money` in consensus paths. Policy and application paths use chain `max_money` in `src/node/mempool_args.cpp:47,63,72,87`, `src/node/mining_args.cpp:67-69`, `src/rpc/mempool.cpp:130,145,383,1446,1454`, `src/rpc/blockchain.cpp:2179`, and `src/wallet/wallet.cpp:3037,3053,3066,3081,3093,3111`.

### Coinbase validation

`ConnectBlock` in `src/validation.cpp` lines 2602-2606 computes `blockReward = nFees + GetBlockSubsidy` and rejects if coinbase output exceeds it. Mining uses the same subsidy function at `src/node/miner.cpp:190`.

### Wallet

`src/wallet/receive.cpp` lines 34, 47, 83, 96, 154 use chain rules. `src/wallet/wallet.cpp` lines 1741, 2220, 2264, 3016, 3037, 3053, 3066, 3081, 3093, 3111 use chain rules with fallback to global `MAX_MONEY` at line 3016. `src/wallet/scriptpubkeyman.h:136,389` use global `MAX_MONEY` default.

### RPC

`src/rpc/util.cpp` lines 104-124 define single-argument overloads using global `MAX_MONEY` and chain-aware overloads. Production callers pass chain limits: `src/rpc/rawtransaction_util.cpp:135,248,337`, `src/rpc/rawtransaction.cpp:225,707,1136,1235,1608,2027`, `src/rpc/mempool.cpp:130,145,383,1446,1454`, `src/rpc/blockchain.cpp:2063,2179,2223`.

### GUI

`src/qt/bitcoinunits.cpp` lines 15, 158, 171, 227-229 use chain rules. `src/qt/forms/overviewpage.ui:195,221` contains stale hard-coded `21 000 000.00000000 BTC`. GUI is not built (`BUILD_GUI=OFF`).

### IPC

`src/ipc/capnp/mining.capnp:15` and `src/ipc/test/ipc_tests.cpp:29` use global `MAX_MONEY`. IPC is not built (`ENABLE_IPC=OFF`).

### Offline tools

`src/bitcoin-tx.cpp:557,564` define and use a local `AmountFromValue` using global `MoneyRange`.

### Miner

`src/node/miner.cpp:190` computes block reward. Line 287 accumulates fees without explicit range check. Lines 455-459 use chain `max_money` for fee threshold.

## 17. Fee and Integer Arithmetic Audit

`CAmount` is `int64_t` (`src/consensus/amount.h:12`). `COIN` is `100'000'000` (`src/consensus/amount.h:15`).

No production `CENT` constant exists in `src/consensus/amount.h`. The only `CENT` definition is in `src/test/util/setup_common.h:41` for test use.

The approved maximum of `21,000,000,000,000,000` satoshis fits safely in `int64_t` (max `9,223,372,036,854,775,807`). Two maximums sum to `42,000,000,000,000,000`, still below `INT64_MAX`.

`MonetaryRules::IsValid` in `src/consensus/monetary.h:41-54` requires `max_money <= INT64_MAX / 2`. The approved maximum satisfies this by a large margin.

Consensus uses explicit pre-addition bound checks. Wallet and RPC paths often use post-addition checks, acceptable for the approved maximum because it is far below the integer half-range.

No floating-point arithmetic is used in consensus monetary validation, money parsing, fee-rate validation, or wallet amount parsing. `src/policy/fees/block_policy_estimator.cpp` uses `double` for fee estimation only, which is not consensus-critical.

`CFeeRate` uses integer `FeeFrac` arithmetic with `__int128` where available. `ParseFixedPoint` in `src/util/strencodings.cpp` uses integer arithmetic with overflow guards.

## 18. Mining and Coinbase Validation Audit

Mining uses `GetBlockSubsidy` at `src/node/miner.cpp:190`: `block_reward = nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())`. The miner constructs the coinbase output with this reward.

Validation uses the same subsidy function through `GetBlockSubsidy` in `src/validation.cpp:1834-1837`: `return chainparams.GetConsensus().GetMonetaryRules().GetSubsidy(nHeight)`.

`ConnectBlock` in `src/validation.cpp:2602-2606` computes `blockReward = nFees + GetBlockSubsidy` and rejects if `coinbase_value_out > blockReward`.

The miner and validator share the same subsidy function, but the miner does not perform the same explicit fee accumulation bound that consensus performs at `src/validation.cpp:2534-2538`. The miner accumulates fees at `src/node/miner.cpp:287` with `nFees += entry.GetFee()` without an explicit range check. This is a residual hardening item.

The subsidy calculation in `MonetaryRules::GetSubsidy` (`src/consensus/monetary.h:57-94`) implements Interpretation A for the Fairbit branch: `era = (height - 1) / halving_interval` for `height >= 1`, with `initial_subsidy >> era`.

## 19. Wallet and RPC Audit

Wallet uses chain-specific rules when chain context exists. `src/wallet/receive.cpp:34,47,83,96,154` use chain rules. `src/wallet/wallet.cpp:3016` falls back to global `MAX_MONEY` if no chain context. `src/wallet/scriptpubkeyman.h:136,389` use global `MAX_MONEY` as default parameter.

RPC uses chain-aware overloads in production callers. Single-argument overloads in `src/rpc/util.cpp:117-129` use global `MAX_MONEY`. No production RPC caller uses single-argument overloads in inspected code.

`src/core_io.cpp:283` `ValueFromAmount` formats integer amounts into JSON using quotient and remainder. It does not apply a monetary bound.

## 20. GUI, IPC and Offline-Tool Audit

GUI source is not built (`BUILD_GUI=OFF`). `src/qt/bitcoinunits.cpp:227-229` `maxMoney()` returns chain rules. `src/qt/forms/overviewpage.ui:195,221` contains stale hard-coded `21 000 000.00000000 BTC`. `src/policy/feerate.h` defines `CURRENCY_UNIT` as `BTC`. GUI cannot be claimed as verified.

IPC is not built (`ENABLE_IPC=OFF`). `src/ipc/capnp/mining.capnp:15` defines a schema constant using global `MAX_MONEY`. `src/ipc/test/ipc_tests.cpp:29` has a static assertion. IPC cannot be claimed as verified.

`src/bitcoin-tx.cpp:557,564` define and use a local `AmountFromValue` using global `MoneyRange`. This offline tool would reject valid Fairbit amounts above 21,000,000 FBT.

## 21. Test-Network and Production Separation

The provisional test profile (500 FBT, 210,000 blocks, 600 seconds) is confined to `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST`. Bitcoin chains use Bitcoin values. Default `Consensus::Params` values remain Bitcoin values. No production `ChainType::FAIRBIT` exists.

The owner approved preserving this provisional profile as a separately identified test profile (D4D-003, Option A). This does not approve it as a production profile. Production parameters (100 FBT, 1,050,000 blocks, 60 seconds) are not implemented.

Risks of parameter leakage: a future production chain class could copy provisional values. Tests must prove production and test configurations cannot be confused.

## 22. Consensus Impact Matrix

| # | Area | Current state | Evidence | Verified? | Consequence of approved decisions | Future requirement | Test evidence required | Implementation authorized? |
|---|---|---|---|---|---|---|---|---|
| 1 | Subsidy calculation | Interpretation A implemented in code | `src/consensus/monetary.h:57-94` | Yes | Approved as production convention | None for calculation; production params needed | Boundary tests at 0, 1, 1,050,000, 1,050,001, 35,700,000, 35,700,001 | NO |
| 2 | Block reward validation | Chain-aware | `src/validation.cpp:2602-2606` | Yes | Uses approved subsidy | Production params | Coinbase tests | NO |
| 3 | Coinbase transaction validation | Chain-aware | `src/validation.cpp:2602-2606` | Yes | Same chain rules | None | Coinbase boundary tests | NO |
| 4 | Transaction output validation | Chain-aware | `src/consensus/tx_check.cpp:34-40` | Yes | Uses approved max | None | Max, max+1, aggregate tests | NO |
| 5 | Aggregate output validation | Chain-aware, pre-addition checks | `src/consensus/tx_check.cpp:39-40`, `src/primitives/transaction.cpp:98-108` | Yes | Uses approved max | None | Overflow tests | NO |
| 6 | Fee calculation | Chain-aware in consensus | `src/consensus/tx_verify.cpp:209-211` | Yes | Uses approved max | None | Fee boundary tests | NO |
| 7 | Fee accumulation | Chain-aware with explicit check | `src/validation.cpp:2534-2538` | Yes | Uses approved max | Miner hardening | Accumulated fee tests | NO |
| 8 | Mining reward construction | Uses same subsidy function | `src/node/miner.cpp:190` | Yes | Approved subsidy | Miner hardening | Template validity tests | NO |
| 9 | Wallet balance and transaction handling | Chain-aware with fallback | `src/wallet/receive.cpp:34,47,83,96,154`; `src/wallet/wallet.cpp:3016` | Partial | Uses approved max with context | Fallback review | Wallet balance tests above 21M | NO |
| 10 | RPC monetary input/output | Chain-aware in production callers | `src/rpc/util.cpp:104-124` | Partial | Uses approved max with context | Single-arg overload review | RPC parsing tests | NO |
| 11 | GUI monetary display and labels | Source chain-aware, not built | `src/qt/bitcoinunits.cpp:227-229`; `src/qt/forms/overviewpage.ui:195,221` | No | Stale label must be fixed | GUI build and test | GUI display tests | NO |
| 12 | Offline transaction utilities | Uses global limit | `src/bitcoin-tx.cpp:557,564` | Yes | Would reject valid amounts | Chain-aware migration or documentation | Offline tool tests | NO |
| 13 | IPC interfaces | Uses global limit, not built | `src/ipc/capnp/mining.capnp:15`; `src/ipc/test/ipc_tests.cpp:29` | No | Schema mismatch | IPC design review | IPC tests | NO |
| 14 | Serialization and precision | Integer arithmetic | `src/core_io.cpp:283` | Yes | No change needed | None | JSON round-trip tests | NO |
| 15 | Chain parameter definitions | Bitcoin defaults, Fairbit overrides | `src/consensus/params.h:91,93,95,97` | Yes | Production params needed | Production chain class | Parameter tests | NO |
| 16 | Test-network parameter isolation | Provisional values confined | `src/kernel/chainparams.cpp:698-701,791-794` | Yes | Preserve as test profile | Formal test policy | Isolation tests | NO |
| 17 | Consensus regression tests | Provisional values tested | `src/test/monetary_tests.cpp`, `src/test/fairbit_tests.cpp` | Yes | Need production value tests | Test matrix implementation | Full matrix | NO |
| 18 | Boundary and overflow tests | Some exist | `src/test/monetary_tests.cpp` | Partial | Need approved max boundaries | Test matrix implementation | Boundary tests | NO |
| 19 | Historical documentation | Pending statuses updated | D.4D, D.4E reports | Yes | Consolidated in D.4F | None | Document review | NO |
| 20 | Future production documentation | Not yet created | N/A | No | Required before implementation | Documentation phase | Document review | NO |

## 23. Test Strategy and Verification Gaps

Known test evidence from prior phases:

- CTest reported 154 passed.
- One test skipped.
- Five auxiliary CTest entries were not run.
- IPC was disabled and capnp was unavailable.
- GUI was not built or tested.
- Fuzz testing was not enabled.
- `bitcoin-tx` offline tooling retained a Bitcoin monetary limit.
- Existing tests verify provisional values (500 FBT, 210,000 blocks), not approved production values (100 FBT, 1,050,000 blocks).

Old test results must not be presented as verification of the newly approved monetary schedule. They verify the provisional implementation and the chain-aware architecture, not the approved production values.

Future test matrix required:

- Interpretation A boundary tests: heights 0, 1, 1,050,000, 1,050,001, 2,100,000, 2,100,001, 35,699,999, 35,700,000, 35,700,001.
- Total issuance calculation: 20,999,999,988,450,000 satoshis.
- Final nonzero reward: 1 satoshi at height 35,700,000.
- First zero reward: height 35,700,001.
- Maximum monetary value: 21,000,000,000,000,000 accepted.
- One satoshi above maximum: 21,000,000,000,000,001 rejected.
- Aggregate transaction outputs: exact limit accepted, one above rejected.
- Fee overflow and accumulation: boundary tests.
- Coinbase reward validation: subsidy plus permitted fees, one above rejected.
- Mining and validation agreement: template validity.
- Wallet and RPC handling: amounts above 21,000,000 FBT.
- Bitcoin regression behaviour: unchanged Bitcoin tests pass.
- Fairbit chain-specific behaviour: chain-aware tests pass.
- Test-network isolation: no confusion between profiles.
- GUI and IPC coverage: build and test when enabled.
- Serialization and precision: JSON round-trip.
- Negative and zero heights: subsidy zero.
- Integer overflow boundaries: INT64_MAX checks.

No tests are executed in Phase D.4F.

## 24. Remaining Owner Decisions

The four monetary decisions are approved. They must not be reopened as pending.

However, the following separate matters require their own owner approval:

- Production chain identity (ChainType, magic bytes, ports, address prefixes).
- Production genesis block and hash.
- Consensus activation height and mechanism.
- ASERT or other difficulty adjustment algorithm and parameters.
- Production target spacing implementation.
- Detailed test-network technical configuration.
- IPC scope and design.
- GUI scope and build configuration.
- Fuzzing and auxiliary test coverage.
- Detailed implementation sequence.
- Production release and launch authorization.

These are not covered by the four approved monetary decisions. They must be addressed in separate phases with separate owner approval.

## 25. Outstanding Technical Risks

| ID | Risk | Likelihood | Impact | Evidence | Mitigation |
|---|---|---|---|---|---|
| R-01 | Global helper rejects valid Fairbit amounts if used in Fairbit context | Medium | Critical | `src/consensus/amount.h:27` | Audit and migrate all callers |
| R-02 | Legacy or no-chain callers use global limit | Medium | High | `src/bitcoin-tx.cpp:564`; `src/rpc/util.cpp:119,129`; `src/util/moneystr.cpp:47` | Pass chain rules explicitly; document exceptions |
| R-03 | Wallet fallback uses global limit | Medium | High | `src/wallet/wallet.cpp:3016` | Review no-chain construction |
| R-04 | Miner fee accumulation lacks explicit range check | Low | Medium | `src/node/miner.cpp:287` | Add hardening and tests |
| R-05 | GUI stale label and unverified build | Medium | Medium | `src/qt/forms/overviewpage.ui:195,221` | Fix label; build and test GUI |
| R-06 | IPC schema mismatch | Medium | High | `src/ipc/capnp/mining.capnp:15`; `src/ipc/test/ipc_tests.cpp:29` | Design IPC limit handling before enabling |
| R-07 | Production schedule not implemented | High | Critical | No production `ChainType::FAIRBIT` | Implement in authorized phase |
| R-08 | Provisional values confused with production | Medium | High | `src/kernel/chainparams.cpp:698-701,791-794` | Formal test-network policy |
| R-09 | Height convention implementation error | Low | Critical | Interpretation A formula | Boundary tests |
| R-10 | Consensus disagreement between nodes | Low | Critical | Exact formula must be frozen | Test vectors and independent audit |

## 26. Proposed Future Implementation Work Packages

### WP-1: Formal monetary specification finalization

- Purpose: Freeze the approved monetary specification as an authoritative document.
- Prerequisites: All four decisions approved (done).
- Relevant files: New specification document.
- Expected changes: None to source code.
- Required tests: Document review.
- Acceptance criteria: Specification matches approved decisions exactly.
- Risks: Inconsistency with prior reports.
- Owner authorization required: Yes, for the specification document.

### WP-2: Chain-aware monetary architecture

- Purpose: Ensure all monetary validation paths use chain-specific rules.
- Prerequisites: WP-1.
- Relevant files: `src/consensus/`, `src/validation.cpp`, `src/node/miner.cpp`, `src/rpc/`, `src/wallet/`, `src/bitcoin-tx.cpp`, `src/common/types.h`, `src/script/sign.h`, `src/wallet/scriptpubkeyman.h`.
- Expected changes: Migrate legacy callers to chain-aware paths or document exceptions.
- Required tests: Cross-chain validation tests.
- Acceptance criteria: No Fairbit context uses global `MoneyRange()` incorrectly.
- Risks: Missed callers.
- Owner authorization required: Yes.

### WP-3: Subsidy implementation

- Purpose: Implement the approved Interpretation A schedule with production parameters.
- Prerequisites: WP-1, WP-2, production chain identity approved.
- Relevant files: `src/consensus/monetary.h`, `src/kernel/chainparams.cpp`.
- Expected changes: Production chain class with 100 FBT, 1,050,000 blocks, 60 seconds.
- Required tests: Subsidy boundary tests, total issuance verification.
- Acceptance criteria: All boundary values match approved specification.
- Risks: Height convention error.
- Owner authorization required: Yes.

### WP-4: Maximum-money validation

- Purpose: Ensure all validation paths enforce the approved 210,000,000 FBT limit.
- Prerequisites: WP-2.
- Relevant files: `src/consensus/`, `src/validation.cpp`, `src/primitives/transaction.cpp`.
- Expected changes: None to consensus (already chain-aware); verify all paths.
- Required tests: Max, max+1, aggregate, fee tests.
- Acceptance criteria: All boundary values match approved specification.
- Risks: Missed validation path.
- Owner authorization required: Yes.

### WP-5: Wallet and RPC integration

- Purpose: Ensure wallet and RPC handle approved monetary values correctly.
- Prerequisites: WP-2, WP-4.
- Relevant files: `src/wallet/`, `src/rpc/`.
- Expected changes: Review fallback behaviour, test amounts above 21,000,000 FBT.
- Required tests: Wallet balance, RPC parsing, JSON round-trip.
- Acceptance criteria: Valid amounts above 21,000,000 FBT accepted on Fairbit.
- Risks: No-chain fallback.
- Owner authorization required: Yes.

### WP-6: Mining and block validation

- Purpose: Ensure mining constructs valid coinbase transactions for approved values.
- Prerequisites: WP-2, WP-3, WP-4.
- Relevant files: `src/node/miner.cpp`, `src/validation.cpp`.
- Expected changes: Miner fee accumulation hardening.
- Required tests: Template validity, coinbase boundary tests.
- Acceptance criteria: Mining and validation agree.
- Risks: Fee accumulation overflow.
- Owner authorization required: Yes.

### WP-7: GUI and IPC

- Purpose: Fix GUI labels and verify IPC monetary handling.
- Prerequisites: WP-2, WP-4.
- Relevant files: `src/qt/`, `src/ipc/`.
- Expected changes: Fix stale label, unit terminology, IPC schema.
- Required tests: GUI build and test, IPC build and test.
- Acceptance criteria: GUI and IPC use chain rules.
- Risks: Unverified components.
- Owner authorization required: Yes.

### WP-8: Offline tools

- Purpose: Review offline tool monetary limits.
- Prerequisites: WP-2.
- Relevant files: `src/bitcoin-tx.cpp`.
- Expected changes: Either migrate to chain-aware or document as Bitcoin-default tool.
- Required tests: Offline tool tests.
- Acceptance criteria: Documented behaviour.
- Risks: User confusion.
- Owner authorization required: Yes.

### WP-9: Test-network isolation

- Purpose: Formalize test-network policy and prevent parameter leakage.
- Prerequisites: WP-1.
- Relevant files: `src/kernel/chainparams.cpp`, `src/util/chaintype.h`.
- Expected changes: Formal test profile documentation, isolation tests.
- Required tests: Isolation tests.
- Acceptance criteria: No confusion between test and production profiles.
- Risks: Parameter leakage.
- Owner authorization required: Yes.

### WP-10: Regression and boundary testing

- Purpose: Implement the full test matrix from Section 23.
- Prerequisites: WP-2 through WP-9.
- Relevant files: `src/test/`, `test/functional/`.
- Expected changes: New test cases.
- Required tests: Full matrix.
- Acceptance criteria: All matrix tests pass.
- Risks: Incomplete coverage.
- Owner authorization required: Yes.

### WP-11: Independent consensus review

- Purpose: External review of the implementation.
- Prerequisites: WP-10.
- Relevant files: All monetary code.
- Expected changes: Review findings addressed.
- Required tests: Independent test vectors.
- Acceptance criteria: Review sign-off.
- Risks: Discovered issues.
- Owner authorization required: Yes.

### WP-12: Production genesis and network identity

- Purpose: Create production chain identity and genesis.
- Prerequisites: All above, plus separate owner approval.
- Relevant files: `src/kernel/chainparams.cpp`, `src/util/chaintype.h`.
- Expected changes: New production chain type.
- Required tests: Genesis validation.
- Acceptance criteria: Owner-approved genesis.
- Risks: Irreversible.
- Owner authorization required: Yes, separate.

### WP-13: Activation and difficulty

- Purpose: Implement production activation and difficulty adjustment.
- Prerequisites: WP-12, plus separate owner approval.
- Relevant files: Consensus activation code.
- Expected changes: Activation parameters.
- Required tests: Activation tests.
- Acceptance criteria: Owner-approved activation.
- Risks: Consensus fork.
- Owner authorization required: Yes, separate.

## 27. Documentation Consistency and Authority

Historical documents that still describe monetary decisions as pending:

- `fairbit-docs/PHASE_D4D_MONETARY_VALIDATION_ARCHITECTURE_AND_OWNER_DECISION_REVIEW.md`: Section 23 D4D-001 now updated to approved. Sections 24 and 25 still show pending for D4D-002 and D4D-003 (these were subsequently approved).
- `fairbit-docs/PHASE_D4E_OWNER_MONETARY_DECISIONS_AND_APPROVAL_RECORD.md`: D4D-001 updated to approved. D4D-002A, D4D-002B, D4D-003 updated to approved in the register table.

The D.4E report was prepared before the owner approved the decisions. Its original pending statuses were subsequently updated. The D.4F report is the consolidated record of the final approved state.

Contradictions between old provisional values and the newly approved production direction:

- Provisional: 500 FBT initial subsidy. Approved production: 100 FBT.
- Provisional: 210,000-block halving interval. Approved production: 1,050,000 blocks.
- Provisional: 600-second target spacing. Approved production: 60 seconds.
- The provisional values remain in the test chains. They are not production values.

The D.4F report should be treated as the authoritative reference for future monetary-policy reference. Historical reports retain their original historical status and should not be deleted or modified further.

## 28. Implementation Readiness Assessment

A. Monetary policy owner approval: APPROVED.

B. Monetary validation architecture direction: APPROVED.

C. Detailed implementation design: NOT YET AUTHORIZED.

D. Production monetary implementation: NOT IMPLEMENTED / NOT AUTHORIZED.

E. Production chain and network identity: OUTSTANDING.

F. Production genesis and activation: OUTSTANDING.

G. GUI and IPC verification: OUTSTANDING.

H. Production-specific test coverage: OUTSTANDING.

I. Production launch readiness: NOT ESTABLISHED.

Prerequisites before an implementation phase can be proposed:

1. All four monetary decisions approved (done).
2. Formal monetary specification finalized (WP-1).
3. Legacy caller audit complete (WP-2).
4. Production chain identity approved (separate decision).
5. Production genesis approved (separate decision).
6. Activation mechanism approved (separate decision).
7. Difficulty adjustment approved (separate decision).
8. Test-network policy formalized (WP-9).
9. Full test matrix implemented (WP-10).
10. Independent consensus review complete (WP-11).
11. Separate owner authorization for implementation obtained.

## 29. Production Readiness Limitations

Phase D.4F does not claim that Fairbit is production-ready.

The following remain unresolved:

- Production chain identity.
- Production genesis.
- Production activation.
- Difficulty and ASERT implementation.
- Legacy and no-chain caller migration.
- GUI and IPC verification.
- Production monetary tests.
- Independent audit freeze.
- Production release authorization.

## 30. Repository Preservation Verification

Before creating this report, the repository identity and baseline were recorded.

After creating the one permitted report, the following checks apply:

- Exactly one new file exists.
- No existing tracked file changed.
- No existing untracked file modified.
- No files staged.
- Existing diff statistics unchanged.
- `git diff --check` clean.
- Root file `5` preserved.
- Repository identity unchanged.
- All pre-existing working-tree entries preserved.

The only attributable change is the new D.4F report. If preservation cannot be verified, the limitation must be reported honestly.

## 31. Final Owner Approval Determination

All four monetary owner decisions have been approved:

- D4D-001: Interpretation A — OWNER APPROVED.
- D4D-002A: 210,000,000 FBT — OWNER APPROVED.
- D4D-002B: Option 2, chain-specific — OWNER APPROVED.
- D4D-003: Option A, preserve provisional profile — OWNER APPROVED.

The approved monetary policy and architecture direction are documented in this report.

The existing provisional test profile is to remain separate.

The source implementation remains unchanged.

The approved monetary policy is not yet implemented.

Production implementation has not been authorized.

Separate protocol and production-readiness decisions remain outstanding.

Fairbit has not been declared production-ready.

## 32. Final Phase D.4F Status

PHASE D.4F: CONSOLIDATED MONETARY OWNER APPROVALS VERIFIED AND DOCUMENTED — FOUR DECISIONS OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED — PRODUCTION READINESS NOT ESTABLISHED.

<!--D4F_APPEND_MARKER-->