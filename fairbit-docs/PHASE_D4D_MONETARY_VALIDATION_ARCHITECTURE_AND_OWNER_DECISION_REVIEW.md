# FAIRBIT — PHASE D.4D: MONETARY VALIDATION ARCHITECTURE AND OWNER DECISION REVIEW

**Status:** Documentation, architecture-audit and owner-decision-preparation only. No production implementation is authorized.
**Date:** 2026-12-18.
**Repository:** `/home/fairbitdev/projects/fairbit`
**Branch:** `fairbit`
**HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Origin:** `https://github.com/mindweaverraw/fairbit.git`

## 1. Executive Summary

Phase D.4D is complete as a documentation and architecture audit. It does not change source code, tests, build configuration, chain parameters, historical reports, approval records, or existing untracked files. It creates exactly one new report file.

Key findings:

- The global constant `MAX_MONEY` in `src/consensus/amount.h:26` is `21'000'000 * COIN`, equal to `2,100,000,000,000,000` satoshis. The global helper `MoneyRange()` in `src/consensus/amount.h:27` rejects any amount above that value.
- The provisional Fairbit chain-specific maximum is `nMaxMoney = 210'000'000 * COIN`, equal to `21,000,000,000,000,000` satoshis. It is present in `src/kernel/chainparams.cpp` at the Fairbit testnet and Fairbit regtest chain definitions.
- Fairbit consensus validation does not use the global `MoneyRange()` helper. It uses `Consensus::MonetaryRules` from the active chain through `Consensus::Params::GetMonetaryRules()` in `src/consensus/params.h:133-135`.
- The inspected consensus paths use the chain-specific limit: `src/consensus/tx_check.cpp` lines 37-40, `src/consensus/tx_verify.cpp` lines 191-211, `src/primitives/transaction.cpp` lines 98-108, and `src/validation.cpp` lines 2534-2606.
- The current Fairbit implementation can accept a valid transaction of 22,000,000 FBT where Bitcoin rejects it. Existing tests in `src/test/kernel/test_kernel.cpp` and `src/test/monetary_tests.cpp` demonstrate this network-aware behaviour.
- The global constant still matters. It is the Bitcoin default, and it still controls legacy or no-chain paths such as `src/bitcoin-tx.cpp:564`, the default overloads in `src/rpc/util.cpp:119,129`, `src/util/moneystr.cpp:47`, the signing defaults in `src/script/sign.h:66-67,134`, `src/common/types.h:57`, the wallet fallback in `src/wallet/wallet.cpp:3016`, and the IPC schema assertion in `src/ipc/test/ipc_tests.cpp:29`.
- The global value must not be changed to 210 million FBT. That change would alter Bitcoin behaviour and would not correctly implement network isolation.
- The recommended architecture is Option 2, a chain-specific monetary limit. The existing architecture already follows this pattern for consensus validation. Remaining work is to close legacy, IPC, GUI, and test gaps after the owner decisions are approved.
- Three owner decisions remain pending: D4D-001, D4D-002 and D4D-003.
- Implementation readiness is BLOCKED. The architecture is not authorized for implementation because the owner decisions, production chain parameters, production tests, and independent audit freeze are not complete.
- No source, test, build, chain, report, approval, or existing untracked file was modified. Only this new report file is added.

## 2. Phase D.4D Scope and Authority

Phase D.4D is a documentation, architecture-audit and decision-preparation phase. It follows Phase D.4A, Phase D.4B, Phase D.4C, Phase D.2, Phase D.3.1 and Phase D.3.1A.

It performs the tasks defined in the mission:

- Task A: global `MAX_MONEY` and `MoneyRange()` forensic audit.
- Task B: complete `MoneyRange` call-graph analysis.
- Task C: transaction output validation.
- Task D: fee validation and arithmetic safety.
- Task E: coinbase and block subsidy validation.
- Task F: chain parameter and network differences.
- Task G: wallet, RPC and GUI audit.
- Task H: Bitcoin-derived assumptions and third-party dependencies.
- Task I: integer precision and overflow audit.
- Task J: `MAX_MONEY` architecture options.
- Task K: provisional test-network disposition.
- Task L: test architecture and coverage gap analysis.
- Task M: proposed consensus and application architecture.
- Task N: owner decision D4D-001.
- Task O: owner decision D4D-002.
- Task P: owner decision D4D-003.
- Task Q: consensus and application risk register.
- Task R: implementation readiness gate.
- Task S: final owner decision sheet.

Authority limits:

- This report does not approve any owner decision.
- This report does not authorize production implementation.
- This report does not modify the D.4A decision register, the Phase C approval record, or the D.4B approval record.
- This report does not create a production chain type, production genesis, ASERT implementation, or test files.
- This report does not run a build or test suite. Historical test results in the source documents are treated as records only.

## 3. Repository Identity and Preservation Baseline

The repository identity was verified before report creation.

| Item | Verified value |
|---|---|
| Working directory | `/home/fairbitdev/projects/fairbit` |
| Git root | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin | `https://github.com/mindweaverraw/fairbit.git` |
| Modified tracked files before D4D | 82 |
| Untracked entries before D4D | 59 |
| Staged files before D4D | 0 |
| Tracked diff stat before D4D | 82 files changed, 678 insertions(+), 189 deletions(-) |
| `git diff --check` before D4D | exit 0 |
| Zero-byte root file `5` | size 0, mtime 1797513982 |
| Build configuration observed | `BUILD_FUZZ_BINARY=OFF`, `BUILD_GUI=OFF`, `BUILD_TESTS=ON`, `CMAKE_BUILD_TYPE=RelWithDebInfo`, `ENABLE_IPC=OFF`, `ENABLE_WALLET=ON` |

All eight authoritative D.4 reports were present before D4D. The baseline snapshots were stored outside the repository in `/tmp/d4d_*_before.txt`. Those files were compared after report creation and then removed.

## 4. Authoritative Source Documents

The following documents were inspected directly. Their statuses are preserved unchanged.

| Document | Role | Status preserved |
|---|---|---|
| `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md` | Monetary policy owner approval | No change |
| `fairbit-docs/PHASE_D4_SCOPE_AND_IMPLEMENTATION_PLAN.md` | D.4 scope and implementation plan | No change |
| `fairbit-docs/PHASE_D4A_OWNER_DECISION_REGISTER.md` | Owner decision register | No change |
| `fairbit-docs/PHASE_D4B_PRODUCTION_MONETARY_SPECIFICATION_OWNER_APPROVAL.md` | Owner selected Option A direction | No change |
| `fairbit-docs/PHASE_D4C_FINAL_MONETARY_CONVENTION_AND_MAX_MONEY_DECISION_REVIEW.md` | Prior final decision review | No change |
| `fairbit-docs/PHASE_D2_IMPLEMENTATION_REPORT.md` | Provisional implementation record | No change |
| `fairbit-docs/PHASE_D3_1_FINAL_CLOSURE_REPORT.md` | D.3.1 closure record | No change |
| `fairbit-docs/PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md` | Baseline preservation record | No change |

Key decision history preserved by this report:

- Phase D.4B records that the owner selected Option A as the intended production direction.
- Phase D.4B does not implement Option A.
- Phase D.4C recommends Interpretation A and 210 million FBT, but does not approve either.
- Phase D.4C identifies the global and chain-specific monetary limit mismatch as a technical concern.
- Phase D.4A contains the open decision register. D4D does not rewrite it.

## 5. Established Production Monetary Direction

The intended production monetary direction remains selected but not implemented.

| Property | Intended production direction | Status |
|---|---|---|
| Maximum intended supply | 210,000,000 FBT | Selected, not implemented |
| Initial block subsidy | 100 FBT | Selected, not implemented |
| Halving interval | 1,050,000 eligible blocks | Selected, not implemented |
| Target block spacing | 60 seconds | Selected, not implemented |
| Precision | 8 decimals | Selected |
| Genesis subsidy | 0 FBT | Selected, not implemented |
| Premine | None | Selected |

One FBT equals 100,000,000 satoshis. All subsidy calculations must use integer-satoshi arithmetic.

Subsidy height conventions:

Interpretation A:

- For height 0 or below, subsidy is zero.
- For height 1 or above, `era = (height - 1) / 1,050,000`.
- `subsidy = 10,000,000,000 >> era`.
- First subsidy at height 1.
- First halving at height 1,050,001.
- Last nonzero block at height 35,700,000.
- First zero block at height 35,700,001.
- Scheduled issuance: 20,999,999.98845 FBT, which is `20,999,999,988,450,000` satoshis.

Interpretation B:

- For height 0 or below, subsidy is zero.
- For height 1 or above, `era = height / 1,050,000`.
- `subsidy = 10,000,000,000 >> era`.
- First subsidy at height 1.
- First halving at height 1,050,000.
- Last nonzero block at height 35,699,999.
- First zero block at height 35,700,000.
- Scheduled issuance: 20,999,989.98845 FBT, which is `20,999,989,988,450,000` satoshis.

