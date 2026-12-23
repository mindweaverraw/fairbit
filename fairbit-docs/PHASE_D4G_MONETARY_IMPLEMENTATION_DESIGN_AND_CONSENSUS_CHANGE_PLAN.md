# FAIRBIT — PHASE D.4G
# MONETARY IMPLEMENTATION DESIGN AND CONSENSUS CHANGE PLAN

**Status:** Planning and architecture audit only. Implementation is NOT authorized.
**Date:** 2026-12-19.
**Repository:** `/home/fairbitdev/projects/fairbit`
**Branch:** `fairbit`
**HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Origin:** `https://github.com/mindweaverraw/fairbit.git`

## 1. Executive Summary

Phase D.4G produces a technical blueprint for the future implementation of the four owner-approved monetary decisions. It inspects the current repository, verifies source facts and line numbers, reconciles historical reports, and proposes a staged future implementation plan. It does not modify any source, test, configuration, or documentation already present, and it does not authorize implementation.

The four approved decisions are:

- D4D-001: Subsidy height convention — Interpretation A.
- D4D-002A: Maximum supply — 210,000,000 FBT (21,000,000,000,000,000 satoshis).
- D4D-002B: Monetary validation architecture — Option 2, chain-specific.
- D4D-003: Test-network disposition — Option A, preserve the provisional test profile separately.

Each decision has the status: `OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED`.

Key verified findings:

- The existing architecture can express the approved Fairbit limit without changing Bitcoin's global default. `Consensus::MonetaryRules` already carries a per-chain `max_money` field (`src/consensus/monetary.h:30-34`), built by `Consensus::Params::GetMonetaryRules()` (`src/consensus/params.h:133-135`).
- The global `MAX_MONEY` is `21'000'000 * COIN` = `2,100,000,000,000,000` satoshis (`src/consensus/amount.h:26`). It remains the Bitcoin default and must not change.
- Fairbit test chains already set `nMaxMoney = 210'000'000 * COIN` (`src/kernel/chainparams.cpp:699,792`) and `FAIRBIT_ELIGIBLE_BLOCKS` (`src/kernel/chainparams.cpp:701,794`). The existing test values are provisional: 500 FBT initial subsidy and 210,000-block halving interval.
- Consensus validation (`src/consensus/tx_check.cpp:34-40`, `src/consensus/tx_verify.cpp:191-211`, `src/validation.cpp:2534-2538,2602-2606`) already uses chain-specific `MonetaryRules`.
- `GetBlockSubsidy` (`src/validation.cpp:1834-1837`) delegates to `MonetaryRules::GetSubsidy`. Mining (`src/node/miner.cpp:190`) and block validation (`src/validation.cpp:2602-2606`) call the same function, so they agree by construction.
- Several non-consensus or legacy paths still default to global `MAX_MONEY`: `src/rpc/util.cpp:119,129`, `src/bitcoin-tx.cpp:564`, `src/util/moneystr.cpp:47`, `src/script/sign.h:66-67,134`, `src/common/types.h:57`, `src/wallet/wallet.cpp:3016`, `src/wallet/scriptpubkeyman.h:136,389`, `src/ipc/capnp/mining.capnp:15`, `src/ipc/test/ipc_tests.cpp:29`.
- The miner accumulates fees at `src/node/miner.cpp:287` (`nFees += entry.GetFee()`) with no explicit range check. Consensus validates the accumulated fee at `src/validation.cpp:2534-2538`.
- The GUI source contains a stale label `21 000 000.00000000 BTC` at `src/qt/forms/overviewpage.ui:195,221` and its balance display uses chain rules at `src/qt/bitcoinunits.cpp:229`, but GUI is not built (`BUILD_GUI=OFF`).
- IPC is not built (`ENABLE_IPC=OFF`) and its schema constant matches Bitcoin's global limit.
- No production `ChainType::FAIRBIT` exists. Production genesis, activation, and difficulty remain out of scope.

Independent calculation confirmed the Interpretation A schedule: 34 nonzero eras, total scheduled subsidy 20,999,999,988,450,000 satoshis (209,999,999.8845 FBT), residual 11,550,000 satoshis (0.1155 FBT) below the 210,000,000 FBT maximum.

## 2. Plain-Language Explanation

Fairbit has agreed four money rules.

1. Block reward. Block 0 pays nothing. Block 1 through block 1,050,000 each pay 100 FBT. Block 1,050,001 pays 50 FBT. The reward halves again every 1,050,000 blocks. The last block that pays anything is block 35,700,000; from block 35,700,001 the reward is zero.
2. Maximum money. The largest valid amount in Fairbit is 210,000,000 FBT. The total that mining will create is 209,999,999.8845 FBT. The small gap (0.1155 FBT) is deliberate headroom, not missing supply.
3. How to check the limit. Bitcoin keeps its own 21,000,000 limit. Fairbit keeps a separate 210,000,000 limit. The code must look up the active chain's limit instead of using one global number.
4. Test networks. The existing test networks keep their old test values (500 FBT start, 210,000-block halving, 600-second spacing). These are test values only. They are not production values.

The work now is a plan. No code is changed in this phase. Before any code changes, the owner must give a separate implementation authorization.

## 3. Phase Scope and Authorization Boundary

Phase D.4G is planning and architecture audit only. It creates exactly one new report. It does not change any file, test, build script, configuration, or governance record.

The four approvals are monetary policy approvals. They are not implementation authorization. The owner has not authorized source changes, consensus changes, test-network parameter changes, production network construction, genesis creation, activation changes, release, or launch.

Use `OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED` for each of the four decisions.

This phase does not resolve production protocol matters such as chain identity, genesis, ports, address prefixes, or difficulty. Section 21 lists these separate matters.

## 4. Repository Identity and Preservation Baseline

The repository identity and baseline were re-measured before report creation.

| Item | Verified value |
|---|---|
| Working directory | `/home/fairbitdev/projects/fairbit` |
| Git root | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin | `https://github.com/mindweaverraw/fairbit.git` |
| Modified tracked files | 82 |
| Untracked entries | 65 |
| Staged files | 0 |
| Tracked diff stat | 82 files changed, 678 insertions(+), 189 deletions(-) |
| `git diff --check` | Exit 0 |
| Root file `5` | Size 0, mtime 1797513982 |
| Target D.4G path | Did not exist before creation |

These values match the expected baseline from D.4F. The new D.4G report is the only attributable change.

## 5. Historical Report Review

All nine required documents were checked.

