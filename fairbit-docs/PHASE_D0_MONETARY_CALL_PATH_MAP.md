# FAIRBIT — Phase D.0 Monetary Call-Path Map

**Status:** Read-only source map for owner review. Line numbers refer to the
inspected Bitcoin Core v32.1 tree at branch `fairbit`, HEAD
`f0ab1465925dae3a0bac3953e0a67793571cd4d0`.
**Date:** 2026-12-16
**Companion documents:** `PHASE_D0_CHAIN_AWARE_MONETARY_ARCHITECTURE.md`,
`PHASE_D0_ARCHITECTURE_OPTIONS.md`, `PHASE_D0_IMPLEMENTATION_ROADMAP.md`.

This map records production call paths and representative upstream test paths.
It is an inspection record, not an implementation change.

## 1. Legend

- **Consensus:** directly affects block or transaction validity.
- **Context?** Whether chain or consensus context is available at the function.
- **Current limit:** Global `MAX_MONEY` unless stated otherwise.
- **Proposed solution:** The Phase D.0 recommendation. It is **PROPOSED**, not
  implemented.

## 2. Monetary Definitions and Subsidy

| File / function | Current behavior | Context? | Consensus? | Current limit | Proposed solution |
|---|---|---|---|---|---|
| `src/consensus/amount.h` `CAmount`, `COIN`, `MAX_MONEY`, `MoneyRange()` | `CAmount = int64_t`; `COIN = 100,000,000`; global `MAX_MONEY = 21,000,000 * COIN`; global range check | No | Yes, when used in consensus | Global | Keep unchanged as Bitcoin default; add `Consensus::MonetaryRules` in a new `consensus/monetary.h`; never call global helpers in FAIRBIT consensus paths |
| `src/consensus/params.h` `Consensus::Params` | Has `nSubsidyHalvingInterval`; no max-money, initial-subsidy or height-convention field | Owned by chain params | Yes | None in struct | Add `nMaxMoney`, `nInitialSubsidy`, `subsidy_schedule` with Bitcoin defaults; add `GetMonetaryRules()` |
| `src/validation.cpp` `GetBlockSubsidy()` (around line 1833) | Hardcodes 50 COIN; `halvings = height / interval`; no FAIRBIT height rule | Receives `Consensus::Params` | Yes | Global-style Bitcoin formula | Delegate to `MonetaryRules::GetSubsidy()`; keep Bitcoin branch mathematically identical; FAIRBIT branch implements Interpretation A with checks |
| `src/validation.h` declaration of `GetBlockSubsidy()` | Public helper declaration | Same | Yes | N/A | Keep signature; add tests for both schedules |
| `src/node/miner.cpp` `BlockAssembler::CreateNewBlock()` (line 189) | `block_reward = nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())` | Yes, `chainparams` | Mining/consensus agreement | Passed params | Same call becomes chain-aware; verify template coinbase value at all boundaries |
| `src/rpc/blockchain.cpp` `getblockstats` (line 2221) | Reports subsidy from `GetBlockSubsidy(..., chainman.GetParams().GetConsensus())` | Yes, `chainman` | No, reporting | Passed params | Verify exact integer at FAIRBIT boundaries |
| `src/index/coinstatsindex.cpp` `BlockStats::Update` (line 110) | Uses `GetBlockSubsidy(block.height, Params().GetConsensus())`; accumulates subsidy/unspendables | Process-global selected chain | No, index | Global selected chain | Confirm selected chain is correct; keep integer accumulation; test FAIRBIT genesis/zero-subsidy boundaries |
| `src/bench/duplicate_inputs.cpp` (line 53), `src/test/util/mining.cpp` (line 58), `src/test/validation_tests.cpp` (lines 33, 38, 61) | Test/bench helpers call `GetBlockSubsidy()` with a `Consensus::Params` | Yes by argument | Test/bench | Passed params | Keep Bitcoin expectations; add explicit FAIRBIT tests and a 74-vector comparison |

## 3. Transaction Validation Paths