D.4D independently verified these totals with integer Python arithmetic. The 34 nonzero eras each contain 1,050,000 eligible blocks. The difference between Interpretation A and Interpretation B is exactly one initial subsidy, `10,000,000,000` satoshis.

Interpretation A is recommended. It is not approved. The proposed `MAX_MONEY` is `210,000,000 * COIN`, equal to `21,000,000,000,000,000` satoshis. It is also pending owner approval.

## 6. Three Distinct Monetary Limits

The audit distinguishes three different limits. They must not be treated as interchangeable.

| Limit | Meaning | Current value | Role |
|---|---|---:|---|
| Intended maximum supply | Policy ceiling selected by the project owner | 210,000,000 FBT | Monetary policy |
| Scheduled subsidy issuance | Total amount created by the selected subsidy schedule | 209,999,999.8845 FBT under Interpretation A | Issuance model |
| Monetary validation limit | Maximum amount accepted by validation paths | Candidate: 21,000,000,000,000,000 satoshis | Consensus and application enforcement |

The validation limit is not a supply counter. It is an upper bound on individual and aggregate transaction outputs, fees, coinbase outputs, and related values. The global constant is a separate value used as the Bitcoin default and by legacy paths.

| Value | Satoshis | FBT equivalent |
|---|---:|---:|
| Current global `MAX_MONEY` | 2,100,000,000,000,000 | 21,000,000 |
| Current Fairbit chain `nMaxMoney` | 21,000,000,000,000,000 | 210,000,000 |
| Candidate validation limit | 21,000,000,000,000,000 | 210,000,000 |
| Scheduled issuance under A | 20,999,999,988,450,000 | 209,999,999.8845 |
| Scheduled issuance under B | 20,999,989,988,450,000 | 209,999,899.8845 |
| Residual headroom under A | 11,550,000 | 0.1155 FBT |

The candidate validation limit is 10 times the current global limit. It is 11,550,000 satoshis above the scheduled issuance under Interpretation A. That headroom is intentional. It allows fees and other values to remain bounded without making the supply ceiling equal to the scheduled issuance.

## 7. Global MAX_MONEY Forensic Audit

The global definition is in `src/consensus/amount.h`.

| Item | Finding |
|---|---|
| File | `src/consensus/amount.h` |
| Symbol | `MAX_MONEY` |
| Definition line | 26 |
| Value | `21'000'000 * COIN` |
| Exact value | `2,100,000,000,000,000` satoshis |
| Type | `CAmount`, defined as `int64_t` at line 12 |
| Scope | Global inline constexpr |
| Compile-time or runtime | Compile-time |
| Configurable | No |
| Network aware | No |
| Consensus-critical | Yes for Bitcoin networks |
| `src/consensus/amount.cpp` | Not present |
| Global `MoneyRange()` | Line 27: `nValue >= 0 && nValue <= MAX_MONEY` |

`COIN` is `100'000'000` satoshis at `src/consensus/amount.h:15`. No production `CENT` constant exists in `src/consensus/amount.h`. The only `CENT` definition found in the repository is in `src/test/util/setup_common.h:41` for test use.

The global limit is not the effective Fairbit consensus limit. Fairbit consensus validation passes chain-specific `MonetaryRules` to the validation functions. The global helper remains the Bitcoin default and is still used by legacy or no-chain paths.

The chain-specific parameter is defined in `src/consensus/params.h:93` as `nMaxMoney{MAX_MONEY}`. The default is therefore the Bitcoin global limit. `src/consensus/params.h:91` defines `nSubsidyHalvingInterval`, line 95 defines `nInitialSubsidy{50 * COIN}`, and line 97 defines `subsidy_schedule`. `GetMonetaryRules()` is in `src/consensus/params.h:133-135`.

`src/consensus/monetary.h` defines the chain-aware rules:

| Symbol or function | Lines | Finding |
|---|---:|---|
| `SubsidySchedule` | 17-23 | Enumeration used by `MonetaryRules` |
| `MonetaryRules` defaults | 31-34 | Defaults use `MAX_MONEY`, `50 * COIN`, `210'000`, `SubsidySchedule::BITCOIN_HALVING` |
| `MonetaryRules::MoneyRange` | 36-39 | Chain-specific range check using `max_money` |
| `MonetaryRules::IsValid` | 41-54 | Requires `max_money <= INT64_MAX / 2` and nonnegative subsidy values |
| `MonetaryRules::GetSubsidy` | 57-94 | Bitcoin and Fairbit schedule branches |
| `BitcoinMonetaryRules` | 97-100 | Bitcoin-specific rule set |
| Static assertions | 103-104 | Bitcoin rules must equal global `MAX_MONEY` |

The Fairbit chain definitions use the chain-specific value:

- `src/kernel/chainparams.cpp` Fairbit testnet: `nSubsidyHalvingInterval = 210'000`, `nMaxMoney = 210'000'000 * COIN`, `nInitialSubsidy = 500 * COIN`, and `subsidy_schedule = SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS`. The reported lines are 698-701. Target spacing is 600 seconds at line 712.
- `src/kernel/chainparams.cpp` Fairbit regtest: the same values. The reported lines are 791-794. Target spacing is 600 seconds at line 805.

There is no production `ChainType::FAIRBIT` in `src/util/chaintype.h`. The enum contains `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST` only. No production Fairbit chain type, genesis, or production parameters exist.

## 8. MoneyRange Definition and Call-Graph Analysis

Definitions:

| File | Symbol or function | Lines | Bound source | Network awareness | Consensus relevance |
|---|---|---:|---|---|---|
| `src/consensus/amount.h` | Global `MoneyRange` | 27 | Global `MAX_MONEY` | No | Bitcoin default |
| `src/consensus/monetary.h` | `MonetaryRules::MoneyRange` | 36-39 | `max_money` field | Yes, through active chain | Yes |
| `src/primitives/transaction.h` | `CTransaction::GetValueOut` declaration | 338 | Caller-supplied `max_money` | Depends on caller | Yes when consensus caller |
| `src/primitives/transaction.cpp` | `CTransaction::GetValueOut` definition | 98-108 | Caller-supplied `max_money` | Depends on caller | Yes when consensus caller |

Production invocation inventory:

| File | Enclosing function or site | Lines | Amount checked | Bound source | Consensus relevance | Network awareness | Failure behaviour | Audit conclusion |
|---|---|---:|---|---|---|---|---|---|
| `src/consensus/tx_check.cpp` | `CheckTransaction` | 34-40 | Each output and aggregate output | Chain `money.max_money` | Yes | Network-specific | `bad-txns-vout-negative`, `bad-txns-vout-toolarge`, `bad-txns-txouttotal-toolarge` | Correct pre-add checks |
| `src/consensus/tx_verify.cpp` | `CheckTxInputs` | 191-217 | Inputs, input sum, output sum, fee | Chain `money.max_money` | Yes | Network-specific | `bad-txns-inputs-missingorspent`, `bad-txns-in-belowout`, `bad-txns-fee-negative`, `bad-txns-fee-toolarge` | Correct input and fee checks |
| `src/primitives/transaction.cpp` | `CTransaction::GetValueOut` | 98-108 | Aggregate output sum | Caller-supplied chain limit | Yes when called by consensus | Depends on caller | Throws `std::runtime_error("GetValueOut: value out of range")`; final assert | Caller must pass chain limit |
| `src/validation.cpp` | `ConnectBlock` accumulated fees | 2534-2538 | Fee accumulation | Chain `money.max_money` | Yes | Network-specific | `bad-txns-accumulated-fee-outofrange` | Explicit bound |
| `src/validation.cpp` | `ConnectBlock` coinbase | 2602-2606 | Coinbase output sum | Chain `money.max_money` | Yes | Network-specific | `bad-cb-amount` | Uses same chain rule |
| `src/validation.cpp` | Snapshot UTXO check | 5835-5838 | Coin output | Chain `money.max_money` | Yes | Network-specific | Range rejection | Consistent |
| `src/node/miner.cpp` | Coin selection fee threshold | 455-459 | Candidate fee | Chain `max_money` | Indirectly consensus-coupled | Network-specific | No block template if fee exceeds threshold | Uses chain limit |
| `src/node/miner.cpp` | `nFees += entry.GetFee()` | 287 | Fee accumulation | No explicit range check | Indirectly consensus-coupled | Network-specific | None at this line | Hardening opportunity |
| `src/node/psbt.cpp` | PSBT input and output checks | 48, 112, 118 | Inputs and outputs | Chain `money` | No | Network-specific | Invalid PSBT result | Application level |
| `src/rpc/rawtransaction.cpp` | PSBT and transaction checks | 225, 707, 1136, 1235, 1608, 2027 | Outputs and fees | Chain `money` | No | Network-specific | RPC error or invalid result | Application level |
| `src/rpc/blockchain.cpp` | Block statistics fee check | 2179 | Transaction fee | Chain `money` | No | Network-specific | `CHECK_NONFATAL` failure | Application and statistics |
| `src/net_processing.cpp` | Fee filter | 5319 | New fee filter | Chain rules | No | Network-specific | Filter ignored if invalid | Policy level |
| `src/wallet/receive.cpp` | Credit and change checks | 34, 47, 83, 96, 154 | Output and change values | Chain rules | No | Network-specific | Runtime error | Application level |
| `src/wallet/wallet.cpp` | Debit and no-chain fallback | 1741, 2220, 2264, 3016, 3037, 3053, 3066, 3081, 3093, 3111 | Debit, signing, fee arguments | Chain rules, fallback to global `MAX_MONEY` | No | Network-specific when chain exists | Validation error or false signing result | Fallback risk if no chain context |
| `src/wallet/rpc/coins.cpp` | Coin filters | 572-580 | Minimum and maximum amounts | Chain `max_money` | No | Network-specific | RPC error | Application level |
| `src/wallet/rpc/spend.cpp` | Fee rate parsing | 228, 573 | Fee rate | Chain `max_money` | No | Network-specific | RPC error | Application level |
| `src/wallet/rpc/transactions.cpp` | Fee calculation | 773 | Transaction output sum | Chain `max_money` | No | Network-specific | Numeric result | Application level |
| `src/qt/bitcoinunits.cpp` | `maxMoney` | 227-229 | GUI amount bound | Chain rules | No | Active chain | Entry rejection | Source not built in this environment |
| `src/qt/transactionrecord.cpp` | Fee display | 50 | Transaction output sum | Chain rules | No | Active chain | Numeric result | Source not built in this environment |
| `src/qt/transactiondesc.cpp` | Fee display | 245 | Transaction output sum | Chain rules | No | Active chain | Numeric result | Source not built in this environment |
| `src/qt/psbtoperationsdialog.cpp` | PSBT analysis | 196, 264 | PSBT amounts | Chain rules | No | Active chain | Analysis result | Source not built in this environment |
| `src/bitcoin-tx.cpp` | Offline amount parsing | 557, 564 | Parsed amount | Global `MoneyRange` | No | Bitcoin default | Rejection above 21 million FBT | Legacy tool limitation |
| `src/kernel/bitcoinkernel.cpp` | Kernel amount checks | 1557, 1566 | Amounts | Bitcoin rules or caller params | Conditional | Caller supplied | API result | API compatibility risk |
| `src/ipc/capnp/mining.capnp` | IPC schema constant | 15 | Schema value | Global `MAX_MONEY` | Conditional | None in schema | Static assertion | Build disabled in observed configuration |
| `src/ipc/test/ipc_tests.cpp` | Static assertion | 29 | Schema equality | Global `MAX_MONEY` | Conditional | None in test | Compile-time failure | Build disabled in observed configuration |