| Report | Status | Role in this phase |
|---|---|---|
| `PHASE_D3_1_FINAL_CLOSURE_REPORT.md` | Present | Prior closure; records known test limitations |
| `PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md` | Present | Preservation baseline history |
| `PHASE_D4_SCOPE_AND_IMPLEMENTATION_PLAN.md` | Present | Early D.4 scope definition |
| `PHASE_D4A_OWNER_DECISION_REGISTER.md` | Present | Original open-decision register |
| `PHASE_D4B_PRODUCTION_MONETARY_SPECIFICATION_OWNER_APPROVAL.md` | Present | Owner selected Option A direction; not implementation |
| `PHASE_D4C_FINAL_MONETARY_CONVENTION_AND_MAX_MONEY_DECISION_REVIEW.md` | Present | Calculated Interpretation A/B and 210M candidate |
| `PHASE_D4D_MONETARY_VALIDATION_ARCHITECTURE_AND_OWNER_DECISION_REVIEW.md` | Present | Architecture audit and Option 2 recommendation |
| `PHASE_D4E_OWNER_MONETARY_DECISIONS_AND_APPROVAL_RECORD.md` | Present | Decision record; contains historical pending statuses from before later approvals |
| `PHASE_D4F_CONSOLIDATED_OWNER_MONETARY_APPROVAL_AND_IMPLEMENTATION_READINESS_AUDIT.md` | Present | Consolidated approved state and readiness audit |

Reconciliation:

- D.4E was written before the final owner approvals. Its register shows pending statuses for D4D-002A, D4D-002B, and D4D-003. These are historical snapshots, not current status.
- D.4F records all four decisions as owner-approved and implementation not authorized.
- D.4B's "Option A selected" is the intended production direction. D.4C/D.4D are technical recommendations. The final authoritative approvals are the four decisions restated in this report.

Final and owner-approved: D4D-001, D4D-002A, D4D-002B, D4D-003.

Technical questions still open: legacy caller treatment, miner fee hardening, GUI/IPC design and verification, production-specific test coverage, detailed production chain design.

Separate protocol matters (outside D.4G): production chain identity, genesis, activation, difficulty/ASERT, ports, address prefixes, launch.

## 6. Consolidated Owner-Approved Monetary Decisions

| Decision ID | Subject | Owner Decision | Status | Implementation Authorization |
|---|---|---|---|---|
| D4D-001 | Subsidy height convention | Interpretation A | OWNER APPROVED | NOT AUTHORIZED |
| D4D-002A | Maximum supply | 210,000,000 FBT | OWNER APPROVED | NOT AUTHORIZED |
| D4D-002B | Monetary validation architecture | Option 2 — chain-specific | OWNER APPROVED | NOT AUTHORIZED |
| D4D-003 | Test-network disposition | Option A — preserve provisional profile | OWNER APPROVED | NOT AUTHORIZED |

### Approved production schedule under D4D-001

- `height <= 0` → subsidy 0.
- `height >= 1` → `era = (height - 1) / 1,050,000`; `subsidy = 10,000,000,000 >> era` satoshis.
- Initial subsidy 100 FBT. First halving at block 1,050,001. Last nonzero subsidy at 35,700,000. First zero at 35,700,001.

### Verified theoretical issuance

- Nonzero eras: 34.
- Total scheduled subsidy: 20,999,999,988,450,000 satoshis = 209,999,999.8845 FBT.
- Residual below maximum: 11,550,000 satoshis = 0.1155 FBT.

### Maximum permitted value versus theoretical issuance

The maximum permitted monetary value is the upper bound that consensus accepts for any amount (210,000,000 FBT). The theoretical issuance is how many satoshis the subsidy schedule creates over all time (209,999,999.8845 FBT). They are different concepts: the limit bounds every transaction, output sum, and fee; the schedule bounds subsidy creation. The limit is intentionally higher than the schedule.

## 7. Current Monetary Architecture

### Global Bitcoin defaults

| Item | Value | Source |
|---|---|---|
| `CAmount` | `int64_t` | `src/consensus/amount.h:12` |
| `COIN` | `100'000'000` | `src/consensus/amount.h:15` |
| `MAX_MONEY` | `21'000'000 * COIN` = `2,100,000,000,000,000` | `src/consensus/amount.h:26` |
| `MoneyRange()` | `nValue >= 0 && nValue <= MAX_MONEY` | `src/consensus/amount.h:27` |

### Chain-aware rules

- `Consensus::MonetaryRules` (`src/consensus/monetary.h:30-34`) holds `max_money`, `initial_subsidy`, `halving_interval`, and `schedule`.
- `MonetaryRules::MoneyRange` uses the field `max_money` (`src/consensus/monetary.h:36-39`).
- `MonetaryRules::IsValid` requires `max_money <= INT64_MAX / 2` and positive subsidy values (`src/consensus/monetary.h:41-54`).
- `MonetaryRules::GetSubsidy` implements `BITCOIN_HALVING` and `FAIRBIT_ELIGIBLE_BLOCKS` (`src/consensus/monetary.h:57-94`).
- `Consensus::Params` stores `nMaxMoney{MAX_MONEY}`, `nInitialSubsidy{50 * COIN}`, and `subsidy_schedule{BITCOIN_HALVING}` (`src/consensus/params.h:91,93,95,97`).
- `Consensus::Params::GetMonetaryRules()` constructs the value (`src/consensus/params.h:133-135`).

### Fairbit test-chain configuration

| Chain | Initial subsidy | Halving interval | Max money | Schedule | Spacing |
|---|---:|---:|---:|---|---:|
| FAIRBIT_TESTNET | 500 FBT | 210,000 | 210,000,000 FBT | FAIRBIT_ELIGIBLE_BLOCKS | 600 s |
| FAIRBIT_REGTEST | 500 FBT | 210,000 | 210,000,000 FBT | FAIRBIT_ELIGIBLE_BLOCKS | 600 s |

Sources: `src/kernel/chainparams.cpp:698-702,712` (testnet) and `:791-795,805` (regtest).

### Chain types

`src/util/chaintype.h` defines `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST`. No production `ChainType::FAIRBIT` exists.

Conclusion: the existing architecture can express the approved Fairbit limit without changing the global Bitcoin default. The remaining work is consistency in non-consensus and legacy paths and production configuration.

## 8. Source-Code Audit Findings

### A. Monetary primitives and overflow constraints

- `CAmount` is `int64_t`. Approved maximum `21,000,000,000,000,000` is well below `INT64_MAX = 9,223,372,036,854,775,807`.
- Two maxima sum to `42,000,000,000,000,000`, still below `INT64_MAX`.
- `IsValid` enforces `max_money <= INT64_MAX / 2`, satisfied with margin.
- Serialized output values are `CAmount` (64-bit signed); no format change is needed to express values up to the approved maximum. Bitcoin already permits values up to its own limit; the wire type width is unchanged.

### B. Transaction validation and call paths