| File / function | Current behavior | Context? | Consensus? | Current limit | Proposed solution |
|---|---|---|---|---|---|
| `src/consensus/tx_check.cpp` `CheckTransaction()` (line 19) | Context-independent checks; rejects output `< 0`, `> MAX_MONEY`; checks running output sum with global `MoneyRange()` | No | Yes | Global | Change signature to require `const Consensus::MonetaryRules&`; use `money.max_money` and `money.MoneyRange()`; keep check order/reasons |
| `src/consensus/tx_check.h` declaration | Two-argument context-free API | No | Yes | Global | Replace with explicit rules parameter; update callers/tests; no hidden default in consensus code |
| `src/validation.cpp` `MemPoolAccept::PreChecks()` (line 795) | Calls `CheckTransaction(tx, state)`; then `CheckTxInputs()` (line 889) | Yes, active chainstate | Mempool acceptance plus consensus checks | Global | Pass `m_active_chainstate` chain's `GetConsensus().GetMonetaryRules()` to both |
| `src/validation.cpp` `CheckBlock()` (line 3926) | Already receives `Consensus::Params`; calls `CheckTransaction(*tx, tx_state)` at line 3969 | Yes, `consensusParams` | Yes | Global | Derive `money = consensusParams.GetMonetaryRules()` once; pass to every `CheckTransaction` call |
| `src/validation.cpp` `Chainstate::ConnectBlock()` `CheckTxInputs()` (line 2533) | Calls `Consensus::CheckTxInputs()` with no policy | Yes, `m_chainman.GetParams()` | Yes | Global | Pass chain rules |
| `src/validation.cpp` `ConnectBlock()` fee accumulation (line 2541) | Enforces cumulative fees with global `MoneyRange(nFees)` | Yes, `params` | Yes | Global | Use `state_money.MoneyRange(nFees)`; keep error `bad-txns-accumulated-fee-outofrange` |
| `src/validation.cpp` coinbase check (lines 2608-2611) | `blockReward = nFees + subsidy`; compares `block.vtx[0]->GetValueOut()` with `blockReward` | Yes, `params` | Yes | Global in `GetValueOut()` | Pass `money.max_money` to `GetValueOut()`; keep `bad-cb-amount` rule unchanged |
| `src/consensus/tx_verify.cpp` `CheckTxInputs()` (line 170) | Checks missing inputs, maturity, input values and sum, output value, fee using global `MoneyRange()` and no-arg `GetValueOut()` | No | Yes | Global | Add `const MonetaryRules&`; use it for all range checks and pass `money.max_money` to `GetValueOut()` |
| `src/consensus/tx_verify.h` declaration | No monetary parameter | No | Yes | Global | Update declaration; update all callers |
| `src/primitives/transaction.h` `CTransaction::GetValueOut()` declaration (line 338) | No monetary parameter | No | Primitive used by consensus | Global | Require `CAmount max_money`; do not add `CChainParams` dependency |
| `src/primitives/transaction.cpp` `GetValueOut()` (line 98) | Rejects output value or sum outside global `MoneyRange()`; throws `std::runtime_error`; asserts final range | No | Yes, when called in validation | Global | Sum and check against explicit `max_money`; preserve throw behavior and message |
| `src/primitives/transaction.h` `CalculateOutputValue()` | Unchecked raw sum with `std::accumulate` | No | No | None | Keep as unchecked helper; do not use it as a validation replacement |
| `src/validation.cpp` `PopulateAndValidateSnapshot()` (line 5838) | Checks loaded UTXO value with global `MoneyRange()` | Yes, `GetParams()` in chainstate manager | Snapshot validation | Global | Use selected chain's rules; test both chains |
| `src/validation.cpp` `MemPoolAccept` context | Has `m_active_chainstate` and its chain manager | Yes | Mempool | Global | Use chain rules; do not read `Params()` from inside validation |

### 3.1 Callers of `GetValueOut()`

| Caller | Context available? | Proposed change |
|---|---|---|
| `src/consensus/tx_verify.cpp` line 201 | Function will receive `MonetaryRules` | `tx.GetValueOut(money.max_money)` |
| `src/validation.cpp` lines 2609, 2611 | `ConnectBlock` has chain params | `GetValueOut(money.max_money)`; call once into a local value to avoid repeated work |
| `src/wallet/receive.cpp` line 152 `CachedTxGetAmounts()` | Has `CWallet`; wallet must expose chain rules | Pass wallet chain maximum |
| `src/wallet/rpc/transactions.cpp` line 773 `gettransaction` | Wallet RPC handler has wallet/chain context | Pass wallet chain maximum |
| `src/qt/transactionrecord.cpp` line 49, `src/qt/transactiondesc.cpp` line 244 | GUI context (disabled build) | Pass selected chain maximum when GUI is enabled |
| Tests `src/test/transaction_tests.cpp` line 1240 and others | Test context | Pass explicit `MAX_MONEY` for the existing Bitcoin test; add FAIRBIT tests |

## 4. Context-Free and Kernel Validation