Indirect call chain for consensus validation:

`ConnectBlock` in `src/validation.cpp` calls `CheckTxInputs` from `src/consensus/tx_verify.cpp`, which calls `CTransaction::GetValueOut` from `src/primitives/transaction.cpp`. `ConnectBlock` also calls `GetBlockSubsidy`, which delegates to `Consensus::Params::GetMonetaryRules().GetSubsidy`. `CheckBlock` calls `CheckTransaction` from `src/consensus/tx_check.cpp` before `ConnectBlock`. Mempool acceptance calls both `CheckTransaction` and `CheckTxInputs` through `MemPoolAccept::PreChecks` in `src/validation.cpp` at lines 796 and 890. The kernel and libbitcoin-kernel wrappers use the same consensus functions with caller-supplied parameters.

The global helper is not in this consensus path for Fairbit. It would reject any amount above 21 million FBT if it were called with Fairbit data. That is the core mismatch identified by D.4C and confirmed by D.4D.

## 9. Transaction Output Validation

The transaction validation path is chain-aware.

`CheckTransaction` in `src/consensus/tx_check.cpp` lines 19-67 performs context-free checks:

- It rejects a transaction with no outputs.
- It rejects a negative output value at lines 34-35 with `bad-txns-vout-negative`.
- It rejects an individual output above `money.max_money` at lines 37-38 with `bad-txns-vout-toolarge`.
- It rejects an aggregate output total above `money.max_money` at lines 39-40 with `bad-txns-txouttotal-toolarge` using the pre-addition test `nValueOut > money.max_money - txout.nValue`.

`CheckTxInputs` in `src/consensus/tx_verify.cpp` lines 170-218 performs context-dependent checks:

- It checks each input with `money.MoneyRange(coin.out.nValue)` and prevents input-sum overflow at lines 191-193.
- It computes `value_out = tx.GetValueOut(money.max_money)` at line 201.
- It rejects the transaction if input value is below output value at lines 202-205 with `bad-txns-in-belowout`.
- It computes the fee and checks it with `money.MoneyRange(txfee_aux)` at lines 209-211.
- It rejects a negative or excessive fee with `bad-txns-fee-negative` or `bad-txns-fee-toolarge`.

`CTransaction::GetValueOut` in `src/primitives/transaction.cpp` lines 98-108:

- Rejects a negative output.
- Rejects an output above the supplied limit.
- Rejects an aggregate sum above the supplied limit before addition.
- Throws `std::runtime_error("GetValueOut: value out of range")` if any check fails.
- Ends with an assert that the final range is valid.

`ConnectBlock` in `src/validation.cpp` lines 2534-2606:

- Accumulates fees and checks `money.MoneyRange(txfee) || txfee > money.max_money - nFees` at lines 2534-2538.
- Computes the permitted block reward as `nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())` at line 2602.
- Computes `coinbase_value_out` with `GetValueOut(money.max_money)` at line 2603.
- Rejects the block if the coinbase value exceeds the permitted reward at lines 2604-2606.

`CheckBlock` in `src/validation.cpp` line 3965 calls `CheckTransaction` with chain money. The snapshot check at lines 5835-5838 rejects an out-of-range coin.

Answers to the required questions:

1. An individual output may exceed 21 million FBT on a Fairbit chain. It may not exceed the Fairbit `nMaxMoney` of 210 million FBT.
2. Aggregate outputs may exceed 21 million FBT on a Fairbit chain. They may not exceed the Fairbit `nMaxMoney` of 210 million FBT.
3. The Fairbit chain-specific maximum is used by the inspected consensus paths.
4. The global `MoneyRange()` is not used by those consensus paths.
5. A valid Fairbit amount could be rejected by non-consensus paths that use the global helper or its default overloads.
6. No consensus bypass was found in the inspected code. An invalid amount above the chain limit is rejected by the chain-aware checks.
7. Input and output value comparisons use the same chain limit.
8. Arithmetic is protected by pre-addition bound checks in consensus. Some application paths use post-addition checks and rely on the candidate limit being far below the integer half-range.
9. Negative output values are rejected.
10. Zero-value outputs are accepted. Consensus does not apply dust or fee policy to zero-value outputs.

Consensus validation, mempool policy, wallet validation, and RPC validation are separate layers. `CheckTransaction` and `CheckTxInputs` are consensus checks. Mempool acceptance calls them through `MemPoolAccept::PreChecks`. Wallet and RPC checks are application-level and must not be described as consensus rules.

Existing implementation flow:

```mermaid
flowchart TD
 A[Block or transaction received] --> B[CheckBlock or CheckTransaction]
 B --> C[CheckTransaction tx, money]
 C -->|negative output| C1[bad-txns-vout-negative]
 C -->|output above money.max_money| C2[bad-txns-vout-toolarge]
 C -->|aggregate above money.max_money| C3[bad-txns-txouttotal-toolarge]
 C -->|valid| D[ConnectBlock]
 D --> E[CheckTxInputs tx, money, txfee]
 E -->|input range failure| E1[bad-txns-inputs-missingorspent]
 E -->|input below output| E2[bad-txns-in-belowout]
 E -->|fee range failure| E3[bad-txns-fee-negative or bad-txns-fee-toolarge]
 E -->|valid| F[GetValueOut money.max_money]
 F --> G[Accumulated fee check money.max_money - nFees]
 G --> H[blockReward = nFees + GetBlockSubsidy]
 H --> I[Coinbase GetValueOut money.max_money]
 I -->|coinbase above reward| J[bad-cb-amount]
```

## 10. Aggregate Output and Overflow Analysis

The aggregate checks use pre-addition bounds. This prevents signed integer overflow before the addition is performed.

Boundary values verified with integer arithmetic:

| Expression | Value |
|---|---:|
| Candidate maximum `M` | 21,000,000,000,000,000 |
| `M + 1` | 21,000,000,000,000,001 |
| `M - 1` | 20,999,999,999,999,999 |
| `-1` | -1 |
| `0` | 0 |
| `M + M` | 42,000,000,000,000,000 |
| `INT64_MAX` | 9,223,372,036,854,775,807 |
| `INT64_MAX / 2` | 4,611,686,018,427,387,903 |
| `INT64_MAX - M` | 9,202,372,036,854,775,807 |
| `(INT64_MAX / 2) - M` | 4,590,686,018,427,387,903 |
| `UINT64_MAX` | 18,446,744,073,709,551,615 |