- `CheckTransaction(tx, state, money)` (`src/consensus/tx_check.cpp:19-67`) checks each output against `money.max_money` at lines 34-35 (negative) and 37-38 (too large), and checks the aggregate with pre-addition arithmetic at lines 39-40.
- `CheckTxInputs(tx, state, inputs, nSpendHeight, money, txfee)` (`src/consensus/tx_verify.cpp:170-217`) checks input values using `money.MoneyRange` and pre-addition guards at lines 191-193. It computes output with `tx.GetValueOut(money.max_money)` at line 201 and validates the fee at lines 209-211.
- `CTransaction::GetValueOut(CAmount max_money)` (`src/primitives/transaction.cpp:98-109`) rejects negative, above-limit, and aggregate-overflow values using pre-addition checks and throws `std::runtime_error`.
- `ConnectBlock` calls `CheckTransaction` through block validation and calls `CheckTxInputs` with chain `money` (`src/validation.cpp:2525-2545`). Accumulated block fees are checked with `money.MoneyRange(txfee) || txfee > money.max_money - nFees` at lines 2534-2538.
- Coinbase value is checked against `nFees + GetBlockSubsidy(...)` at `src/validation.cpp:2602-2606`.
- Mempool and policy argument handling use chain `max_money` in `src/node/mempool_args.cpp:47` and `src/node/mining_args.cpp:67`.

No monetary limit is lost in these consensus-critical paths because `money` is passed explicitly.

### C. Mining and subsidy

- `GetBlockSubsidy` (`src/validation.cpp:1834-1837`) returns `consensusParams.GetMonetaryRules().GetSubsidy(nHeight)`.
- Mining computes `block_reward = nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())` at `src/node/miner.cpp:190`, so mining and validation share the same subsidy function.
- `BlockAssembler::AddToBlock` accumulates fees at `src/node/miner.cpp:287` (`nFees += entry.GetFee()`) without an explicit range check. Consensus checks accumulated fees at block connection, so a miner that overflows is a miner-side defect, not a consensus rule acceptance. Still, the miner should guard against overflow and against exceeding `max_money` to avoid constructing an invalid block.
- `src/node/miner.cpp:455` already reads chain `max_money` for the block-min-fee threshold.

### D. Wallet and RPC

- `src/wallet/wallet.cpp:3016` uses `chain ? chain->getMonetaryRules().max_money : MAX_MONEY`. This preserves Bitcoin legacy behaviour when chain context is absent, but a Fairbit wallet must always have chain context, and the fallback should be documented or hardened.
- Wallet helpers use chain rules: `src/wallet/receive.cpp:34,47,83,96,154`, `src/wallet/wallet.cpp:3037-3111`, `src/wallet/rpc/coins.cpp:572`, `src/wallet/rpc/spend.cpp:228,573`, `src/wallet/rpc/transactions.cpp:773`, and `src/wallet/scriptpubkeyman.h:136,389` (default parameter `MAX_MONEY`).
- `src/rpc/util.cpp:104-124` defines both single-argument overloads using `MAX_MONEY` and chain-aware overloads taking `max_money`. Production callers pass chain max: `src/rpc/rawtransaction_util.cpp:135,248,337`, `src/rpc/rawtransaction.cpp:225,707,1136,1235,1608,2027`, `src/rpc/mempool.cpp:130,145,383,1446,1454`, `src/rpc/blockchain.cpp:2063,2179,2223`, `src/wallet/rpc/spend.cpp`.
- `src/util/moneystr.cpp:47` `ParseMoney(string)` defaults to `MAX_MONEY`; the overload at lines 50-95 takes `max_money`.
- `src/bitcoin-tx.cpp:564` uses local `AmountFromValue` with global `MoneyRange(amount)`. This is a context-free offline tool and would reject valid Fairbit amounts above 21,000,000 FBT.
- Risk of rejecting valid Fairbit amounts: any path that uses the global default without chain context, such as `bitcoin-tx`, single-argument `AmountFromValue`, `ParseMoney(string)`, and `SignTransaction(..., max_money = MAX_MONEY)`.
- Risk of accepting invalid amounts: consensus paths are chain-bound and safe. Non-consensus tools that use `MAX_MONEY` would be stricter, not looser. No inspected path accepts above the chain maximum in consensus.

### E. GUI

- `src/qt/bitcoinunits.cpp:229` `maxMoney()` returns `Params().GetConsensus().GetMonetaryRules().max_money`, so the amount validator is chain-aware.
- `src/qt/forms/overviewpage.ui:195,221` contains hard-coded `21 000 000.00000000 BTC` placeholder labels. These are stale Bitcoin text and must be corrected for a production Fairbit GUI.
- GUI also uses the display unit `BTC` (`CURRENCY_UNIT` in `src/policy/feerate.h`). Fairbit naming and unit display need a separate decision and test.
- GUI is not built (`BUILD_GUI=OFF`). Source findings are not runtime verification. GUI correctness is UNVERIFIED.

### F. IPC and legacy paths