| File / function | Current behavior | Context? | Consensus? | Current limit | Proposed solution |
|---|---|---|---|---|---|
| `src/kernel/bitcoinkernel.cpp` `btck_transaction_check()` (line 1550) | Calls `CheckTransaction(tx, state)` with no chain context | No | Yes for kernel consumers | Global | Add additive `btck_transaction_check_with_consensus_params()`; old function remains Bitcoin-default compatibility only |
| `src/kernel/bitcoinkernel.cpp` `btck_block_check()` (line 1200) | Receives `btck_ConsensusParams`; calls `CheckBlock()` | Yes | Yes | Global via `CheckBlock()` → `CheckTransaction()` | `CheckBlock()` derives rules from `consensusParams`; no new block API parameter needed |
| `src/kernel/chainparams.cpp` `btck_chain_parameters_create()` (line 841) and header chain types | Supports Bitcoin chain types only | Chain type enum | Chain selection | N/A | Add FAIRBIT chain type/constructor after approval; preserve Bitcoin cases |
| `src/kernel/bitcoinkernel_wrapper.h` `CheckTransaction()` (line 1090) | Wrapper exposes only context-free call | No | For callers | Global | Add overload taking `ConsensusParamsView`; keep old documented as Bitcoin default |
| `src/kernel/bitcoinkernel.h` C API declarations | `btck_transaction_check` takes only tx and state | No | For callers | Global | Add explicit-consensus-parameter API; document ABI decision |
| `src/script/sign.cpp` line 67 | Global `MoneyRange(amount)` for SegWit v0 signing | No chain context | Non-consensus signing | Global | Replace with non-negative representable arithmetic check; enforce chain limit at validation |
| `src/script/sign.cpp` line 1069 | Uses `amount == MAX_MONEY` to mean "missing amount" | No | Non-consensus | Global sentinel | Use `std::optional<CAmount>` or explicit missing flag |

## 5. Chain Selection and Parameter Plumbing

| File / function | Current behavior | Proposed change |
|---|---|---|
| `src/util/chaintype.h` | Closed enum: `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4` | Add `FAIRBIT` and proposed test chain enum values after approval |
| `src/util/chaintype.cpp` | String conversion and parsing for five chains | Add FAIRBIT names; keep Bitcoin mappings unchanged |
| `src/common/args.cpp` lines 925-956 `GetChainType()` and lines 142-160 config sections | Default is `MAIN`; only Bitcoin flags/strings recognized | Parse `-chain=fairbit`; add config section; do not change default `MAIN` without separate approval |
| `src/chainparamsbase.cpp` `SetupChainParamsBaseOptions()` (line 16), `CreateBaseChainParams()` (lines 40-54) | Ports/datadirs for Bitcoin chains; `LIST_CHAIN_NAMES` in `chainparamsbase.h` line 55 | Add FAIRBIT datadir/RPC port only after owner approves identity values; update chain name list |
| `src/chainparams.cpp` `CreateChainParams()` (lines 134-166), `SelectParams()` | Switch over five chain types; sets global `Params()` | Add FAIRBIT construction branch; keep global selection startup-only; tests may reselect |
| `src/kernel/chainparams.cpp` classes and `GetNetworkForMagic()` (lines 111, 243, 351, 503, 592, 733-741) | Bitcoin chain params and magic mapping | Add FAIRBIT chain params and magic mapping after approval; keep Bitcoin values unchanged |
| `src/init.cpp` lines 484-493 and chain checks | Precreates parameters for five chains | Add FAIRBIT parameter entries and startup path |
| `src/bitcoin-cli.cpp` lines 145-149, 433-441 | Switch over chain types and base params | Add FAIRBIT cases |
| `src/bitcoin-util.cpp`, `src/bitcoin-chainstate.cpp` | Use chain types/defaults | Add FAIRBIT handling where applicable; do not invent default |
| `src/qt/*` chain switches (GUI disabled) | Bitcoin chain types only | Add FAIRBIT cases when GUI work is authorized |
| `src/test/util/setup_common.*`, `src/test/kernel/test_kernel.cpp`, other tests | Fixtures default to Bitcoin chain types | Keep existing Bitcoin tests; add explicit FAIRBIT fixtures/chains |
| `src/node/utxo_snapshot.h`, RPC/net chain checks | Use magic/chain type identity | Verify FAIRBIT magic mapping and chain-type checks after identities are approved |

## 6. Mempool and Mining Paths