The candidate maximum is far below `INT64_MAX`. Two candidate maximums sum to `42,000,000,000,000,000`, which is still below `INT64_MAX`. The `MonetaryRules::IsValid` function requires `max_money <= INT64_MAX / 2`. The candidate satisfies that requirement by a large margin.

The aggregate output check `nValueOut > money.max_money - txout.nValue` accepts a total exactly equal to the limit and rejects a total one satoshi above it. `GetValueOut` performs the same check before each addition. The fee check `txfee > money.max_money - nFees` and the coinbase reward use the same pattern.

The miner adds fees with `nFees += entry.GetFee()` at `src/node/miner.cpp:287` without an explicit pre-add range check at that line. The mempool has already validated each transaction. The consensus `ConnectBlock` path has the explicit check. This is a residual hardening item, not a current consensus bypass.

Some application paths use post-addition checks. For example, wallet receive checks sums after adding values. Those checks are acceptable for the candidate limit because the candidate is far below the integer half-range. They would need review if a future limit were chosen close to `INT64_MAX / 2`.

## 11. Fee Validation and Arithmetic Safety

Fee validation in consensus uses the chain-specific limit:

- `CheckTxInputs` checks each input and prevents overflow while summing inputs.
- It computes the output sum with `GetValueOut(money.max_money)`.
- It rejects the transaction if input value is below output value.
- It computes the fee and checks it with `money.MoneyRange`.
- `ConnectBlock` checks accumulated fees with `money.max_money - nFees`.
- `ConnectBlock` checks the coinbase output against `nFees + GetBlockSubsidy`.

Fee-related policy and application paths:

- `src/node/mempool_args.cpp` lines 47, 63, 72 and 87 parse fee arguments with chain `max_money`.
- `src/node/mining_args.cpp` lines 67-69 parse the minimum block transaction fee with chain `max_money`.
- `src/rpc/mempool.cpp` lines 130, 145, 383, 1446 and 1454 parse burn amounts and raw transaction fee rates with chain `max_money`.
- `src/rpc/blockchain.cpp` line 2179 checks a transaction fee range with chain `money`.
- `src/rpc/util.cpp` lines 132-135 reject a fee rate of 1 COIN or more per kvB.
- `src/wallet/wallet.cpp` lines 3037, 3053, 3066, 3081, 3093 and 3111 parse fee arguments with chain `max_money`.
- `src/wallet/spend.cpp` checks the current fee against `m_default_max_tx_fee`.

Arithmetic safety findings:

- `CAmount` is `int64_t`. The candidate limit fits safely.
- Consensus uses explicit pre-addition checks.
- `MonetaryRules::IsValid` requires the maximum to be at most `INT64_MAX / 2`.
- `ParseMoney` and `AmountFromValue` use integer parsing with overflow guards.
- `CFeeRate` uses integer `FeeFrac` arithmetic and `__int128` where available, with a fallback path.
- `src/util/strencodings.cpp` `ParseFixedPoint` uses integer arithmetic with overflow guards.
- No floating-point arithmetic was found in consensus monetary validation, money parsing, fee-rate validation, or wallet amount parsing.
- `src/policy/fees/block_policy_estimator.cpp` uses `double` for fee estimation and bucketing only. That code is not consensus-critical. It estimates fees; it does not validate monetary amounts.
- `src/rpc/util.cpp` uses `std::optional<double>` for a generic optional argument at line 746. That is not amount parsing.

The proposed 210-million-FBT limit does not require a change to the inspected consensus fee arithmetic. It does require tests for fee boundaries and miner hardening.

## 12. Coinbase and Block Subsidy Validation

The subsidy is calculated in `MonetaryRules::GetSubsidy` in `src/consensus/monetary.h` lines 57-94.

Bitcoin branch:

- Returns zero for negative height.
- Computes `halvings = height / nSubsidyHalvingInterval`.
- Returns zero after 64 halvings.
- Returns `50 * COIN >> halvings`.

Fairbit branch:

- Returns zero for height 0 or below.
- Computes `era = (int64_t(height) - 1) / nSubsidyHalvingInterval`.
- Returns zero after 64 eras.
- Returns `nInitialSubsidy >> era`.

Validation uses this function through `GetBlockSubsidy` in `src/validation.cpp` lines 1834-1837. The function delegates to `chainparams.GetConsensus().GetMonetaryRules().GetSubsidy(nHeight)`.

Coinbase validation in `ConnectBlock` lines 2602-2606:

- `blockReward = nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())`.
- `coinbase_value_out = block.vtx[0]->GetValueOut(money.max_money)`.
- The block is rejected with `bad-cb-amount` if `coinbase_value_out > blockReward`.

Mining uses the same subsidy function in `src/node/miner.cpp` line 190. The miner constructs the coinbase reward as `nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())`. The miner and validator share the same subsidy function, but they do not share identical checks. The miner does not perform the same explicit fee accumulation bound that consensus performs. This is a hardening item.

Definitions that must remain separate:

- Scheduled block subsidy: the amount created by the schedule at a height.
- Permitted coinbase reward: subsidy plus transaction fees for that block.
- Actual coinbase output: the amount in the coinbase transaction.
- Transaction fees: input value minus output value.
- Total issued supply: the cumulative sum of scheduled subsidies, minus any unspendable or lost coins.

The candidate validation limit is above the scheduled issuance under Interpretation A. The residual headroom is 11,550,000 satoshis. This means a coinbase output that combines fees and subsidy can remain within the limit under normal chain invariants. The limit is still a hard per-output bound.

The existing Fairbit implementation is provisional. It uses 500 FBT, a 210,000-block interval, and 600-second spacing. The intended production values are 100 FBT, a 1,050,000-block interval, and 60-second spacing. The production values are not implemented. No production genesis exists. Phase D.4D does not implement them.

## 13. Chain Parameter and Network Comparison

No production Fairbit chain type exists. The current Fairbit chains are testnet and regtest only.

| Network | Initial subsidy | Halving interval | Target spacing | Monetary maximum | Source |
|---|---:|---:|---:|---:|---|
| Bitcoin main | 50 BTC | 210,000 blocks | 600 seconds | 21,000,000 BTC (`MAX_MONEY`) | `src/kernel/chainparams.cpp` lines 114, 128 and default params |
| Bitcoin testnet | 50 BTC | 210,000 blocks | 600 seconds | 21,000,000 BTC (`MAX_MONEY`) | `src/kernel/chainparams.cpp` lines 246, 258 and default params |
| Bitcoin testnet4 | 50 BTC | 210,000 blocks | 600 seconds | 21,000,000 BTC (`MAX_MONEY`) | `src/kernel/chainparams.cpp` lines 354, 364 and default params |
| Bitcoin signet | 50 BTC | 210,000 blocks | 600 seconds | 21,000,000 BTC (`MAX_MONEY`) | `src/kernel/chainparams.cpp` lines 506, 514 and default params |
| Bitcoin regtest | 50 BTC | 150 blocks | 600 seconds | 21,000,000 BTC (`MAX_MONEY`) | `src/kernel/chainparams.cpp` lines 595, 605 and default params |
| Fairbit testnet | 500 FBT | 210,000 eligible blocks | 600 seconds | 210,000,000 FBT | `src/kernel/chainparams.cpp` lines 698-701, 712 |
| Fairbit regtest | 500 FBT | 210,000 eligible blocks | 600 seconds | 210,000,000 FBT | `src/kernel/chainparams.cpp` lines 791-794, 805 |
| Production Fairbit | Not defined | Not defined | Not defined | Not defined | No `ChainType::FAIRBIT` exists |

The Fairbit chains are isolated from the Bitcoin chains in the code. They are separate `ChainType` values and separate chain parameter classes. Their monetary parameters are explicit, not inherited from the Bitcoin defaults. The global `MAX_MONEY` still exists as the default in `Consensus::Params`, but the Fairbit classes override it with `nMaxMoney`.

The chain-specific value is not merely stored. It is consumed through `GetMonetaryRules()` by the consensus validation paths listed in Section 8. A parameter that is defined but never used would not be an effective enforcement mechanism. That is not the current situation for `nMaxMoney` in the consensus paths.

The global helper does not prevent different networks from using different maximums. The consensus paths pass the active chain's rules. The remaining risk is that a caller uses the global helper or a default overload in a Fairbit context.

## 14. Wallet Monetary Architecture

The wallet uses chain-specific rules when a chain context exists.

