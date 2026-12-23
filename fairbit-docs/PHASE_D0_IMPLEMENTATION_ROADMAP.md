# FAIRBIT — Phase D.0 Implementation Roadmap

**Status:** Planning document for owner review. No implementation is authorized.
**Date:** 2026-12-16
**Branch:** `fairbit` at `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Architecture:** `PHASE_D0_CHAIN_AWARE_MONETARY_ARCHITECTURE.md`

This roadmap defines the order for an eventual implementation. It does not
authorize source changes, tests or builds. Each stage requires explicit owner
authorization before it starts.

## 1. Preconditions

Before Stage 1:

1. Owner approves the hybrid Option A+B architecture and the `MonetaryRules`
   interface.
2. Owner approves chain identity names and whether a FAIRBIT test chain is
   included.
3. Owner approves how production FAIRBIT chain parameters depend on the still
   unresolved genesis and network identity decisions.
4. Repository baseline is verified with no tracked changes under
   `src/`, `test/`, `cmake/` or `CMakeLists.txt`.
5. Existing Phase B, C, D.0 and D.1 documentation is preserved.

Stop if any precondition fails.

## 2. Stage Sequence

### Stage R0 — Baseline and Approval Freeze

- Verify git branch, HEAD, remotes and status.
- Freeze the owner-approved monetary parameters and Interpretation A.
- Record which decisions remain unresolved: exact chain names, test chain layout,
  genesis, magic, ports, prefixes, seeds, default chain, activation rules.
- No code.

**Gate R0:** owner gives a new, narrow implementation authorization.

### Stage R1 — Monetary Rules Type and Bitcoin Defaults

**Goal:** introduce the policy type with no Bitcoin behavior change.

Planned files:

- New: `src/consensus/monetary.h` (and `monetary.cpp` if needed).
- New: `src/test/monetary_tests.cpp`.
- Modify: `src/consensus/params.h`.

Work:

1. Add `SubsidySchedule` and `MonetaryRules`.
2. Add `nMaxMoney`, `nInitialSubsidy`, `subsidy_schedule` to
   `Consensus::Params` with Bitcoin default member initializers.
3. Keep `nSubsidyHalvingInterval` as the canonical interval.
4. Add `GetMonetaryRules()`.
5. Add compile-time/runtime invariants:
   - `max_money >= 0`,
   - `max_money <= INT64_MAX / 2`,
   - `initial_subsidy >= 0`,
   - `halving_interval > 0`.
6. Add unit tests for the default and explicit FAIRBIT values.

Do not yet change `GetBlockSubsidy()`, validation or chain parameters.

**Gate R1:** Bitcoin tests build and pass; the new type exists but is unused by
consensus paths.

### Stage R2 — Bitcoin-Preserving Subsidy Dispatch

**Goal:** make `GetBlockSubsidy()` chain-aware without changing Bitcoin results.

Planned files:

- Modify: `src/validation.cpp` (`GetBlockSubsidy`), possibly `src/validation.h`
  comments.
- Tests: `src/test/validation_tests.cpp` for Bitcoin preservation;
  `src/test/monetary_tests.cpp` for FAIRBIT vectors.

Work:

1. Route `GetBlockSubsidy()` through `MonetaryRules::GetSubsidy()`.
2. Preserve the exact Bitcoin branch for existing chains.
3. Add the FAIRBIT Interpretation A branch with `height <= 0`, `era >= 64` and
   negative-height guards.
4. Keep all mining, RPC and index callers on the same function.
5. Test all 34 era boundaries, height 0, height 1, last nonzero and first zero
   heights, large heights and total/residual targets.
6. Compare exact satoshis against all 74 vectors in
   `fairbit-docs/research/monetary_vectors.json` using the independent Python
   script.

**Gate R2:**

- Bitcoin subsidy tests and total remain unchanged.
- FAIRBIT vector comparison is exact.
- No floating point is introduced.
- No FAIRBIT chain is required yet for unit-level policy tests.

### Stage R3 — Explicit Coin-Aware Messaging and Range APIs

**Goal:** remove global monetary-limit use from consensus validation paths.

Planned files (subject to exact implementation authorization):

- Modify: `src/consensus/tx_check.h/.cpp` (required `MonetaryRules`).
- Modify: `src/consensus/tx_verify.h/.cpp` (required `MonetaryRules`).
- Modify: `src/primitives/transaction.h/.cpp` (`GetValueOut(CAmount max_money)`).
- Modify: `src/validation.cpp` (`PreChecks`, `CheckBlock`, `ConnectBlock`,
  snapshot load, mempool check callers).
- Modify: `src/txmempool.h/.cpp` (chain rules parameter for `check`).
- Modify: `src/kernel/bitcoinkernel.h/.cpp`,
  `src/kernel/bitcoinkernel_wrapper.h` (explicit consensus-parameter transaction
  check; keep legacy entry point documented).
- Tests: `src/test/transaction_tests.cpp`, `amount_tests.cpp`,
  `src/test/kernel/test_kernel.cpp`, new monetary range tests.

Work:

1. Update `GetValueOut()` callers individually; do not add a default argument.
2. Update `CheckTransaction()` and `CheckTxInputs()` callers individually.
3. In `CheckBlock()`, derive rules once from `consensusParams`.
4. In `ConnectBlock()`, use chain rules for fees, inputs and coinbase value.
5. In snapshot loading, use selected chain rules.
6. In `CTxMemPool::check()`, pass rules from the chainstate callers.
7. Add kernel explicit-parameter transaction check.
8. Keep global `MAX_MONEY` and `MoneyRange()` unchanged.
9. Keep Bitcoin tests meaningful by passing `MAX_MONEY` or
   `BitcoinMonetaryRules()` explicitly where needed.

**Gate R3:**

- All consensus paths compile with explicit rules.
- A source check confirms no FAIRBIT consensus file calls global
  `MAX_MONEY`/`MoneyRange()` for value limits.
- Bitcoin regression tests pass.
- Unit tests show Bitcoin and FAIRBIT rules accept/reject the same boundary
  transaction differently.

### Stage R4 — FAIRBIT Chain Identity and Parameter Construction

**Goal:** allow a FAIRBIT chain to be selected and supply its monetary rules.

This stage depends on owner decisions about chain names and test chain layout.
It does **not** authorize invented network identity values.

Planned files:

- Modify: `src/util/chaintype.h/.cpp`.
- Modify: `src/common/args.h/.cpp`.
- Modify: `src/chainparamsbase.h/.cpp`, `src/chainparams.cpp`.
- Modify: `src/kernel/chainparams.h/.cpp`, `src/kernel/bitcoinkernel.h/.cpp`
  (if kernel chain type is exposed).
- Modify: `src/init.cpp`, `src/bitcoin-cli.cpp`, `src/bitcoin-util.cpp`,
  `src/bitcoin-chainstate.cpp`, GUI switch files only if GUI is in scope.
- Modify: `src/test/util/setup_common.*` and relevant tests.
- Modify: `src/rpc/blockchain.cpp`, `src/rpc/mining.cpp`,
  `src/node/utxo_snapshot.h` where chain names/magic are checked.
- Add FAIRBIT test chain parameters with its own test identity after approval.

Work:

1. Add `ChainType::FAIRBIT` and, if approved, a distinct
   `ChainType::FAIRBIT_REGTEST`.
2. Add all switch cases; keep existing Bitcoin cases unchanged.
3. Keep default chain selection as `MAIN` until a separate owner decision.
4. Add FAIRBIT chain params only with approved identity and genesis values, or
   add a test-only chain with clearly non-production values if the owner
   approves that path.
5. Set FAIRBIT consensus monetary fields explicitly:
   `nInitialSubsidy = 100 * COIN`, `nSubsidyHalvingInterval = 1,050,000`,
   `nMaxMoney = 210,000,000 * COIN`,
   `subsidy_schedule = FAIRBIT_ELIGIBLE_BLOCKS`.
6. Confirm Bitcoin chains still set or inherit exact Bitcoin monetary defaults.

**Gate R4:**

- FAIRBIT can be selected explicitly in a test.
- Bitcoin defaults and tests remain unchanged.
- No unresolved network identity value is hardcoded without owner approval.
- Chain parameter tests verify both chains' monetary fields.

### Stage R5 — Non-Consensus Monetary Consumers

**Goal:** wallets, RPC, signing, mempool policy and tools handle FAIRBIT values.

Planned files depend on approved scope, but include:

- Wallet: `src/interfaces/chain.h`, `src/wallet/wallet.h/.cpp`,
  `src/wallet/receive.cpp`, `src/wallet/rpc/transactions.cpp`,
  `src/wallet/coinselection.cpp`, `src/wallet/spend.h/.cpp`.
- RPC: `src/rpc/util.h/.cpp`, `src/util/moneystr.h/.cpp`,
  `src/rpc/rawtransaction.cpp`, `src/rpc/rawtransaction_util.cpp`,
  `src/rpc/blockchain.cpp`, related RPC handlers.
- PSBT/signing: `src/node/psbt.cpp/.h`, `src/script/sign.cpp`.
- Policy/network: `src/policy/fees/*`, `src/net_processing.cpp`,
  `src/node/mining_types.h`.
- Compression: `src/compressor.h/.cpp`.
- Tools/GUI: `src/bitcoin-tx.cpp`, `src/qt/*` if enabled.
- IPC: schema/wrapper tests if IPC is enabled.

Work:

1. Expose the selected chain's `MonetaryRules` through `interfaces::Chain` or
   wallet construction; do not add global reads inside wallet helpers.
2. Pass explicit rules at RPC request boundaries.
3. Replace `MAX_MONEY` sentinels with optional/boolean/numeric-limit sentinels.
4. Keep `ValueFromAmount()` integer-only and test 210M formatting.
5. Audit fee-rate multiplication and compression bounds at the FAIRBIT maximum.
6. Document Bitcoin-default behavior for offline tools that do not select a
   chain.

**Gate R5:**

- Wallet/RPC tests cover 21M, 21M+1 satoshi, 210M and 210M+1 satoshi for the
  correct chains.
- No wallet or RPC path rejects a valid FAIRBIT value above 21M FBT.
- Bitcoin wallet/RPC behavior is unchanged.

### Stage R6 — Mining and Integration Validation

**Goal:** prove mining, consensus, mempool and block validation agree.

Work and tests:

1. Build a block template at height 1, an era boundary and the first zero-subsidy
   height; verify coinbase value equals subsidy plus fees.
2. Verify `ConnectBlock()` accepts `fees + subsidy` and rejects
   `fees + subsidy + 1` satoshi.
3. Verify mempool acceptance uses the FAIRBIT range.
4. Verify a FAIRBIT-valid transaction above 21M FBT is rejected when the same
   validation path is given Bitcoin rules.
5. Verify a Bitcoin output above 21M BTC is still rejected on Bitcoin.
6. Verify reorgs across an era boundary keep the height-based subsidy rule.
7. Verify snapshot loading and index accounting at FAIRBIT boundaries.

**Gate R6:** mining, consensus and mempool tests pass for both chains.

### Stage R7 — Independent Audit and Freeze

- Independent code review of every changed consensus and monetary file.
- Exact comparison of C++ subsidy results against independent Python vectors.
- Audit of all remaining `MAX_MONEY`, `MoneyRange`, `GetValueOut`,
  `CheckTransaction`, `CheckTxInputs` call sites.
- Confirm no floating point in subsidy or monetary consensus math.
- Confirm Bitcoin tests and behavior unchanged.
- Record final git state, test results and remaining risks.
- Only after this gate should ASERT, genesis generation, network identity and
  activation work begin under separate authorization.

## 3. File-Level Scope Summary

### New files expected

- `src/consensus/monetary.h` (and optional `monetary.cpp`)
- `src/test/monetary_tests.cpp`
- FAIRBIT test chain parameter/test files if approved

### Existing files likely to change in a future authorized implementation

- Consensus: `src/consensus/params.h`, `tx_check.*`, `tx_verify.*`,
  `src/validation.cpp`, `src/validation.h`.
- Primitive: `src/primitives/transaction.h/.cpp`.
- Mining/index/RPC: `src/node/miner.cpp`, `src/index/coinstatsindex.cpp`,
  `src/rpc/blockchain.cpp`, `src/rpc/util.*`, `src/rpc/rawtransaction*.cpp`.
- Chain selection: `src/util/chaintype.*`, `src/common/args.*`,
  `src/chainparams*.{h,cpp}`, `src/kernel/chainparams.*`, `src/init.cpp`,
  CLI/utility/chainstate entry points.
- Mempool/kernel: `src/txmempool.*`, `src/kernel/bitcoinkernel.*`.
- Wallet/signing/tools: `src/interfaces/chain.h`, `src/wallet/*`,
  `src/script/sign.cpp`, `src/node/psbt.*`, `src/core_io.cpp`,
  `src/util/moneystr.*`, `src/compressor.*`.
- Tests: Bitcoin tests listed in the call-path map plus new FAIRBIT tests and
  functional framework updates.

No file in this list is changed in Phase D.0.

## 4. Test Plan Summary

### 4.1 Bitcoin regression tests

- `GetBlockSubsidy()` at Bitcoin height 0, interval boundaries and total
  `2099999997690000` satoshis.
- Global `MAX_MONEY` remains `21,000,000 * COIN`.
- `MoneyRange(MAX_MONEY)` true; `MoneyRange(MAX_MONEY + 1)` false.
- Bitcoin `CheckTransaction`, `CheckTxInputs`, `GetValueOut` and coinbase checks
  behave as before.
- Existing upstream tests remain on Bitcoin chain types.
- Bitcoin output above 21M BTC is rejected.
- Bitcoin wallet/RPC and feerounder expectations remain unchanged.

### 4.2 FAIRBIT monetary tests

- Height 0 subsidy = 0.
- Height 1 = 10,000,000,000 satoshis.
- Every era start and end from all 34 nonzero eras.
- Last nonzero height 35,700,000 = 1 satoshi.
- First zero height 35,700,001 = 0; later heights stay 0.
- Large heights (`INT_MAX`, more than 32-bit, `INT64_MAX`) return 0 without
  overflow or undefined shifts.
- Actual total, residual dust and cap assertions match the approved values.
- Exact equality with all 74 vectors in `monetary_vectors.json`.
- Coinbase `fees + subsidy` accepted; `fees + subsidy + 1` rejected.
- Unclaimed subsidy below the limit is accepted.

### 4.3 Cross-chain isolation tests

- FAIRBIT accepts an output of 21,000,000 FBT + 1 satoshi when within its limit;
  Bitcoin rules reject the same amount.
- FAIRBIT accepts exactly 210,000,000 FBT; rejects 210,000,000 FBT + 1 satoshi.
- Bitcoin accepts exactly 21,000,000 BTC; rejects 21,000,000 BTC + 1 satoshi.
- Switching chain fixtures changes the monetary rule and never leaks FAIRBIT
  fields into Bitcoin.
- A transaction valid on one chain is not accepted by the other chain's
  validation context when it violates that chain's limit.

### 4.4 Context-free API tests

- `GetValueOut(21M * COIN)` and `GetValueOut(210M * COIN)` accept values up to
  their argument and throw above it.
- `GetValueOut()` rejects negative outputs and summed overflow as before.
- `CheckTransaction` with Bitcoin and FAIRBIT rules accepts/rejects the correct
  boundaries and preserves errors.
- `CheckTxInputs` with each rule preserves maturity, conservation and fee
  checks.
- Kernel transaction check with consensus params matches the selected chain.
- Signing does not reject a valid 21M FBT amount because of a missing-value
  sentinel.

### 4.5 Integration tests

- Mining template coinbase equals consensus subsidy at height 1, era boundaries
  and zero-subsidy height.
- Mempool accepts FAIRBIT-range transactions and rejects FAIRBIT out-of-range
  transactions.
- Wallet balance, fee and coin selection work above 21M FBT and at the FAIRBIT
  limit.
- RPC parses/formats `210000000.00000000`, accepts up to `210M - 1 satoshi`,
  rejects `210M + 1 satoshi` on FAIRBIT.
- UTXO snapshot loading uses the selected chain limit.
- Index subsidy accounting matches consensus at era boundaries.
- Compression round-trips at both chain maxima.
- Fee-rate/filler paths do not overflow or use `MAX_MONEY` as a hidden bound.

## 5. Safety Gates and Stop Conditions

Stop implementation and report if any of these occurs:

1. Any tracked source change is needed to Bitcoin chain monetary behavior.
2. Any consensus path for FAIRBIT still uses global `MAX_MONEY` or global
   `MoneyRange()`.
3. A production FAIRBIT chain is requested before genesis, magic, ports,
   prefixes or other identity values are approved.
4. A test is weakened, skipped or deleted to make a change pass.
5. C++ subsidy results differ from the independent Python vectors by one
   satoshi.
6. A change introduces floating point into subsidy or difficulty consensus math.
7. A call site cannot obtain chain context and no safe explicit interface is
   available.
8. A new chain type is missing from an enum switch or startup selection fails.
9. A valid Bitcoin chain output or subsidy result changes.
10. Source, test or build files would need to be changed outside the approved
    file list.

## 6. Explicit Non-Goals for Monetary Implementation

The eventual monetary implementation must not include:

- ASERT or difficulty changes;
- genesis block generation or constants;
- network magic, ports, seeds, address prefixes, BIP44 coin type, binary names
  or default-chain changes unless separately approved;
- activation rules or deployment changes;
- serialization format changes, proof-of-work changes or wallet format changes;
- unrelated refactoring;
- commits, pushes, rebasing, resets, cleaning or file deletion without explicit
  owner instruction.

These remain separate approval stages.

## 7. Completion Definition for a Future Phase D.1

A future monetary implementation is complete only when:

- Bitcoin behavior and upstream tests are unchanged.
- FAIRBIT subsidy and range tests pass exactly against the independent vectors.
- Every consensus path uses explicit chain monetary rules.
- Mining, mempool, block validation and coinbase checks agree.
- Wallet/RPC/kernel/handling paths within approved scope pass their tests.
- An independent review finds no open consensus-critical monetary defect.
- The final report records build/test results and exact git state.