| File / function | Current behavior | Context? | Consensus? | Current limit | Proposed solution |
|---|---|---|---|---|---|
| `src/txmempool.cpp` `CTxMemPool::check()` (line 431) | Calls `Consensus::CheckTxInputs()` (line 534) without chain rules | No direct chain context | Debug/mempool consistency | Global | Add `const MonetaryRules&` parameter; callers at `src/validation.cpp` lines 3277 and 4473 pass chainstate chain rules |
| `src/validation.cpp` lines 3277, 4473 | Calls `m_mempool->check(coins, height)` | Yes, chainstate | Mempool consistency | Global | Pass `m_chainman.GetConsensus().GetMonetaryRules()` |
| `src/node/miner.cpp` line 189 | Builds coinbase with `nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())` | Yes | Mining/consensus agreement | Passed params | Use chain-aware subsidy; test template/consensus agreement |
| `src/node/mining_types.h` line 112 | `fee_threshold{MAX_MONEY}` sentinel | No | Non-consensus policy | Global sentinel | Use a decoupled disabled sentinel (optional/boolean or numeric limit) |
| `src/net_processing.cpp` lines 5319, 5853-5855 | Fee-filter validation and IBD/default filter use global `MoneyRange`/`MAX_MONEY` | Peer manager has chain context | Non-consensus policy | Global | Audit and decouple from consensus maximum; use chain policy or protocol-neutral sentinel |

## 7. Non-Consensus Monetary Consumers

| File / function | Current behavior | Context? | Proposed solution |
|---|---|---|---|
| `src/wallet/receive.cpp` `OutputGetCredit`, `TxGetCredit`, `OutputGetChange`, `TxGetChange` (lines 34, 46, 82, 94) | Global `MoneyRange()` on outputs and accumulators | Wallet object available, but no chain accessor found | Expose chain rules through `interfaces::Chain` or wallet constructor; use them in wallet helpers |
| `src/wallet/wallet.cpp` `GetDebit()` line 1740 | Global `MoneyRange(nDebit)` | `CWallet` has `interfaces::Chain* m_chain` | Obtain chain rules through wallet chain accessor |
| `src/wallet/coinselection.cpp` lines 146, 432 | `MAX_MONEY` used as "best waste"/"best selection amount" sentinel | Function parameters, no chain context | Use a decoupled sentinel or pass maximum; avoid treating `MAX_MONEY` as infinity |
| `src/wallet/spend.h` lines 78, 80; `src/wallet/spend.cpp` line 482 | Max/min sum defaults and sentinel compare to `MAX_MONEY` | Coin control has wallet context nearby | Use optional/boolean/explicit bound derived from chain rules |
| `src/wallet/rpc/transactions.cpp` line 773 | No-arg `GetValueOut()` | Wallet RPC context | Pass wallet chain maximum |
| `src/rpc/util.cpp` `AmountFromValue()` (line 103) | Global `MoneyRange(amount)` | Called from RPC handlers after chain selection | Pass explicit rules/max at RPC boundary; keep pure `ParseFixedPoint` for syntax |
| `src/util/moneystr.cpp` `ParseMoney()` (line 87) | Global `MoneyRange(value)` at end of parsing | Generic helper; callers include startup/config and tests | Separate syntax parsing from chain range validation or add explicit rules/max overload |
| `src/rpc/rawtransaction.cpp` lines 1233, 1606 | Global `MoneyRange` for input/output totals | RPC handler has chain context | Use selected chain rules |
| `src/core_io.cpp` line 525 | `CHECK_NONFATAL(MoneyRange(fee))` in decoded transaction helper | Caller context may vary | Add explicit rules/max parameter or chain-aware wrapper |
| `src/rpc/blockchain.cpp` lines 2177, 2221, 2090-2091, 2217-2218 | Global `MoneyRange(txfee)`; `MAX_MONEY` used as min-fee sentinel | `getblockstats` has `chainman` | Use chain rules for fee range; replace sentinel with optional/explicit flag |
| `src/node/psbt.cpp` `AnalyzePSBT()` lines 47, 111, 117 | Global `MoneyRange` for input/output sums | No chain argument | Add explicit monetary rules/max parameter or chain-aware wrapper at RPC boundary |
| `src/bitcoin-tx.cpp` lines 563, 648, 687 | Offline tool uses global `MoneyRange` and `MAX_MONEY` sentinel | Tool has no chain context unless added | Document Bitcoin-default behavior or add chain selection; decouple sentinel |
| `src/rpc/rawtransaction_util.cpp` line 244 | `MAX_MONEY` as special signing amount | RPC tool context | Decouple sentinel |
| `src/compressor.h` line 37; `src/compressor.cpp` `CompressAmount`/`DecompressAmount` | Precondition documented as `0 <= amount <= MAX_MONEY`; integer compression uses `uint64_t` | No chain context | Update precondition to selected chain maximum; test both limits and round trips; keep wire/database width |
| `src/ipc/test/ipc_tests.cpp` line 29 | `static_assert(capnp::messages::MAX_MONEY == MAX_MONEY)` | Build test | Keep global unchanged; audit IPC schema/API if FAIRBIT values cross IPC; IPC disabled in current build |
| `src/qt/bitcoinunits.cpp` line 228 | Returns global `MAX_MONEY` for max display | GUI disabled | Audit with GUI work; use chain maximum |
| `src/core_io.cpp` `ValueFromAmount()` | Integer division by COIN, 8 decimal places | No chain dependency needed | Supports 210,000,000.00000000; test boundaries; no float |
| `src/policy/feerate.*`, `src/util/feefrac.h`, `src/test/feerounder_tests.cpp` | Fee arithmetic and rounding use integer paths; test hardcodes Bitcoin `MAX_MONEY` result `9170997` | Non-consensus | Keep Bitcoin test unchanged; add FAIRBIT-range fee tests and audit overflow/sentinels |