| Component | Evidence | Bound source | Classification | Limitation |
|---|---|---|---|---|
| Receive and change credit | `src/wallet/receive.cpp` lines 34, 47, 83, 96, 154 | Chain rules | Application-level | Post-addition checks; throws if out of range |
| Debit calculation | `src/wallet/wallet.cpp` line 1741 | Chain rules | Application-level | Post-addition check |
| Signing | `src/wallet/wallet.cpp` lines 2220, 2264 | Chain rules | Application-level | Wallet passes chain limit to signing code |
| Wallet arguments | `src/wallet/wallet.cpp` lines 3016, 3037, 3053, 3066, 3081, 3093, 3111 | Chain rules, fallback to global `MAX_MONEY` if no chain | Application-level | Fallback risk if wallet has no chain context |
| Coin filters | `src/wallet/rpc/coins.cpp` lines 572-580 | Chain `max_money` | Application-level | RPC validation |
| Fee rate parsing | `src/wallet/rpc/spend.cpp` lines 228, 573 | Chain `max_money` | Application-level | RPC validation |
| Transaction fee display | `src/wallet/rpc/transactions.cpp` line 773 | Chain `max_money` | Application-level | Numeric result |
| Coin selection | `src/wallet/coinselection.cpp` | `CAmount` sums | Application-level | No direct monetary maximum found; relies on input and output validation and caller checks |
| Signing defaults | `src/wallet/scriptpubkeyman.h` lines 136, 389 | Global `MAX_MONEY` default | Application-level | Caller must pass chain limit |

The wallet does not enforce a global 21-million-FBT ceiling when a Fairbit chain context is present. It can represent and validate amounts up to 210 million FBT on the current provisional Fairbit chains. The no-chain fallback in `src/wallet/wallet.cpp:3016` is a risk if a wallet is constructed without chain context.

## 15. RPC Monetary Architecture

The RPC layer uses chain-aware overloads in the inspected production callers.

`src/rpc/util.h` lines 125-126 and `src/rpc/util.cpp` lines 104-124 define:

- `AmountFromValue(value, decimals = 8)`, which uses global `MAX_MONEY`.
- `AmountFromValue(value, max_money, decimals = 8)`, which uses the supplied limit.
- `ParseFeeRate(json)`, which uses global `MAX_MONEY`.
- `ParseFeeRate(json, max_money)`, which uses the supplied limit.

Production RPC callers that pass chain limits:

- `src/rpc/rawtransaction_util.cpp` lines 135, 248 and 337.
- `src/rpc/rawtransaction.cpp` lines 225, 707, 1136, 1235, 1608 and 2027.
- `src/rpc/mempool.cpp` lines 130, 145, 383, 1446 and 1454.
- `src/rpc/blockchain.cpp` lines 2063, 2179 and 2223.
- `src/wallet/rpc/spend.cpp` lines 228 and 573.
- `src/wallet/rpc/coins.cpp` lines 574, 577 and 580.

`src/rpc/rawtransaction.cpp` uses additive range checks before adding values. `src/rpc/blockchain.cpp` uses `CHECK_NONFATAL(money.MoneyRange(txfee))`. `src/core_io.cpp` line 283 `ValueFromAmount` formats an integer amount into JSON using quotient and remainder. It does not apply a monetary bound.

No production RPC caller in the inspected code uses the single-argument `AmountFromValue` or `ParseFeeRate` overloads. The single-argument overloads remain in the API and use the global Bitcoin limit. `src/bitcoin-tx.cpp` lines 208 and 651 define and use a local `AmountFromValue` that uses global `MoneyRange`.

## 16. GUI Monetary Architecture

The GUI source is not built in the observed configuration because `BUILD_GUI=OFF`. Its source was inspected, but it was not compiled or tested.

Findings:

- `src/qt/bitcoinunits.cpp` line 227-229 `maxMoney()` returns `Params().GetConsensus().GetMonetaryRules().max_money`.
- `src/qt/bitcoinunits.cpp` line 158 sets `m_max_amount` from `BitcoinUnits::maxMoney()`.
- `src/qt/bitcoinunits.cpp` line 171 parses amounts with `toLongLong` and checks the chain-specific maximum.
- `src/qt/bitcoinunits.cpp` line 15 sets `MAX_DIGITS_BTC = 16`.
- `src/qt/forms/overviewpage.ui` lines 195 and 221 contain the hard-coded text `21 000 000.00000000 BTC`.
- `src/policy/feerate.h` defines `CURRENCY_UNIT` as `BTC`.
- `src/qt/transactionrecord.cpp` line 50 and `src/qt/transactiondesc.cpp` line 245 use chain rules for fee display.
- `src/qt/psbtoperationsdialog.cpp` lines 196 and 264 use chain rules for PSBT analysis.

The C++ GUI amount code appears chain-aware. The `.ui` file contains a stale 21-million hard-coded label. The GUI currency unit labels still use Bitcoin terminology. These are user-facing limitations, not consensus rules. The GUI must be rebuilt and tested before any production claim is made about it.

## 17. Bitcoin-Derived Assumptions

Meaningful occurrences were classified as follows.

| Category | Examples | Classification |
|---|---|---|
| Active production defaults | `src/consensus/amount.h:15,26,27`; `src/consensus/monetary.h:31-34,103-104`; `src/consensus/params.h:93,95,97` | Bitcoin-derived defaults retained for Bitcoin networks |
| Provisional Fairbit implementation | `src/kernel/chainparams.cpp:698-701,791-794` | Active provisional test-chain implementation |
| Legacy or no-chain defaults | `src/util/moneystr.cpp:47`; `src/rpc/util.cpp:119,129`; `src/script/sign.h:66-67,134`; `src/common/types.h:57`; `src/wallet/wallet.cpp:3016`; `src/wallet/scriptpubkeyman.h:136,389`; `src/bitcoin-tx.cpp:564` | Bitcoin-derived defaults used outside chain-aware paths |
| IPC integration | `src/ipc/capnp/mining.capnp:15`; `src/ipc/test/ipc_tests.cpp:29` | Integration risk because build is disabled |
| Test-only assumptions | `src/test/amount_tests.cpp`; `src/test/transaction_tests.cpp`; `src/test/validation_tests.cpp`; `src/test/compress_tests.cpp`; `src/test/feerounder_tests.cpp`; `src/test/fairbit_tests.cpp`; `src/test/monetary_tests.cpp`; `src/test/kernel/test_kernel.cpp`; `src/wallet/test/fuzz/coinselection.cpp`; `src/wallet/test/fuzz/spend.cpp`; `test/functional/feature_fairbit_regtest.py`; `test/functional/feature_fairbit_testnet.py`; `test/functional/test_framework/messages.py:46` | Test-only values |
| UI text | `src/qt/forms/overviewpage.ui:195,221` | User-interface-only stale label |
| Historical records | `fairbit-docs/*.md` | Historical evidence, not implementation |

Hidden assumptions that could cause incorrect behaviour:

- A caller that uses the global helper or a default overload in a Fairbit context would reject valid amounts above 21 million FBT.
- A future Fairbit chain class that sets the Fairbit schedule but leaves `nMaxMoney` at the default would have a 21-million-FBT limit while using a 500-FBT or 100-FBT schedule.
- The IPC schema constant would not match a Fairbit chain limit if IPC is enabled without a design change.
- The functional test framework uses a global 21-million limit and may not exercise Fairbit maximum behaviour.
- The GUI `.ui` label could mislead users even though the C++ code is chain-aware.

## 18. Integer Precision and Overflow Review

The intended precision is 8 decimal places. One FBT equals 100,000,000 satoshis.

| Item | Finding |
|---|---|
| `CAmount` | `int64_t` in `src/consensus/amount.h:12` |
| `COIN` | `100'000'000` satoshis in `src/consensus/amount.h:15` |
| `MAX_MONEY` | `21'000'000 * COIN` in `src/consensus/amount.h:26` |
| `CENT` | No production constant in `src/consensus/amount.h`; test-only constant in `src/test/util/setup_common.h:41` |
| Candidate maximum | `21,000,000,000,000,000` satoshis |
| Signed range | Fits in `int64_t` with a large margin |
| Candidate plus candidate | `42,000,000,000,000,000`, below `INT64_MAX` |
| Candidate versus half-range | Candidate is less than `INT64_MAX / 2` by `4,590,686,018,427,387,903` |

Evaluation of boundary operations:

- Maximum valid amount: accepted by chain-aware checks.
- Maximum plus one satoshi: rejected by chain-aware checks.
- Maximum minus one satoshi: accepted.
- Negative one satoshi: rejected.
- Zero: accepted.
- Maximum plus maximum: the value fits in `int64_t`, but the aggregate check rejects it.
- Aggregate output accumulation: protected by pre-addition checks in consensus.
- Fee subtraction: protected by input-below-output and fee-range checks.
- Input and output totals: checked against the same chain limit.

The implementation uses a mixture of explicit pre-addition checks and assumptions about valid input ranges. Consensus uses explicit checks. Wallet and RPC paths often use post-addition checks. Those paths are acceptable for the candidate limit because the candidate is far below the integer half-range. They would need review if a much larger limit were chosen.

No integer type change is recommended in this phase. No new arithmetic code is introduced by this report.

## 19. MAX_MONEY Architecture Options

Option 1, a global 210-million-FBT limit:

- Would set the effective global monetary ceiling to 210 million FBT.
- Simple, but it would change Bitcoin behaviour.
- It would make every configured network inherit the Fairbit limit.
- It would break existing Bitcoin tests and consensus expectations.
- It is not recommended.

Option 2, a chain-specific monetary limit:

- Uses a network-aware monetary validation mechanism based on the active chain's approved maximum.
- The existing architecture already follows this pattern through `Consensus::Params`, `nMaxMoney`, `GetMonetaryRules()`, and `Consensus::MonetaryRules`.
- Consensus code already has access to the necessary parameters.
- Transaction validation can be network-aware safely if callers pass the active chain rules.
- Wallet and RPC callers must continue to pass chain rules.
- Legacy, IPC, GUI, and test gaps remain and must be closed.
- Recommended.

Option 3, a hybrid architecture:

- Uses a global representational or safety bound together with a chain-specific consensus maximum.
- Technically meaningful only if the global bound is a separate upper bound and never used as a chain-specific rejection test.
- The current global `MAX_MONEY` cannot serve that role because it is 21 million FBT, which is smaller than the Fairbit candidate.
- Raising the global constant to 210 million FBT would break Bitcoin behaviour.
- A separate global safety constant would add complexity and duplicate the protection already provided by `MonetaryRules::IsValid`.
- Not recommended as the primary architecture.

Comparison:

| Criterion | Option 1 | Option 2 | Option 3 |
|---|---|---|---|
| Consensus consistency | Poor, because Bitcoin behaviour changes | Good, if chain rules are passed consistently | Good, but only if limits remain separate |
| Network isolation | Poor | Good | Good |
| Bitcoin Core compatibility | Poor | Good | Conditional |
| Wallet compatibility | Poor | Good, with chain context | Good, with chain context |
| RPC compatibility | Poor | Good, with chain context | Good, with chain context |
| Implementation complexity | Low | Medium | High |
| Testing burden | Medium | High | High |
| Auditability | Low | Good | Medium |
| Main risk | Cross-network contamination | Missed global-helper callers | Dual-limit confusion |

Recommendation: Option 2. Keep the global `MAX_MONEY` as the Bitcoin default. Use chain-specific `nMaxMoney` and `Consensus::MonetaryRules` as the authoritative enforcement mechanism for Fairbit. Do not implement this recommendation until the owner decisions are approved.

## 20. Provisional Test-Network Disposition

The existing provisional implementation uses:

- 500 FBT initial subsidy, equal to 50,000,000,000 satoshis.
- 210,000-block halving interval.
- 600-second target spacing.

The intended production direction uses:

- 100 FBT initial subsidy, equal to 10,000,000,000 satoshis.
- 1,050,000-block halving interval.
- 60-second target spacing.

Classification:

1. The current values are deliberate temporary test-network values. They are used only by `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST`.
2. They are not default `Consensus::Params` values. The defaults remain Bitcoin values.
3. They are hard-coded in two Fairbit chain classes and in tests. This creates a copy risk for any future production chain class.
4. They are not unused or superseded. They are active in the existing test chains and tests.
5. They are not production assumptions because no production Fairbit chain type exists.

The current test-network configuration is isolated from Bitcoin chains. It can remain during development if the owner approves that disposition. It must not be silently treated as production. If the values are changed, the Fairbit genesis blocks and tests that depend on them must be regenerated and updated in a separate authorized phase.

Recommended disposition:

- Keep the provisional values for the existing isolated Fairbit testnet and regtest until an explicit owner decision changes them.
- Create a separate production `ChainType::FAIRBIT` and production parameters in a later authorized phase.
- Do not reuse provisional test values as production defaults.
- Formalize a test-network policy that separates test and production chains.
- Do not delete or alter the current settings in Phase D.4D.

## 21. Existing Test Coverage and Gaps

Existing tests and what they verify:

| Test file | Test or area | Verifies | Does not verify | Values used | 210-million ceiling |
|---|---|---|---|---|---|
| `src/test/monetary_tests.cpp` | `monetary_rules_defaults_and_validity` | Defaults, `IsValid`, range behaviour | Production schedule | Provisional Fairbit rules | Yes, Fairbit max |
| `src/test/monetary_tests.cpp` | `bitcoin_subsidy_preserved` | Bitcoin subsidy totals | Fairbit schedule | Bitcoin | No |
| `src/test/monetary_tests.cpp` | `fairbit_subsidy_vectors` | Provisional 500 FBT and 210,000 schedule, 36 eras, negative and boundary heights | Production 100 FBT and 1,050,000 schedule | Provisional | No |
| `src/test/monetary_tests.cpp` | `fairbit_monetary_parsing_and_compression_boundaries` | Parse and compression boundaries, exact and above limit | RPC and GUI | Provisional chain max | Yes |
| `src/test/monetary_tests.cpp` | `chain_aware_fee_argument_parsing` | Fee argument parsing across chains | Production values | Provisional chain max | Yes |
| `src/test/monetary_tests.cpp` | `cross_chain_transaction_checks` | 22 million accepted on Fairbit, rejected on Bitcoin; 210 million accepted; 210 million plus one rejected | Production schedule | Provisional chain max | Yes |
| `src/test/monetary_tests.cpp` | `get_value_out_explicit_limits` | Explicit limit behaviour | Network context | Explicit max | Yes |
| `src/test/monetary_tests.cpp` | `cross_chain_check_tx_inputs` | Input limits and overflow | Production schedule | Provisional chain max | Yes |
| `src/test/monetary_tests.cpp` | `connect_block_accumulated_fee_overflow` | Accumulated fee overflow | Coinbase subsidy boundaries | Fairbit regtest chain | Yes |
| `src/test/monetary_tests.cpp` | `signing_chain_monetary_limits` | Signing with global and chain limits | Wallet integration | Global and chain max | Partial |
| `src/test/fairbit_tests.cpp` | `FairbitChainSelectionUsesExplicitArgs` | Chain selection arguments | Monetary validation | N/A | No |
| `src/test/fairbit_tests.cpp` | `FairbitNetworkIdentityAndBitcoinRegression` | Network identity and Bitcoin regression | Monetary maximum | Provisional | No |
| `src/test/fairbit_tests.cpp` | `FairbitMonetaryScheduleAndSupply` | Provisional schedule, total issuance, zero genesis, negative and integer max | Production schedule | Provisional | Yes |
| `src/test/fairbit_tests.cpp` | `FairbitTransactionAndInputLimits` | Transaction and input limits | Halving boundaries | Provisional chain max | Yes |
| `src/test/fairbit_tests.cpp` | `FairbitAddressAndWIFSeparation` | Address and key separation | Monetary validation | N/A | No |
| `src/test/amount_tests.cpp` | `MoneyRangeTest` | Global 21-million range | Fairbit range | Global max | No |
| `src/test/transaction_tests.cpp` | Transaction fixture tests | Bitcoin transaction validity | Fairbit chain rules | Bitcoin max | No |
| `src/test/validation_tests.cpp` | `block_subsidy_test` | Bitcoin subsidy at intervals | Fairbit subsidy | Bitcoin | No |
| `src/test/validation_tests.cpp` | `subsidy_limit_test` | Bitcoin total subsidy bound | Fairbit schedule | Global max | No |
| `src/test/compress_tests.cpp` | Compression tests | 21-million vectors | 210-million vectors | Global max | No |
| `src/test/feerounder_tests.cpp` | Fee rounder tests | Fee rounding at 21 million | Fairbit fee behaviour | Global max | No |
| `src/test/kernel/test_kernel.cpp` | `btck_transaction_check_tests` | Context-free transaction checks and Bitcoin versus Fairbit range | Production schedule | Bitcoin and Fairbit testnet | Partial |
| `test/functional/feature_fairbit_regtest.py` | Regtest functional test | Identity, genesis zero, 500 FBT, 22 million accepted, 210 million plus one rejected, wallet send, coinbase, reorg, no retargeting | Halving boundaries, 100 FBT, production spacing | Provisional | Partial |
| `test/functional/feature_fairbit_testnet.py` | Testnet functional test | Startup, genesis zero, address rejection | Subsidy beyond genesis, wallet, mining | Provisional | No |
| `test/functional/test_framework/messages.py` | Framework constant | Global `MAX_MONEY` | Fairbit maximum | Global max | No |

Future test matrix required before implementation:

Monetary range tests:

- Zero.
- One satoshi.
- Maximum valid amount.
- Maximum plus one satoshi.
- Negative one satoshi.
- Negative values.
- Individual output exactly at the limit.
- Aggregate outputs exactly at the limit.
- Aggregate outputs one satoshi above the limit.

Transaction tests:

- Valid transaction under the limit.
- Invalid output over the limit.
- Aggregate overflow.
- Input and output arithmetic.
- Fee arithmetic.
- Negative fee.
- Excessive fee.
- Invalid amount conversion.

Coinbase tests:

- Genesis reward zero.
- First post-genesis subsidy of 100 FBT.
- First halving boundary.
- Block immediately before first halving.
- Block immediately after first halving.
- Final nonzero subsidy.
- First zero-subsidy block.
- Coinbase reward at subsidy plus permitted fees.
- Coinbase reward one satoshi above permitted amount.

Network tests:

- Correct production monetary parameters.
- Correct provisional test-network parameters.
- No unintended sharing of production and test settings.
- Network-aware monetary validation, if selected.

Application tests:

- Wallet balance above 21 million FBT but below 210 million FBT.
- RPC parsing above 21 million FBT.
- RPC rejection above the approved maximum.
- GUI amount display.
- JSON round-trip.
- Amount serialization.

No tests are created in Phase D.4D.

## 22. Proposed Future Monetary Validation Architecture

This is a design proposal. It is not implemented.

1. The authoritative source of the monetary maximum is the approved chain parameter `nMaxMoney` inside `Consensus::Params`.
2. The maximum is chain-specific. The global `MAX_MONEY` remains the Bitcoin default and must not be used as the Fairbit limit.
3. Consensus validation receives the correct limit through `Consensus::Params::GetMonetaryRules()`. Validation functions already accept `Consensus::MonetaryRules`.
4. Transaction output validation enforces the limit through `CheckTransaction` using the active chain rules.
5. Aggregate output validation prevents overflow through pre-addition checks in `CheckTransaction`, `CheckTxInputs`, and `GetValueOut`.
6. Coinbase validation uses the same monetary rules through `GetBlockSubsidy` and `ConnectBlock`.
7. Mining constructs valid coinbase transactions with `GetBlockSubsidy` and the active chain rules. It should also receive explicit hardening for fee accumulation.
8. Wallet construction applies the correct limit through chain-aware calls. The no-chain fallback must be reviewed before production.
9. RPC parsing and formatting remain consistent through chain-aware overloads and integer formatting.
10. GUI amounts remain compatible through `BitcoinUnits::maxMoney()` on the active chain. The stale UI label and unit terminology must be fixed and tested.
11. Tests prevent regression through the future test matrix in Section 21.
12. Independent implementations can reproduce the rules from the chain parameters and the documented formulas.

Authoritative data flow:

`Chain selection -> CChainParams::GetConsensus -> Consensus::Params fields -> GetMonetaryRules -> MonetaryRules consumers`

No cumulative supply state is required. The subsidy schedule, coinbase bound, and transaction limits together define the monetary behaviour.

```mermaid
flowchart TD
 A[Owner-approved chain parameters] --> B[Consensus::Params]
 B --> C[nMaxMoney]
 B --> D[nInitialSubsidy]
 B --> E[nSubsidyHalvingInterval]
 B --> F[Subsidy schedule]
 C --> G[GetMonetaryRules]
 D --> G
 E --> G
 F --> G
 G --> H[CheckTransaction]
 G --> I[CheckTxInputs]
 G --> J[ConnectBlock]
 G --> K[GetValueOut]
 G --> L[GetBlockSubsidy]
 G --> M[Miner]
 G --> N[Wallet]
 G --> O[RPC]
 G --> P[GUI]
 Q[Global MAX_MONEY Bitcoin default only] --> R[Legacy and no-chain paths]
 R --> S[Must not be used as Fairbit consensus limit]
```

PROPOSED FUTURE ARCHITECTURE — NOT IMPLEMENTED

## 23. Owner Decision D4D-001 — Subsidy Height Convention

Decision: D4D-001.
Question: Which subsidy height convention shall Fairbit use?

Recommended option: Interpretation A.

For height 0 or below, subsidy is zero. For height 1 or above:

`era = (height - 1) / 1,050,000`

`subsidy = 10,000,000,000 >> era`

Expected results:

- Height 0: zero.
- Height 1: 100 FBT.
- First halving: height 1,050,001.
- Last nonzero block: height 35,700,000.
- First zero block: height 35,700,001.
- Total scheduled issuance: 209,999,999.8845 FBT, equal to 20,999,999,988,450,000 satoshis.

Alternative: Interpretation B.

For positive height:

`era = height / 1,050,000`

`subsidy = 10,000,000,000 >> era`

Expected results:

- Height 0: zero.
- Height 1: 100 FBT.
- First halving: height 1,050,000.
- Last nonzero block: height 35,699,999.
- First zero block: height 35,700,000.
- Total scheduled issuance: 209,999,899.8845 FBT, equal to 20,999,989,988,450,000 satoshis.

Evidence:

- Phase D.4B selected the intended production direction.
- Phase D.4C independently calculated both interpretations.
- D.4D independently verified the totals with integer Python arithmetic.
- The existing code in `src/consensus/monetary.h` lines 57-94 already implements Interpretation A for the Fairbit branch.

Benefits of Interpretation A:

- The first 1,050,000 eligible blocks all receive the full 100-FBT subsidy.
- The halving boundary is easier to explain as the first block of the next era.
- It matches the existing Fairbit branch implementation.

Risks:

- A different convention changes total issuance by one initial subsidy.
- A wrong implementation of the era calculation could shift every halving boundary.
- Independently implemented nodes must use the same convention.

Consequences:

- The selected convention becomes part of the consensus specification.
- All subsidy tests and functional tests must use the selected convention.
- The production implementation cannot be completed until this decision is made.

OWNER DECISION: APPROVED BY OWNER — Interpretation A — 2026-12-19

## 24. Owner Decision D4D-002 — Final MAX_MONEY

Decision: D4D-002.
Question: What shall the final monetary validation limit be?

Recommended candidate:

`210,000,000 * COIN`

Exact value:

`21,000,000,000,000,000` satoshis.

Evidence:

- Current global `MAX_MONEY` is `21'000'000 * COIN`, equal to `2,100,000,000,000,000` satoshis, in `src/consensus/amount.h:26`.
- Current global `MoneyRange()` rejects any amount above that value in `src/consensus/amount.h:27`.
- Current Fairbit `nMaxMoney` is `210'000'000 * COIN`, equal to `21,000,000,000,000,000` satoshis, in `src/kernel/chainparams.cpp` lines 699 and 792.
- Consensus validation uses the chain limit through `MonetaryRules` in the paths listed in Section 8.
- The candidate is 10 times the current global limit.
- The candidate is 11,550,000 satoshis above the scheduled issuance under Interpretation A.

Relationship to intended maximum supply:

- The intended maximum supply is 210,000,000 FBT.
- The validation limit is the upper bound used by consensus and application checks.
- The supply ceiling and the validation limit are related but not identical concepts.

Relationship to scheduled issuance:

- Scheduled issuance under Interpretation A is 209,999,999.8845 FBT.
- The validation limit is 210,000,000 FBT.
- The difference is 0.1155 FBT, or 11,550,000 satoshis.

Current mismatches:

- The global helper would reject a valid Fairbit amount above 21 million FBT.
- Legacy and no-chain paths still use the global default.
- The IPC schema constant still uses the global value.
- The GUI contains a stale 21-million label.
- The functional test framework uses the global value.

Proposed architecture:

- Keep the global `MAX_MONEY` as the Bitcoin default.
- Use chain-specific `nMaxMoney` and `Consensus::MonetaryRules` for Fairbit.
- Migrate or verify every remaining caller.

Compatibility implications:

- Bitcoin networks remain unchanged.
- Fairbit test chains can represent and validate amounts up to 210 million FBT.
- Wallets and RPC can parse amounts up to the approved maximum when chain context exists.
- IPC and GUI require separate review before production use.

Future test requirements:

- Exact maximum accepted.
- Maximum plus one rejected.
- Negative and overflow cases.
- Cross-chain rejection and acceptance.
- Wallet and RPC parsing.
- Serialization and JSON round-trip.

OWNER DECISION: PENDING

## 25. Owner Decision D4D-003 — Test-Network Disposition

Decision: D4D-003.
Question: What shall be the disposition of the provisional Fairbit test-network settings?

Current provisional settings:

- 500 FBT initial subsidy, equal to 50,000,000,000 satoshis.
- 210,000-block halving interval.
- 600-second target spacing.
- 210,000,000 FBT monetary maximum.

Intended production settings:

- 100 FBT initial subsidy, equal to 10,000,000,000 satoshis.
- 1,050,000-block halving interval.
- 60-second target spacing.
- 210,000,000 FBT monetary maximum, subject to D4D-002.

Isolation findings:

- The provisional values are confined to `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST`.
- Bitcoin chains use Bitcoin values.
- The default `Consensus::Params` values remain Bitcoin values.
- No production Fairbit chain type exists.
- The current Fairbit genesis blocks use zero reward and depend on the current chain parameters.

Safe to remain during development:

- Yes, if the owner approves that disposition.
- The values are explicit in the Fairbit chain classes.
- They do not alter Bitcoin chains.

Effect on production consensus architecture:

- The disposition affects how test and production chains are separated.
- It does not by itself determine the production subsidy or MAX_MONEY.
- It must be decided separately from D4D-001 and D4D-002.

Need for a separate test-network policy:

- Yes. A formal policy should define which values are test-only and which are production.
- The policy should prevent accidental reuse of provisional values in a production chain class.

Recommended disposition:

- Keep the provisional values for the existing isolated Fairbit testnet and regtest until an explicit owner decision changes them.
- Do not treat them as production values.
- Create production parameters in a later authorized phase.
- Do not delete or alter the current settings in Phase D.4D.

OWNER DECISION: PENDING

## 26. Consensus and Application Risk Register