- `src/ipc/capnp/mining.capnp:15` defines `const maxMoney :Int64 = 2100000000000000;` (Bitcoin's limit).
- `src/ipc/test/ipc_tests.cpp:29` asserts `ipc::capnp::messages::MAX_MONEY == MAX_MONEY`.
- IPC is not built (`ENABLE_IPC=OFF`). IPC correctness is UNVERIFIED.
- `src/script/sign.h:66-67,134` default `max_money = MAX_MONEY`. Chain-aware RPC callers pass chain max; legacy callers keep Bitcoin default.
- `src/common/types.h:57` `SignOptions::max_money{MAX_MONEY}`.

### Usage classification summary

| Class | Where |
|---|---|
| 1. Consensus-critical | `tx_check.cpp`, `tx_verify.cpp`, `transaction.cpp`, `validation.cpp`, `consensus/monetary.h`, `params.h` |
| 2. Mining-critical | `node/miner.cpp`, `node/mining_args.cpp` |
| 3. Wallet/RPC transaction handling | `wallet/wallet.cpp`, `wallet/receive.cpp`, `wallet/rpc/*`, `rpc/util.cpp`, `rpc/rawtransaction*.cpp`, `rpc/mempool.cpp`, `rpc/blockchain.cpp`, `util/moneystr.cpp` |
| 4. GUI/user interface | `qt/bitcoinunits.cpp`, `qt/forms/overviewpage.ui`, `qt/transactionrecord.cpp`, `qt/transactiondesc.cpp`, `qt/psbtoperationsdialog.cpp` |
| 5. IPC/interface boundary | `ipc/capnp/mining.capnp`, `ipc/test/ipc_tests.cpp`, `interfaces/chain.h` |
| 6. Test-only | `test/monetary_tests.cpp`, `test/fairbit_tests.cpp`, `test/fuzz/*`, `test/util/setup_common.h` |
| 7. Bitcoin compatibility | Global `MAX_MONEY`, `MoneyRange`, Bitcoin chain params, Bitcoin subsidy |
| 8. Unrelated | FormatMoney display, JSON serialization, fee estimator floating point |

No global replacement of `MAX_MONEY` or `MoneyRange` is recommended.

## 9. Consensus Call-Path and Dependency Map

### Block validation path

1. `CheckBlock` → `CheckTransaction(tx, state, money)` (`src/consensus/tx_check.cpp`).
2. `ConnectBlock` → `Consensus::CheckTxInputs(tx, state, view, height, money, txfee)` (`src/validation.cpp`).
3. Accumulated fee check `money.MoneyRange(txfee) || txfee > money.max_money - nFees` (`src/validation.cpp:2534-2538`).
4. `blockReward = nFees + GetBlockSubsidy(height, consensus)` (`src/validation.cpp:2602`).
5. `coinbase_value_out = block.vtx[0]->GetValueOut(money.max_money)` and reject if greater than `blockReward` (`src/validation.cpp:2603-2606`).
6. `GetBlockSubsidy` → `Consensus::Params::GetMonetaryRules().GetSubsidy(height)` (`src/validation.cpp:1834-1837`, `src/consensus/params.h:133-135`, `src/consensus/monetary.h:57-94`).

Chain context enters through `const Consensus::Params&` and the derived `MonetaryRules`, which is passed down explicitly to transaction checks. No inspected consensus step calls the global `MoneyRange()`.

### Mining path

1. `BlockAssembler::CreateNewBlock` computes `block_reward = nFees + GetBlockSubsidy(...)` (`src/node/miner.cpp:190`).
2. Coinbase output is set to `block_reward` (`src/node/miner.cpp:191`).
3. Fees are accumulated in `AddToBlock` (`src/node/miner.cpp:287`), without a range check.
4. `TestBlockValidity` can run at the end of block construction (`src/node/miner.cpp:239`).

### Context propagation risk points

- `src/wallet/wallet.cpp:3016`: fallback to `MAX_MONEY` if `chain` is null.
- `src/script/sign.h:66-67,134`: default `MAX_MONEY`.
- `src/common/types.h:57`: default `MAX_MONEY`.
- `src/rpc/util.cpp:117-129`: single-argument overload defaults.
- `src/util/moneystr.cpp:45-48`: default `ParseMoney`.
- `src/bitcoin-tx.cpp:557-567`: context-free offline tool.
- `src/ipc/capnp/mining.capnp:15`: fixed schema constant.
- `src/wallet/scriptpubkeyman.h:136,389`: default parameter.

## 10. Mining and Subsidy Design

Current state:

- `GetBlockSubsidy` (`src/validation.cpp:1834-1837`) delegates to `MonetaryRules::GetSubsidy`.
- Both mining (`src/node/miner.cpp:190`) and validation (`src/validation.cpp:2602`) use that function. They agree for any given `Consensus::Params`.
- The Fairbit branch in `GetSubsidy` already implements Interpretation A for any `halving_interval` and `initial_subsidy` supplied in `MonetaryRules`.

Proposed future design (for a separately authorized phase):

1. Add a production Fairbit chain type and parameters with `nInitialSubsidy = 100 * COIN`, `nSubsidyHalvingInterval = 1,050,000`, `nMaxMoney = 210'000'000 * COIN`, `subsidy_schedule = FAIRBIT_ELIGIBLE_BLOCKS`, and production target spacing of 60 seconds. This is a design requirement, not an implementation in D.4G.
2. Keep the existing `GetSubsidy` integer logic frozen. Add explicit test vectors for the approved production values.
3. Harden miner fee accumulation in `BlockAssembler::AddToBlock` (`src/node/miner.cpp:287`): before adding, check `entry.GetFee()` is in range and `nFees <= money.max_money - entry.GetFee()`, or reject the chunk. This prevents overflow and prevents building a coinbase that exceeds `max_money`. Mandatory for a production miner, optional for consensus safety because consensus re-checks accumulated fees.
4. Ensure the coinbase reward construction is bounded by `money.max_money` and that `nFees + subsidy` cannot overflow. With approved parameters the values are far below `INT64_MAX`, but the check should be explicit.
5. Ensure the "miner does not include unbounded fees" rule remains consistent with validation. Mining and validation must call the same `GetBlockSubsidy` and share the same `MonetaryRules`.

Consensus risk: low for existing test schedule; high for production if parameters or schedule enum are wrong. Compatibility risk: changing `GetSubsidy` would affect all chains, so it should not change. Only parameters and explicit range hardening should change.

## 11. Wallet and RPC Design

Current state:

- Chain-aware wallet paths use `chain->getMonetaryRules().max_money`.
- `src/wallet/wallet.cpp:3016` falls back to `MAX_MONEY` when no chain context exists.
- RPC has both global-default and chain-aware overloads. Production RPC callers pass chain max.
- `ParseMoney(string)` and `AmountFromValue(Value)` default to Bitcoin's limit.

Proposed future design:

1. Keep chain-aware overloads as the primary path. Continue to pass `GetMonetaryRules().max_money` from production callers.
2. Audit every wallet and RPC call site that uses a default or fallback. Document each one. For a production Fairbit wallet, verify that chain context is always present. If a path can run without chain context in a Fairbit binary, consider failing closed instead of falling back to Bitcoin's limit. This is a design decision for the owner and the implementation phase.
3. Add tests that a Fairbit wallet and RPC accept and format amounts above 21,000,000 FBT up to 210,000,000 FBT, and reject one satoshi above.
4. Decide the fate of the single-argument `AmountFromValue`, `ParseFeeRate`, `ParseMoney`, and `SignTransaction` defaults. They are Bitcoin-compatible legacy helpers. They should not be globally changed. Keep them for Bitcoin compatibility and ensure Fairbit callers use the chain-aware overloads.
5. Ensure `FormatMoney` and `ValueFromAmount` remain exact integer formatting. They are not bounded by `MAX_MONEY` and need no change.

Consensus risk: none (wallet/RPC are not consensus). Compatibility risk: changing defaults could break Bitcoin behaviour, so avoid global changes. Risk of rejecting valid Fairbit amounts if any Fairbit path uses a default.

## 12. GUI and IPC Design

### GUI

Current state:

- `src/qt/bitcoinunits.cpp:229` uses chain `max_money`.
- `src/qt/forms/overviewpage.ui:195,221` have stale `21 000 000.00000000 BTC` labels.
- Display unit is `BTC` (`src/policy/feerate.h` `CURRENCY_UNIT`).
- GUI is not built (`BUILD_GUI=OFF`).

Proposed future design:

1. Replace stale placeholder labels with values derived at runtime or neutral text. Do not hard-code 21 million or 210 million.
2. Make balance and amount entry use chain `max_money` (mostly already true).
3. Decide Fairbit display-unit naming (for example `FBT` versus `BTC`). This is a separate UI/product decision, not part of the four monetary decisions.
4. Build and test GUI in an authorized phase. Source inspection alone is not verification. GUI correctness is currently UNVERIFIED.

### IPC

Current state:

- `src/ipc/capnp/mining.capnp:15` defines `maxMoney = 2100000000000000` (Bitcoin limit).
- `src/ipc/test/ipc_tests.cpp:29` asserts the schema constant equals global `MAX_MONEY`.
- IPC is not built (`ENABLE_IPC=OFF`).

Proposed future design:

1. Decide whether the IPC schema carries a monetary limit at all, or whether the node process enforces the limit using chain context.
2. If a schema constant is kept for Bitcoin compatibility, clarify its role and do not use it as a Fairbit chain limit.
3. If Fairbit uses IPC, ensure IPC messages carry chain-aware limits or that the node applies chain rules. Add tests.
4. Build and test IPC with capnp in an authorized phase. IPC correctness is currently UNVERIFIED.

## 13. Proposed Source-File Disposition

| File | Disposition | Reason |
|---|---|---|
| `src/consensus/amount.h` | Expected to remain unchanged | Global Bitcoin default must not change |
| `src/consensus/monetary.h` | Expected to remain unchanged (verify tests) | Already implements chain rules and Interpretation A |
| `src/consensus/params.h` | Expected to remain unchanged | Already has fields and `GetMonetaryRules()` |
| `src/consensus/tx_check.cpp` | Expected to remain unchanged | Already chain-aware |
| `src/consensus/tx_verify.cpp` | Expected to remain unchanged | Already chain-aware |
| `src/primitives/transaction.cpp` | Expected to remain unchanged | Already takes explicit `max_money` |
| `src/validation.cpp` | Expected to remain unchanged | Already chain-aware |
| `src/kernel/chainparams.cpp` | Expected to require changes | Add production Fairbit chain parameters (separate approval) |
| `src/util/chaintype.h` | Expected to require changes | Add production `ChainType::FAIRBIT` (separate approval) |
| `src/node/miner.cpp` | May require changes | Fee accumulation hardening and explicit bounds |
| `src/rpc/util.cpp` | Expected to remain unchanged (audit callers) | Keep global defaults for Bitcoin; confirm Fairbit callers pass chain max |
| `src/rpc/rawtransaction.cpp` | Expected to remain unchanged | Already chain-aware |
| `src/rpc/rawtransaction_util.cpp` | Expected to remain unchanged | Already chain-aware |
| `src/rpc/mempool.cpp` | Expected to remain unchanged | Already chain-aware |
| `src/rpc/blockchain.cpp` | Expected to remain unchanged | Already chain-aware |
| `src/wallet/wallet.cpp` | May require changes | Review no-chain fallback at line 3016 |
| `src/wallet/scriptpubkeyman.h` | May require changes | Default `MAX_MONEY` parameters |
| `src/wallet/receive.cpp` | Expected to remain unchanged | Already chain-aware |
| `src/util/moneystr.cpp` | Expected to remain unchanged | Keep global default; chain-aware overload exists |
| `src/bitcoin-tx.cpp` | May require changes | Offline tool uses global limit; decide chain-aware or documented Bitcoin-only |
| `src/script/sign.h` | Expected to remain unchanged (or add explicit doc) | Default is Bitcoin compatibility; callers pass chain max |
| `src/common/types.h` | Expected to remain unchanged (or add explicit doc) | Default is Bitcoin compatibility |
| `src/qt/bitcoinunits.cpp` | Expected to remain unchanged | Already chain-aware |
| `src/qt/forms/overviewpage.ui` | Expected to require changes | Stale 21-million BTC labels |
| `src/qt/*` | May require changes | Display-unit naming and verification |
| `src/ipc/capnp/mining.capnp` | May require changes | Decide limit-carrying design |
| `src/ipc/test/ipc_tests.cpp` | May require changes | Schema assertion if schema changes |
| `src/test/monetary_tests.cpp` | Test file to add/update | Add production schedule and max tests |
| `src/test/fairbit_tests.cpp` | Test file to add/update | Production chain and regression tests |
| `src/test/fuzz/*` | May require updates | Add coverage if fuzzing is enabled |
| `test/functional/*` | Test files to add | Wallet/RPC/mining integration tests |

## 14. Detailed Future Implementation Design

The following are proposed changes for a separately authorized phase. No change is made now.

### Design item 1: Production chain parameters

- File: `src/kernel/chainparams.cpp`; `src/util/chaintype.h`.
- Current: only `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST` have Fairbit monetary values.
- Future: add a production Fairbit chain class with `nInitialSubsidy = 100 * COIN`, `nSubsidyHalvingInterval = 1,050,000`, `nMaxMoney = 210'000'000 * COIN`, `subsidy_schedule = FAIRBIT_ELIGIBLE_BLOCKS`, target spacing 60 seconds. Requires owner approval for chain identity, genesis, ports, address prefixes.
- Chain context: yes, per-chain `Consensus::Params`.
- Consensus risk: critical.
- Tests: parameters, subsidy boundaries, isolation from test values.
- Mandatory when production is authorized.

### Design item 2: Freeze subsidy implementation

- File: `src/consensus/monetary.h`.
- Current: `GetSubsidy` implements Interpretation A for `FAIRBIT_ELIGIBLE_BLOCKS`.
- Future: no logic change; add compile-time or test vectors for the approved production values. Ensure the function stays integer-only.
- Consensus risk: critical if changed; none if frozen.
- Tests: full schedule vectors and total issuance.
- Mandatory to verify, no code change expected.

### Design item 3: Miner fee accumulation hardening

- File: `src/node/miner.cpp`; `BlockAssembler::AddToBlock` around line 287.
- Current: `nFees += entry.GetFee()` with no explicit bound.
- Future: before adding, require `entry.GetFee() >= 0`, `entry.GetFee() <= money.max_money`, and `nFees <= money.max_money - entry.GetFee()`. Skip or fail the chunk if not satisfied. Obtain `money` from chain consensus.
- Chain context: yes, via `chainparams.GetConsensus().GetMonetaryRules()`.
- Consensus risk: none (miner-side).
- Compatibility risk: low.
- Tests: overflow boundary and excessive-fee chunk.
- Mandatory for production miner; recommended regardless.

### Design item 4: Wallet fallback review

- File: `src/wallet/wallet.cpp:3016`.
- Current: fallback to `MAX_MONEY` when `chain` is null.
- Future: keep Bitcoin legacy behaviour where no chain exists, but ensure Fairbit wallet always has chain context; add a test and a comment. Optionally fail closed in Fairbit contexts. This is a design choice requiring owner/maintainer confirmation.
- Consensus risk: none.
- Tests: wallet load and amount handling with and without chain context.
- Conditional on wallet design.

### Design item 5: Offline tool policy

- File: `src/bitcoin-tx.cpp:557-567`.
- Current: `AmountFromValue` uses global `MoneyRange`.
- Future: decide whether `bitcoin-tx` remains Bitcoin-default or becomes chain-aware (for example accept a chain option). Do not silently change its default. Document the behaviour.
- Consensus risk: none.
- Tests: offline tool amount parsing.
- Conditional; requires design decision.

### Design item 6: GUI labels and unit

- File: `src/qt/forms/overviewpage.ui:195,221`; `src/qt/bitcoinunits.cpp`.
- Current: stale `21 000 000.00000000 BTC` labels; chain-aware max.
- Future: remove hard-coded Bitcoin labels; confirm display unit naming for Fairbit; build and test GUI.
- Consensus risk: none.
- Tests: GUI amount entry and display.
- Mandatory before a production GUI, conditional on GUI scope.

### Design item 7: IPC monetary handling

- File: `src/ipc/capnp/mining.capnp`; `src/ipc/test/ipc_tests.cpp`.
- Current: fixed schema constant equals Bitcoin global limit; IPC not built.
- Future: decide how chain limits cross the IPC boundary; avoid using Bitcoin constant as Fairbit limit; add tests.
- Consensus risk: none if node enforces chain rules.
- Tests: IPC mining and validation tests.
- Conditional on IPC scope.

### Design item 8: Test additions

- Files: `src/test/monetary_tests.cpp`, `src/test/fairbit_tests.cpp`, `test/functional/*`.
- Future: add the test matrix from section 16.
- Consensus risk: none.
- Mandatory for implementation acceptance.

## 15. Migration and Compatibility Assessment

### Serialization

Transaction and block amount fields use `CAmount` (`int64_t`). Bitcoin already permits 64-bit signed amounts. The approved Fairbit maximum fits in the same type. No wire-format change is required. No amount-width change is required.

### Wallet databases

Wallet databases store amounts as 64-bit values. No schema change is needed for values up to the approved maximum. Verify that any serialized wallet amount checks use chain limits, not only Bitcoin's limit.

### RPC and JSON

Amounts are represented as decimal strings or numbers parsed with 8 decimals and checked against chain `max_money`. No format change is required. Ensure all RPC amount parsing uses chain-aware limits.

### GUI

Formatting uses integer satoshi arithmetic. No data-format change. Labels need correction. Display unit naming needs a decision.

### IPC

The schema constant currently equals Bitcoin's global limit. If IPC messages carry amounts, decide whether to use chain-specific limits or let the node validate. This is a design change, not a serialization change.

### Test networks and fixtures

Existing tests use provisional values (500 FBT, 210,000-block halving) in `src/test/monetary_tests.cpp` (for example `FAIRBIT_MAX_MONEY`, `FAIRBIT_INITIAL_SUBSIDY`, `FAIRBIT_HALVING_INTERVAL`, `FAIRBIT_TOTAL_ISSUANCE = 20'999'999'996'850'000`). New tests for the approved production values are needed. Existing tests must continue to pass for the provisional profile.

### Incompatibilities between provisional and production policy

- Subsidy: 500 FBT → 100 FBT and 210,000 → 1,050,000 blocks. This changes test-chain behaviour only if test chains are changed; D4D-003 says keep test chains unchanged.
- Target spacing: 600 s → 60 s is a production matter and also affects difficulty, which is out of scope here.
- No live-chain migration is proposed. Production does not exist yet. Production genesis is out of scope.

### Change classification

| Change | Class |
|---|---|
| Production chain params and chain type | Consensus + configuration |
| Miner fee hardening | Non-consensus mining application |
| Wallet fallback review | Non-consensus application |
| RPC caller audit | Non-consensus application |
| GUI labels | Non-consensus UI |
| IPC design | Non-consensus interface |
| Tests | Test-only |
| Spec and docs | Documentation |
| Existing test-chain parameters | Do not change under D4D-003 |

## 16. Comprehensive Test Matrix

| Group | Test objective | Expected result | Location | Automated | Dependencies | Acceptance gate |
|---|---|---|---|---|---|---|
| Subsidy: negative height | `GetBlockSubsidy(-1)` | 0 | `monetary_tests.cpp` | Yes | Production rules fixture | Mandatory |
| Subsidy: height 0 | `GetBlockSubsidy(0)` | 0 | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Subsidy: height 1 | `GetBlockSubsidy(1)` | 100 FBT | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Subsidy: 1,050,000 | Last pre-halving block | 100 FBT | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Subsidy: 1,050,001 | First halving block | 50 FBT | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Subsidy: 2,100,000 / 2,100,001 | Later halving boundary | 50 / 25 FBT | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Subsidy: 35,700,000 | Last nonzero block | 1 satoshi | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Subsidy: 35,700,001 | First zero block | 0 | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Subsidy: large height | Beyond final era | 0 | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Subsidy: total issuance | Sum over 34 eras | 20,999,999,988,450,000 | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Range: zero | `MoneyRange(0)` | true | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Range: 1 satoshi | `MoneyRange(1)` | true | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Range: max | `MoneyRange(21e15)` | true | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Range: max+1 | `MoneyRange(21e15+1)` | false | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Range: negative | `MoneyRange(-1)` | false | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Output: single max / max+1 | `CheckTransaction` | accept / reject | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Output: aggregate near max | Two/three outputs | accept at max, reject above | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Overflow: many large outputs | Pre-addition guard | reject without overflow | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Fee: boundary | `CheckTxInputs` fee bounds | accept within, reject above | `monetary_tests.cpp` | Yes | Coins fixture | Mandatory |
| Coinbase: boundary | `ConnectBlock` coinbase check | accept correct, reject excessive | Unit/functional | Yes | Chain fixture | Mandatory |
| Chain context: Fairbit | Fairbit rules | accept up to Fairbit max | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Chain context: Bitcoin | Bitcoin rules | unchanged Bitcoin behaviour | Existing Bitcoin tests | Yes | Fixture | Mandatory |
| Chain context: test network | Provisional rules | unchanged provisional schedule | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Chain context: legacy helper | Global `MoneyRange` | Bitcoin limit unchanged | `monetary_tests.cpp` | Yes | None | Mandatory |
| Isolation: no leakage | Fairbit max rejected by Bitcoin; Bitcoin limit accepted by Fairbit | true | `monetary_tests.cpp` | Yes | Fixture | Mandatory |
| Mining: subsidy | Mining template subsidy | equals validation subsidy | Miner unit/functional | Yes | Chain fixture | Mandatory |
| Mining: excessive coinbase | Build invalid coinbase | rejected by validation | Unit | Yes | Chain fixture | Mandatory |
| Mining: fee accumulation overflow | Many high fees | miner guards, no overflow | Miner unit | Yes | Fixture | Mandatory |
| Wallet: amounts near max | Wallet accepts valid Fairbit amounts | correct | Wallet functional | Yes | Regtest | Mandatory if wallet changed |
| RPC: amounts near max | RPC accepts/rejects correctly | correct | Functional/unit | Yes | Chain params | Mandatory if RPC changed |
| GUI: amount entry/display | Chain-aware display and validation | correct | GUI tests | Yes if built | GUI build | Mandatory if GUI in scope |
| IPC: monetary handling | Chain rules across IPC | correct | IPC tests | Yes if built | capnp | Mandatory if IPC in scope |
| Regression: Bitcoin suite | No change in Bitcoin behaviour | pass | Existing suite | Yes | Build | Mandatory |
| Regression: Fairbit suite | Existing provisional tests pass | pass | `fairbit_tests`, `monetary_tests` | Yes | Build | Mandatory |
| Functional: mempool/block | Valid/invalid blocks and txs | pass | `test/functional` | Yes | Regtest | Mandatory |
| Precision: JSON/display | 8-decimal formatting | exact | Unit | Yes | None | Mandatory |

No tests were executed in Phase D.4G except a read-only Python arithmetic check of the production schedule.

## 17. Implementation Work Breakdown

A staged programme is proposed. Each stage needs separate owner authorization before it starts.

### Stage 1: Monetary architecture preparation

- Scope: finalize specification, audit remaining callers, decide legacy-tool and fallback policies.
- Areas: `src/consensus/*`, `src/rpc/util.cpp`, `src/util/moneystr.cpp`, `src/wallet/wallet.cpp`, `src/bitcoin-tx.cpp`, `src/script/sign.h`, `src/common/types.h`.
- Dependencies: none beyond approvals.
- Risks: missed caller; ambiguity in legacy policy.
- Tests: caller inventory tests and unit tests.
- Deliverables: design decisions and updated spec.
- Acceptance: every monetary path classified; no unexplained global default in Fairbit paths.
- Excluded: code changes to consensus rules.
- Owner approval required: yes.

### Stage 2: Consensus monetary validation

- Scope: confirm consensus paths enforce approved limits; no change expected except parameter wiring.
- Areas: `src/consensus/*`, `src/validation.cpp`, `src/primitives/transaction.cpp`.
- Dependencies: Stage 1.
- Risks: critical if consensus code changes.
- Tests: range, aggregate, fee, overflow, chain isolation.
- Deliverables: verified chain-aware validation plus tests.
- Acceptance: all validation tests pass; Bitcoin unchanged.
- Excluded: production chain params (Stage 3).
- Owner approval required: yes.

### Stage 3: Subsidy and mining consistency

- Scope: add production parameters; harden miner fee accumulation.
- Areas: `src/consensus/monetary.h` (verify only), `src/kernel/chainparams.cpp`, `src/util/chaintype.h`, `src/node/miner.cpp`.
- Dependencies: Stages 1-2; separate production identity approval.
- Risks: critical consensus fork risk if parameters wrong; irreversible genesis if added prematurely.
- Tests: full subsidy matrix, mining/validation agreement, overflow.
- Deliverables: production profile and hardened miner.
- Acceptance: mining and validation agree; boundary tests pass.
- Excluded: genesis, activation, difficulty (out of scope).
- Owner approval required: yes, including separate chain identity approval.

### Stage 4: Wallet and RPC integration

- Scope: verify chain-aware wallet/RPC paths; decide fallback; add amount tests.
- Areas: `src/wallet/*`, `src/rpc/*`, `src/util/moneystr.cpp`.
- Dependencies: Stages 1-2.
- Risks: rejecting valid Fairbit amounts; accidental Bitcoin change.
- Tests: amounts above 21M FBT, formatting, fee handling.
- Deliverables: verified wallet and RPC.
- Acceptance: Fairbit accepts up to max in chain-aware paths; Bitcoin unchanged.
- Excluded: consensus changes.
- Owner approval required: yes.

### Stage 5: GUI and IPC compatibility

- Scope: fix stale labels; decide unit naming; decide IPC limit handling; build and test both if in scope.
- Areas: `src/qt/*`, `src/ipc/*`.
- Dependencies: Stage 4.
- Risks: unverified components; IPC design ambiguity.
- Tests: GUI and IPC build/runtime tests.
- Deliverables: corrected GUI labels and IPC design.
- Acceptance: builds and tests pass; no hard-coded 21M labels.
- Excluded: production identity.
- Owner approval required: yes.

### Stage 6: Comprehensive regression and integration testing

- Scope: execute full test matrix; run Bitcoin and Fairbit suites; functional tests.
- Areas: `src/test/*`, `test/functional/*`.
- Dependencies: Stages 1-5.
- Risks: hidden regressions.
- Tests: whole matrix from Section 16.
- Deliverables: test report and coverage evidence.
- Acceptance: all mandatory gates pass.
- Excluded: new features.
- Owner approval required: yes.

### Stage 7: Final monetary implementation audit and closure

- Scope: independent review and closure.
- Areas: all monetary-related code and docs.
- Dependencies: Stage 6.
- Risks: discovered issues.
- Tests: independent vectors and review.
- Deliverables: closure report.
- Acceptance: independent sign-off.
- Excluded: launch.
- Owner approval required: yes.

Stages 2 and 3 are consensus-critical and need the strictest review. Stage 3 includes irreversible production identity decisions and must not be combined with earlier stage work without explicit scope control.

## 18. Acceptance Gates and Owner Checkpoints

| Gate | Condition | Owner checkpoint |
|---|---|---|
| G0 | D.4G plan accepted | Owner acknowledges plan, no implementation |
| G1 | Monetary path inventory complete | Owner approves Stage 1 scope |
| G2 | Consensus validation tests pass and Bitcoin unchanged | Owner approves Stage 2 |
| G3 | Production chain identity and parameters approved separately | Owner approves Stage 3 scope |
| G4 | Subsidy, mining, and validation agreement proven | Owner approves Stage 4 |
| G5 | Wallet and RPC amount tests pass | Owner approves Stage 5 |
| G6 | GUI/IPC decisions and verification complete (if in scope) | Owner approves |
| G7 | Full regression and integration suite passes | Owner approves closure |
| G8 | Independent audit sign-off | Owner approves any production work |
| G9 | Separate production genesis/activation/launch authorization | Owner explicitly authorizes |

No stage may begin from D.4G alone. Each stage needs an explicit owner decision.

## 19. Rollback and Failure-Containment Strategy

For a future implementation, not now:

- Work in an isolated branch or worktree. Keep stages separate and reviewable.
- If an unexpected Bitcoin regression appears, stop the stage. Do not adjust Bitcoin tests to pass. Diagnose whether a global default or shared code was changed.
- If a valid Fairbit amount is rejected, stop and trace the path for a global default or missing chain context.
- If an invalid amount is accepted, treat as a critical consensus defect. Stop all stages and audit pre-addition checks and passed `MonetaryRules`.
- If mining and validation disagree on subsidy, stop. Both must call `GetBlockSubsidy`; a mismatch means parameter or schedule divergence.
- If an overflow or arithmetic error is found, stop and fix with bounded arithmetic before continuing.
- If wallet or RPC is inconsistent with consensus, stop and fix the chain-context path.
- If GUI or IPC is incompatible, keep it out of the build until fixed.
- If test-network and production profiles are confused, stop and separate the configuration classes and tests.

Failure containment is by stage gates, separate commits, and tests. No live-chain rollback is proposed because no production chain exists. No repository rollback is allowed in this phase.

## 20. Risks, Unknowns and Unresolved Technical Questions

| ID | Item | Type | Evidence | Impact | Status |
|---|---|---|---|---|---|
| R-01 | Global helper used in Fairbit path | Risk | `src/consensus/amount.h:27` | Critical | Mitigated in consensus; audit remaining |
| R-02 | Legacy defaults (`AmountFromValue`, `ParseMoney`, `SignTransaction`) | Risk | `src/rpc/util.cpp:119,129`; `src/util/moneystr.cpp:47`; `src/script/sign.h:66-67,134` | High | Open design decision |
| R-03 | Offline `bitcoin-tx` limit | Risk | `src/bitcoin-tx.cpp:564` | Medium | Open policy decision |
| R-04 | Wallet no-chain fallback | Risk | `src/wallet/wallet.cpp:3016` | High | Review in Stage 4 |
| R-05 | Miner fee accumulation | Risk | `src/node/miner.cpp:287` | Medium | Harden in Stage 3 |
| R-06 | GUI stale labels and unverified build | Risk | `src/qt/forms/overviewpage.ui:195,221` | Medium | Fix and test if GUI in scope |
| R-07 | IPC schema and unverified build | Risk | `src/ipc/capnp/mining.capnp:15`; `src/ipc/test/ipc_tests.cpp:29` | High | Design and test if IPC in scope |
| R-08 | No production chain type | Unknown | `src/util/chaintype.h` | Critical | Separate approval |
| R-09 | Production genesis/activation/difficulty | Unknown | N/A | Critical | Out of scope |
| R-10 | Test-network/production confusion | Risk | `src/kernel/chainparams.cpp:698-702,791-795` | High | Formal policy and tests |
| R-11 | Existing tests cover provisional values only | Gap | `src/test/monetary_tests.cpp` | High | Add production tests |
| R-12 | GUI/IPC not built or tested | Gap | Build config (`BUILD_GUI=OFF`, `ENABLE_IPC=OFF`) | High | Verify in authorized phase |

Unresolved technical questions for the owner or maintainers:

1. Should context-free legacy helpers remain Bitcoin-default, or should any Fairbit path fail closed?
2. Should `bitcoin-tx` gain a chain-aware mode?
3. What display unit should the Fairbit GUI use?
4. How should IPC carry monetary limits?
5. What is the production chain identity, genesis, activation, and difficulty policy? (Out of scope here.)

## 21. Out-of-Scope Protocol Dependencies

The following are not decided or implemented by D.4G and remain separate owner decisions:

- Production genesis block and hash.
- Production network magic bytes.
- Mainnet/testnet/regtest identity and chain type name.
- Address prefixes and bech32 HRP.
- P2P and RPC port assignments.
- Consensus activation height and mechanism.
- Difficulty adjustment policy and retargeting algorithm (for example ASERT).
- Production target spacing implementation beyond the approved 60-second monetary statement.
- Minimum chain work.
- Checkpoints.
- Mainnet launch readiness and release authorization.
- Exchange or market readiness.
- Premine or allocation changes (none approved; approved policy has no premine).
- Any change to the four approved monetary decisions.

Dependencies: Stage 3 production parameters depend on production chain identity, genesis, and activation decisions. Difficulty policy depends on target spacing and affects block timing but not the subsidy schedule. None of these may be silently assumed in the monetary implementation.

## 22. Implementation Readiness Assessment

| Area | Status |
|---|---|
| Monetary policy owner approval | APPROVED |
| Monetary validation architecture direction | APPROVED |
| Detailed implementation design | PLANNED (this report); NOT AUTHORIZED |
| Production monetary implementation | NOT IMPLEMENTED / NOT AUTHORIZED |
| Production chain and network identity | OUTSTANDING |
| Production genesis and activation | OUTSTANDING |
| GUI and IPC verification | OUTSTANDING |
| Production-specific test coverage | OUTSTANDING |
| Production launch readiness | NOT ESTABLISHED |

Prerequisites before implementation can be proposed:

1. All four monetary decisions approved (done).
2. This D.4G plan accepted by the owner.
3. Explicit implementation authorization for a named stage.
4. Production chain identity, genesis, and activation approved separately before Stage 3 production parameters.
5. Full test matrix implemented and passing.
6. Independent consensus review complete.
7. Formal separation of test and production profiles.

Implementation readiness: NOT READY for implementation. Planning readiness: READY.

## 23. Recommended Next Phase

Recommended next phase: Phase D.4H — Monetary Implementation Specification and Scope Authorization Request.

Purpose:

- Convert the proposed design items in Section 14 into a precise, owner-reviewable implementation scope for Stage 1 and Stage 2 only.
- Resolve the open policy questions (legacy defaults, `bitcoin-tx`, wallet fallback, GUI unit, IPC limit handling).
- Prepare an explicit owner authorization request. Do not implement.
- Keep production chain identity, genesis, activation, and difficulty in a separate phase.

Alternative: if the owner prefers, proceed directly to a narrowly scoped implementation phase with explicit authorization. D.4H is recommended first to settle the open policy questions.

## 24. Repository Preservation Verification

Before creation, the baseline was recorded: 82 modified tracked files, 65 untracked entries, 0 staged, `git diff --check` exit 0, diff stat 82 files changed, 678 insertions(+), 189 deletions(-), root file `5` size 0.

After creation, verify:

- Exactly one new file: this D.4G report.
- Untracked entries increase by one (65 → 66) and no other untracked file changed.
- Modified tracked count remains 82.
- Staged count remains 0.
- `git diff --check` remains exit 0.
- Diff stat unchanged.
- Root file `5` remains size 0.
- Branch, HEAD, origin unchanged.
- No existing file modified.

Preservation result is recorded in the execution summary and verified with a read-only command. If any check fails, report the failure rather than claiming success.

## 25. Final Phase D.4G Conclusion

Phase D.4G produced a planning and architecture audit only.

- All four monetary decisions remain OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED.
- The current architecture can express the approved Fairbit limit through chain-specific `MonetaryRules` without changing Bitcoin's global `MAX_MONEY`.
- Consensus-critical paths are and must remain chain-aware. Legacy and non-consensus paths need policy decisions and tests.
- Production chain identity, genesis, activation, and difficulty remain out of scope and unapproved.
- No source, test, configuration, or existing document was changed.
- No implementation is authorized. No production readiness is claimed.

PHASE D.4G: MONETARY IMPLEMENTATION DESIGN AND CONSENSUS CHANGE PLAN COMPLETE — PLANNING ONLY — IMPLEMENTATION NOT AUTHORIZED — PRODUCTION READINESS NOT ESTABLISHED.