## 8. Upstream Tests That Encode Bitcoin Monetary Values

These tests must keep testing Bitcoin behavior. Do not weaken them or change
their expectations to FAIRBIT values.

| File | Current value / assumption | Proposed treatment |
|---|---|---|
| `src/test/validation_tests.cpp` | `TestBlockSubsidyHalvings` sets 50 COIN and uses `nSubsidyHalvingInterval`; `subsidy_limit_test` expects `2099999997690000` | Keep Bitcoin branch/tests unchanged; add separate FAIRBIT schedule and total tests |
| `src/test/amount_tests.cpp` | Uses `MAX_MONEY` and `MoneyRange` boundary | Keep; add tests using explicit Bitcoin and FAIRBIT `MonetaryRules` |
| `src/test/transaction_tests.cpp` line 1240 | No-arg `GetValueOut()` throws above `MAX_MONEY` | Update call to pass `MAX_MONEY` explicitly; preserve assertion; add FAIRBIT-range tests |
| `src/test/feerounder_tests.cpp` line 32 | Hardcodes `MAX_MONEY` round result `9170997` | Keep as Bitcoin-only fee-rounder test; add separate FAIRBIT input test if policy needs it |
| `src/test/data/tx_valid.json`, `tx_invalid.json` | Bitcoin `MAX_MONEY` vectors | Keep for Bitcoin context; add separate FAIRBIT boundary vectors |
| `src/test/fuzz/*` | Fuzz helpers use `MAX_MONEY` as maximum | Keep Bitcoin fuzz behavior; add FAIRBIT rule-based fuzz targets where practical |
| `test/functional/test_framework/messages.py` line 46 and compressor check | Python framework defines `MAX_MONEY = 21000000 * COIN` | Keep Bitcoin default; add explicit chain-aware constants or FAIRBIT test fixture |
| Functional tests using `MAX_MONEY` for invalid amounts | Assume Bitcoin limit | Keep for Bitcoin tests; add FAIRBIT-specific functional tests |

## 9. Call-Path Summary

- **Subsidy:** `GetBlockSubsidy(Consensus::Params)` → mining, `ConnectBlock`,
  RPC, index, tests. This path can be parameterized through `Consensus::Params`
  without changing Bitcoin defaults.
- **Transaction outputs:** `CheckTransaction → global MAX_MONEY`, `CheckTxInputs →
  global MoneyRange → GetValueOut() → global MAX_MONEY`. These need explicit
  chain rules end-to-end.
- **Block:** `CheckBlock` already has `Consensus::Params`, so it can supply rules
  to `CheckTransaction`; `ConnectBlock` has full chain context, so it can supply
  rules to input checks, fee accumulation and coinbase value checks.
- **Mempool:** `MemPoolAccept` has chainstate context; `CTxMemPool::check` needs
  rules passed from its callers.
- **Kernel:** block validation has consensus parameters; transaction-only check
  needs a new explicit-parameter entry point.
- **Non-consensus:** wallet, RPC, PSBT, signing, fee policy, compression and
  tools need chain rules or decoupled sentinels. They must not silently use the
  Bitcoin consensus limit for FAIRBIT data.

All proposed changes in this map are **NOT AUTHORIZED** in Phase D.0.