| ID | Risk | Likelihood | Impact | Evidence | Mitigation | Owner decision required? |
|---|---|---|---|---|---|---|
| R-01 | Global `MAX_MONEY` remains at 21 million FBT | Medium | Critical | `src/consensus/amount.h:26` | Keep as Bitcoin default; use chain-specific limit for Fairbit | No |
| R-02 | A caller uses the global helper in a Fairbit context | Medium | High | `src/bitcoin-tx.cpp:564`; `src/rpc/util.cpp:119,129`; `src/util/moneystr.cpp:47` | Audit and migrate all callers; add tests | No |
| R-03 | Chain-specific `nMaxMoney` is not consumed by every relevant path | Medium | High | `src/wallet/wallet.cpp:3016` fallback; `src/script/sign.h:66-67,134`; `src/common/types.h:57` | Pass chain rules explicitly; review no-chain construction | No |
| R-04 | Transaction output inconsistency | Low in consensus | Critical | `src/consensus/tx_check.cpp:34-40` uses chain limit | Keep consensus path chain-aware; test all boundaries | No |
| R-05 | Aggregate output overflow | Low | Critical | Pre-add checks in `src/consensus/tx_check.cpp:39-40` and `src/primitives/transaction.cpp:98-108` | Keep pre-add checks; add overflow tests | No |
| R-06 | Fee validation inconsistency | Medium | High | `src/node/miner.cpp:287` lacks explicit range check | Add miner hardening and tests | No |
| R-07 | Coinbase validation inconsistency | Low in consensus | Critical | `src/validation.cpp:2602-2606` uses chain limit | Keep same rules; test subsidy plus fees | No |
| R-08 | Mining and validation disagreement | Low | High | Both use `GetBlockSubsidy` at `src/node/miner.cpp:190` and `src/validation.cpp:1834-1837` | Add template validity tests | No |
| R-09 | Wallet rejects valid amounts | Medium | High | Wallet uses chain rules when context exists | Test wallet above 21 million FBT | No |
| R-10 | RPC rejects valid amounts | Medium | High | RPC callers pass chain limits in inspected code | Test RPC parsing above 21 million FBT | No |
| R-11 | GUI formatting or entry limitations | Medium | Medium | `src/qt/forms/overviewpage.ui:195,221` stale label; GUI not built | Fix label and unit text; build and test GUI | No |
| R-12 | Hard-coded Bitcoin monetary assumptions | Medium | Medium | `src/policy/feerate.h` `CURRENCY_UNIT`; `src/qt/forms/overviewpage.ui` | Classify and migrate as needed | No |
| R-13 | Test-network and production parameter leakage | Medium | High | Provisional values in `src/kernel/chainparams.cpp:698-701,791-794` | Formal test-network policy; separate production class | Yes, D4D-003 |
| R-14 | Incorrect height convention | Medium | Critical | Formula difference changes total by 10,000,000,000 satoshis | Approve D4D-001 before implementation | Yes, D4D-001 |
| R-15 | Incorrect halving boundary | Medium | Critical | Boundaries differ by one block between interpretations | Approve D4D-001 and add boundary tests | Yes, D4D-001 |
| R-16 | Genesis subsidy ambiguity | Low | High | Genesis reward is zero in Fairbit chains | Document and test genesis | No |
| R-17 | Incomplete monetary regression coverage | High | High | No production schedule tests exist | Implement future test matrix | No |
| R-18 | Consensus disagreement between independent nodes | Medium | Critical | Convention and limit must be exact | Freeze specification and test vectors | Yes, D4D-001 and D4D-002 |
| R-19 | Production implementation before owner approval | Low | Critical | All three decisions pending | Stop at documentation phase | Yes, all three |
| R-20 | IPC schema mismatch if IPC is enabled | Medium | High | `src/ipc/capnp/mining.capnp:15`; `src/ipc/test/ipc_tests.cpp:29` | Design IPC limit handling before enabling IPC | No |

Critical risks are R-01, R-04, R-05, R-07, R-14, R-15, R-18 and R-19. R-01 is critical because the global helper would reject valid Fairbit amounts if it were used in a Fairbit context. R-19 is critical because implementation before approval would violate the phase boundary.

## 27. Implementation Readiness Gate

Status: BLOCKED.

Evaluation:

1. Height convention approval: BLOCKED by pending D4D-001.
2. MAX_MONEY approval: BLOCKED by pending D4D-002.
3. Global versus chain-specific validation architecture: The inspected consensus architecture is coherent and supports Option 2. The architecture is not formally approved for implementation.
4. Transaction output validation: Conditionally sound in consensus. Requires production tests and review of non-consensus callers.
5. Aggregate amount validation: Conditionally sound. Candidate limit fits safely in `int64_t`.
6. Fee validation: Conditionally sound in consensus. Miner fee accumulation needs hardening.
7. Coinbase validation: Conditionally sound. Production schedule is not implemented.
8. Mining consistency: Blocked by missing production parameters and pending owner decisions.
9. Wallet compatibility: Conditionally compatible with chain context. No-chain fallback and legacy defaults need review.
10. RPC compatibility: Conditionally compatible. Single-argument overloads and offline tools remain.
11. GUI compatibility: Not verified. Source appears chain-aware, but the GUI is not built, the stale label remains, and unit text is Bitcoin-specific.
12. Test-network disposition: BLOCKED by pending D4D-003.
13. Test coverage: BLOCKED by missing production values and missing production tests.
14. Independent auditability: BLOCKED by pending decisions and missing frozen specification.

Technical readiness and owner authorization are separate. The technical evidence supports a chain-specific architecture. The owner has not authorized implementation. Therefore the overall status is BLOCKED, and production implementation is not authorized.

## 28. Consolidated Owner Decision Sheet

| Decision ID | Decision | Recommendation | Owner decision |
|---|---|---|---|
| D4D-001 | Subsidy height convention | Interpretation A | APPROVED BY OWNER (2026-12-19) |
| D4D-002 | Final MAX_MONEY | `210,000,000 * COIN` | PENDING |
| D4D-003 | Provisional test-network disposition | Keep provisional values isolated; separate production parameters later | PENDING |

This sheet is a review document. It is not an approval record. It does not rewrite Phase C, D.4A, or D.4B. No decision is marked approved.

## 29. Future Implementation Sequence

The following sequence is proposed for a future authorized phase. It is not authorized now.

1. Owner reviews and decides D4D-001.
2. Owner reviews and decides D4D-002.
3. Owner reviews and decides D4D-003.
4. Freeze the production monetary specification and independent test vectors.
5. Create a production chain type and production parameters in a separate authorized phase.
6. Implement the approved height convention and subsidy values.
7. Set production `nMaxMoney` to the approved value.
8. Migrate or verify all legacy, IPC, GUI, and no-chain callers.
9. Add the future test matrix from Section 21.
10. Run consensus, wallet, RPC, GUI, and functional tests.
11. Obtain independent audit review.
12. Only then consider production implementation authorization.

No step in this sequence is executed by Phase D.4D.

## 30. Explicit Non-Implementation Declaration

Phase D.4D did not modify:

- `MAX_MONEY`.
- `MoneyRange()`.
- `nMaxMoney`.
- `CAmount`.
- `COIN`.
- `CENT`.
- Block subsidy calculations.
- Halving parameters.
- Chain parameters.
- Genesis parameters.
- Network identity.
- Consensus activation.
- Transaction validation.
- Coinbase validation.
- Mining.
- Wallet.
- RPC.
- GUI.
- IPC.
- Tests.
- Build configuration.

Phase D.4D did not implement a proposed architecture. It did not create test files. It did not create permanent calculation scripts. It did not modify historical reports. It did not modify existing approval records. It did not create additional decision registers. It did not generate a production genesis. It did not begin ASERT implementation. It did not change the branch or HEAD. It did not stage, commit, or push.

## 31. Final Repository Verification

Final verification was performed after report creation.

| Check | Result |
|---|---|
| Report exists | `fairbit-docs/PHASE_D4D_MONETARY_VALIDATION_ARCHITECTURE_AND_OWNER_DECISION_REVIEW.md` |
| Required sections | 31 of 31 present |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin | `https://github.com/mindweaverraw/fairbit.git` |
| Modified tracked files | 82 before and 82 after |
| Untracked entries | 59 before and 60 after |
| Staged files | 0 |
| Tracked diff stat | 82 files changed, 678 insertions(+), 189 deletions(-) |
| `git diff --check` | Exit 0 |
| Zero-byte root file `5` | Size 0, mtime 1797513982 |
| Existing untracked files | Preserved; hashes match the baseline snapshot |
| Temporary files | `/tmp/d4d_*_before.txt` removed after comparison |
| New untracked file | Only the D4D report |

All three owner decisions remain pending. Recommendations are not presented as approvals. Production implementation remains unauthorized.

PHASE D.4D: MONETARY VALIDATION ARCHITECTURE AUDIT COMPLETE — THREE OWNER DECISIONS PENDING — PRODUCTION IMPLEMENTATION NOT AUTHORIZED.
