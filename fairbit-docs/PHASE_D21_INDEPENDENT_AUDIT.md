# FAIRBIT — Phase D.2.1 Independent Implementation Audit

**Date:** 2026-12-17  
**Mode:** Read-only verification. No source or test files were modified.  
**Repository:** `~/projects/fairbit`  
**Branch:** `fairbit`  
**Baseline HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`  
**Overall verdict:** **PASS WITH LIMITATIONS**

Phase D.2 is sound for isolated provisional Fairbit testnet and regtest use.
The consensus monetary path, chain identities, genesis blocks, address
encoding, basic wallet flow, mining template path, and Bitcoin preservation
checks passed independent inspection and execution. No CRITICAL or HIGH
consensus defect was found.

The implementation is not production mainnet ready. The main limitations are
non-consensus fee-argument parsing that still uses Bitcoin's 21,000,000 limit,
stale D.1 test vectors in `monetary_tests`, an IPC mining schema that still
uses Bitcoin's maximum, and unbuilt/unverified GUI, IPC, fuzz, and auxiliary
tool targets.

---

## 1. Git and Change Inventory

Authoritative Git checks were run inside WSL at the repository path.

- Current branch: `fairbit`
- HEAD: `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
- Staged files: none (`git diff --cached --name-only` returned 0 lines)
- Commits, pushes, resets, cleans, stashes, rebases, or deletions performed by
  this audit: none
- `git diff --check`: exit 0, no whitespace errors
- `git diff --stat`: 70 tracked files changed, 540 insertions, 129 deletions
- `git status --short --untracked-files=all` at audit start: 101 entries
  (70 modified tracked files and 31 untracked files)
- After this report is written, the only new file added by the audit is
  `fairbit-docs/PHASE_D21_INDEPENDENT_AUDIT.md`.

Note: Git run from Windows Git Bash over the UNC path reported 423 extra
mode-only changes (`100755` to `100644`) because the Windows view does not
preserve the executable bit. The WSL Git view is authoritative and shows the
70 real content changes listed below.

### Complete modified tracked files (70)

```text
README.md
src/bitcoin-cli.cpp
src/bitcoin-tx.cpp
src/chainparams.cpp
src/chainparamsbase.cpp
src/chainparamsbase.h
src/common/args.cpp
src/compressor.h
src/consensus/params.h
src/consensus/tx_check.cpp
src/consensus/tx_check.h
src/consensus/tx_verify.cpp
src/consensus/tx_verify.h
src/core_io.cpp
src/init.cpp
src/interfaces/chain.h
src/kernel/bitcoinkernel.cpp
src/kernel/bitcoinkernel.h
src/kernel/bitcoinkernel_wrapper.h
src/kernel/chainparams.cpp
src/kernel/chainparams.h
src/node/interfaces.cpp
src/node/miner.cpp
src/node/mining_types.h
src/node/psbt.cpp
src/node/psbt.h
src/primitives/transaction.cpp
src/primitives/transaction.h
src/qt/bitcoinunits.cpp
src/qt/guiconstants.h
src/qt/guiutil.cpp
src/qt/networkstyle.cpp
src/qt/psbtoperationsdialog.cpp
src/qt/transactiondesc.cpp
src/qt/transactionrecord.cpp
src/rpc/blockchain.cpp
src/rpc/mempool.cpp
src/rpc/net.cpp
src/rpc/rawtransaction.cpp
src/rpc/rawtransaction_util.cpp
src/rpc/util.cpp
src/rpc/util.h
src/script/sign.cpp
src/test/CMakeLists.txt
src/test/fuzz/coins_view.cpp
src/test/fuzz/psbt.cpp
src/test/fuzz/transaction.cpp
src/test/kernel/test_kernel.cpp
src/test/pow_tests.cpp
src/test/sighash_tests.cpp
src/test/transaction_tests.cpp
src/test/txospenderindex_tests.cpp
src/test/versionbits_tests.cpp
src/txmempool.cpp
src/txmempool.h
src/util/chaintype.cpp
src/util/chaintype.h
src/util/moneystr.cpp
src/util/moneystr.h
src/validation.cpp
src/wallet/coinselection.cpp
src/wallet/receive.cpp
src/wallet/rpc/coins.cpp
src/wallet/rpc/spend.cpp
src/wallet/rpc/transactions.cpp
src/wallet/spend.cpp
src/wallet/spend.h
src/wallet/wallet.cpp
test/functional/test_framework/util.py
test/functional/test_runner.py
```

### Complete untracked files at audit start (31)

```text
fairbit-docs/PHASE_B_ARCHITECTURAL_ASSESSMENT.md
fairbit-docs/PHASE_C_ASERT_ANALYSIS.md
fairbit-docs/PHASE_C_CONSENSUS_SPECIFICATION.md
fairbit-docs/PHASE_C_GENESIS_DESIGN.md
fairbit-docs/PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md
fairbit-docs/PHASE_C_MONETARY_POLICY_ANALYSIS.md
fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md
fairbit-docs/PHASE_C_NETWORK_PARAMETERS.md
fairbit-docs/PHASE_C_TEST_STRATEGY.md
fairbit-docs/PHASE_D0_ARCHITECTURE_OPTIONS.md
fairbit-docs/PHASE_D0_CHAIN_AWARE_MONETARY_ARCHITECTURE.md
fairbit-docs/PHASE_D0_IMPLEMENTATION_ROADMAP.md
fairbit-docs/PHASE_D0_MONETARY_CALL_PATH_MAP.md
fairbit-docs/PHASE_D1_MONETARY_API_CHANGES.md
fairbit-docs/PHASE_D1_MONETARY_IMPLEMENTATION_REPORT.md
fairbit-docs/PHASE_D1_REMAINING_BLOCKERS.md
fairbit-docs/PHASE_D1_TEST_RESULTS.md
fairbit-docs/PHASE_D2_IMPLEMENTATION_REPORT.md
fairbit-docs/PHASE_D2_MONETARY_VERIFICATION.md
fairbit-docs/PHASE_D2_NETWORK_PARAMETERS.md
fairbit-docs/PHASE_D2_REMAINING_BLOCKERS.md
fairbit-docs/PHASE_D2_TEST_RESULTS.md
fairbit-docs/research/asert_reference.py
fairbit-docs/research/monetary_simulation.py
fairbit-docs/research/monetary_vectors.json
fairbit-docs/research/monetary_verification.py
src/consensus/monetary.h
src/test/fairbit_tests.cpp
src/test/monetary_tests.cpp
test/functional/feature_fairbit_regtest.py
test/functional/feature_fairbit_testnet.py
```

This audit adds only:

```text
fairbit-docs/PHASE_D21_INDEPENDENT_AUDIT.md
```

---

## 2. Findings

### CRITICAL

None.

### HIGH

None.

### MEDIUM

1. **Node and wallet fee-configuration arguments still use Bitcoin's
   21,000,000 limit.**
   - `CWallet::LoadWalletArgs()` in `src/wallet/wallet.cpp` calls
     single-argument `ParseMoney()` for `-mintxfee`, `-maxapsfee`,
     `-fallbackfee`, `-discardfee`, `-maxtxfee`, and `-consolidatefeerate`
     (lines 3032, 3048, 3061, 3076, 3088, 3106).
   - `node::ReadMiningArgs()` in `src/node/mining_args.cpp` calls
     single-argument `ParseMoney()` for `-blockmintxfee` (line 67).
   - `ApplyArgsManOptions()` in `src/node/mempool_args.cpp` calls
     single-argument `ParseMoney()` for `-incrementalrelayfee`,
     `-minrelaytxfee`, and `-dustrelayfee` (lines 62, 71, 86).
   - `ParseMoney(const std::string&)` in `src/util/moneystr.cpp` delegates to
     `ParseMoney(money_string, MAX_MONEY)` (line 45-48), so values above
     21,000,000 FBT are rejected even on Fairbit.
   - Normal small fee settings work. This is not a consensus defect and does
     not block ordinary node, wallet, or mining use. It does mean fee policy
     configuration is not fully chain-aware at the 210,000,000 FBT range.
   - `ParseFeeRate()` in `src/rpc/util.cpp` (line 127-131) also uses the
     single-argument `AmountFromValue()` and keeps the upstream 1 BTC/kvB cap.
   - Offline `bitcoin-tx` amount parsing in `src/bitcoin-tx.cpp` (lines 208,
     557-565, 651) also keeps the Bitcoin limit because the tool has no chain
     selection.

2. **`monetary_tests` still verifies the obsolete D.1 schedule, not the D.2
   schedule.**
   - `src/test/monetary_tests.cpp` defines
     `FAIRBIT_INITIAL_SUBSIDY{100 * COIN}` and
     `FAIRBIT_HALVING_INTERVAL{1'050'000}` (lines 27-29), and its vectors and
     totals use those values (`fairbit_subsidy_vectors` line 122,
     `fairbit_eras_and_totals` line 164).
   - The suite passes, but it does not test the current 500 FBT / 210,000-block
     chain parameters. The current schedule is covered by
     `src/test/fairbit_tests.cpp` (`fairbit_monetary_schedule_and_supply`).
   - `fairbit-docs/PHASE_D1_TEST_RESULTS.md` also still describes the old
     100 FBT / 1,050,000 schedule. This is a test/documentation consistency
     defect, not a consensus defect.

3. **IPC mining schema still uses Bitcoin's maximum and is unverified.**
   - `src/ipc/capnp/mining.capnp` line 15 defines
     `const maxMoney :Int64 = 2100000000000000;` (21,000,000 BTC), and
     `BlockWaitOptions.feeThreshold` defaults to `.maxMoney` (line 57).
   - `src/ipc/test/ipc_tests.cpp` line 29 statically asserts that this equals
     global `MAX_MONEY`.
   - The source `node::BlockWaitOptions::fee_threshold` default was changed to
     `std::numeric_limits<CAmount>::max()` in `src/node/mining_types.h`, but
     the IPC schema default was not changed.
   - `ENABLE_IPC=OFF` in the configured build, so this path was not compiled or
     tested. It is a mining-readiness integration gap, not an active
     consensus failure.

### LOW

1. **`MonetaryRules::IsValid()` does not validate the `schedule` enum value.**
   - `src/consensus/monetary.h` lines 41-48 check `max_money`,
     `initial_subsidy`, and `halving_interval`, but not `schedule`.
   - `PHASE_D2_MONETARY_VERIFICATION.md` says `IsValid()` includes a schedule
     check. That statement is inaccurate.
   - All chain constructors assign only valid enum constants, so there is no
     current runtime path that supplies an invalid schedule.

2. **`ConnectBlock()` accumulates fees with a post-addition range check.**
   - `src/validation.cpp` lines 2534-2535 do `nFees += txfee` and then
     `money.MoneyRange(nFees)`.
   - The Fairbit supply invariant keeps valid-chain accumulated fees below
     `max_money`, so this is not a practical overflow on a valid chain.
   - A pre-addition check would match the hardening already applied in
     `CheckTransaction()` and `Consensus::CheckTxInputs()`.

3. **Bitcoin witness signing now accepts amounts above Bitcoin's maximum.**
   - `MutableTransactionSignatureCreator::CreateSig()` in
     `src/script/sign.cpp` line 70 now checks only `amount < 0` for witness
     signing instead of `MoneyRange(amount)`.
   - This is intentional context-free signing support for Fairbit values, and
     Bitcoin validation still rejects values above `MAX_MONEY`.
   - It is a non-consensus behavior change for Bitcoin signing callers that
     pass an out-of-range amount directly.

4. **`TxToUniv()` dropped the upper `MoneyRange` display check.**
   - `src/core_io.cpp` lines 522-527 now check only `fee >= 0` when displaying
     a fee from undo data.
   - Valid Bitcoin transactions remain bounded by consensus, so this affects
     only display of malformed or out-of-range data.

5. **Networking fee-filter handling still uses global `MAX_MONEY`.**
   - `src/net_processing.cpp` line 5319 validates received fee filters with
     global `MoneyRange()`, and lines 5853-5855 use `MAX_MONEY` for the IBD
     filter and maximum-filter sentinel.
   - This is non-consensus and affects only extreme fee-filter values above
     21,000,000 FBT.

6. **CLI/help text omits Fairbit RPC port defaults.**
   - `src/bitcoin-cli.cpp` lines 145-172 and `src/init.cpp` lines 484-743
     build help strings from Bitcoin chain defaults only.
   - Actual default ports work through `BaseParams().RPCPort()` and
     `CreateBaseChainParams()`; this is cosmetic help-text incompleteness.

7. **Auxiliary kernel/tool paths are not fully Fairbit-aware or verified.**
   - `src/bitcoin-chainstate.cpp` line 174 selects only `REGTEST` or `MAINNET`.
   - `bitcoin-util` and `bitcoin-wallet` binaries were not rebuilt or tested in
     this audit; their source uses generic `SelectParams(args.GetChainType())`.
   - `test_kernel` checks Fairbit chain-parameter handles and the new
     consensus-parameter transaction-check API, but does not test a Fairbit
     transaction above Bitcoin's maximum through the C API.
   - GUI startup shortcut/autostart names in `src/qt/guiutil.cpp` still use
     "Bitcoin" branding for Fairbit chains. GUI is unbuilt.

---

## 3. Monetary Correctness

### 3.1 Source configuration

Both `FairbitTestNetParams` and `FairbitRegTestParams` in
`src/kernel/chainparams.cpp` set:

- `consensus.nInitialSubsidy = 500 * COIN` = `50,000,000,000` satoshis
- `consensus.nSubsidyHalvingInterval = 210'000`
- `consensus.nMaxMoney = 210'000'000 * COIN` = `21,000,000,000,000,000` satoshis
- `consensus.subsidy_schedule = Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS`
- `assert(consensus.GetMonetaryRules().IsValid())`
- genesis coinbase value `0`

`COIN` is `100,000,000` base units per FBT in `src/consensus/amount.h`.

### 3.2 Subsidy rule

`Consensus::MonetaryRules::GetSubsidy()` in `src/consensus/monetary.h`:

```text
height <= 0                         -> 0
era = (height - 1) / 210,000        for height > 0
era >= 64                           -> 0
subsidy = (500 * COIN) >> era       integer right shift
```

`GetBlockSubsidy()` in `src/validation.cpp` line 1834 delegates to
`consensusParams.GetMonetaryRules().GetSubsidy(nHeight)`.

### 3.3 Independent integer calculation

A separate temporary Python integer-only calculation was run outside the
repository. It did not use the C++ implementation. Results:

- Initial subsidy: `50,000,000,000` satoshis
- Era 0: `50,000,000,000`
- Era 1: `25,000,000,000`
- Era 35: `1`
- Era 36: `0`
- Era 35 heights: `7,350,001` through `7,560,000`
- Height `7,560,000`: `1` satoshi
- Height `7,560,001`: `0` satoshis
- Total across 36 nonzero eras: `20,999,999,968,500,000` satoshis
- Total in FBT: `209,999,999.9685`
- Maximum money: `21,000,000,000,000,000` satoshis
- Unissued remainder: `3,150,000` satoshis = `0.0315` FBT

These values match `src/test/fairbit_tests.cpp` and the D.2 monetary report.

### 3.4 Call-path trace

Verified chain-aware monetary use in:

- **Context-free transaction validation:** `CheckTransaction()` in
  `src/consensus/tx_check.cpp` uses `money.max_money` for per-output and
  accumulated-output checks before addition.
- **Input validation:** `Consensus::CheckTxInputs()` in
  `src/consensus/tx_verify.cpp` uses `money.MoneyRange()` and pre-addition
  checks for each input and accumulated input value. It uses
  `tx.GetValueOut(money.max_money)` and checks fee range.
- **Transaction value sum:** `CTransaction::GetValueOut(CAmount max_money)` in
  `src/primitives/transaction.cpp` checks each output and the sum before
  addition.
- **Block validation:** `CheckBlock()` in `src/validation.cpp` passes the
  chain's `MonetaryRules` to `CheckTransaction()`.
- **Block connection:** `Chainstate::ConnectBlock()` in `src/validation.cpp`
  uses chain money for `CheckTxInputs()`, accumulated fees, and coinbase
  value. Coinbase limit is `nFees + GetBlockSubsidy(height, consensus)`.
- **Mempool:** `MemPoolAccept::PreChecks()` in `src/validation.cpp` uses chain
  money for `CheckTransaction()` and `CheckTxInputs()`. `CTxMemPool::check()`
  in `src/txmempool.cpp` receives chain money from its callers.
- **Snapshots:** `ChainstateManager::PopulateAndValidateSnapshot()` in
  `src/validation.cpp` uses chain money for coin output range checks.
- **Mining:** `BlockAssembler`/coinbase construction in `src/node/miner.cpp`
  uses `GetBlockSubsidy()` and fees. `getblocktemplate` returned the correct
  Fairbit coinbase value in runtime verification.
- **RPC:** `getblockstats` in `src/rpc/blockchain.cpp`, `decodepsbt` and
  `analyzepsbt` in `src/rpc/rawtransaction.cpp`, `ParseOutputs` and
  `ParsePrevouts` in `src/rpc/rawtransaction_util.cpp`, and burn limits in
  `src/rpc/mempool.cpp` use chain money or chain-aware amount parsing.
- **Wallet:** `src/wallet/receive.cpp`, `src/wallet/wallet.cpp`,
  `src/wallet/rpc/coins.cpp`, `src/wallet/rpc/spend.cpp`,
  `src/wallet/rpc/transactions.cpp`, and `src/wallet/spend.cpp` use
  `wallet.chain().getMonetaryRules()` or chain-aware amount parsing.
- **PSBT:** `AnalyzePSBT()` in `src/node/psbt.cpp` takes `MonetaryRules`;
  RPC and Qt callers pass selected-chain rules. Fuzz callers pass Bitcoin
  rules.
- **Signing:** `src/script/sign.cpp` uses a nonnegative amount check for
  witness signing and a `std::numeric_limits<CAmount>::max()` missing-amount
  sentinel.
- **Kernel:** `btck_transaction_check()` in `src/kernel/bitcoinkernel.cpp`
  keeps Bitcoin rules for legacy compatibility. The new
  `btck_transaction_check_with_consensus_params()` uses the supplied
  consensus parameters. `btck_chain_parameters_create()` maps both Fairbit
  chain types.
- **Coinstats index:** `src/index/coinstatsindex.cpp` uses
  `GetBlockSubsidy(block.height, Params().GetConsensus())`.

### 3.5 Hidden Bitcoin limits

Global `MAX_MONEY` and global `MoneyRange()` in `src/consensus/amount.h`
remain unchanged. No Fairbit consensus validation path was found using the
global Bitcoin limit for transaction or block money checks.

Remaining Bitcoin-default limits are non-consensus or unverified paths:

- wallet and node fee argument parsing (MEDIUM finding 1)
- `ParseFeeRate()` 1 BTC/kvB cap
- offline `bitcoin-tx` amount parsing
- networking fee-filter cap
- IPC `mining.capnp` `maxMoney` and `feeThreshold` default
- display-only `TxToUniv()` upper-bound removal
- context-free signing amount check

---

## 4. Network Identity

Source-verified values in `src/kernel/chainparams.cpp`,
`src/chainparamsbase.cpp`, `src/util/chaintype.cpp`, and
`src/kernel/bitcoinkernel.h`:

| Item | Fairbit testnet | Fairbit regtest |
|---|---|---|
| Chain type | `FAIRBIT_TESTNET` | `FAIRBIT_REGTEST` |
| Chain string | `fairbit-testnet` | `fairbit-regtest` |
| Data directory | `fairbit-testnet` | `fairbit-regtest` |
| P2P port | `19377` | `19444` |
| RPC port | `19376` | `19443` |
| Magic | `46 42 54 02` | `46 42 54 03` |
| P2PKH prefix | `90` | `91` |
| P2SH prefix | `124` | `125` |
| WIF prefix | `155` | `156` |
| Extended public prefix | `04 46 42 56` | `04 46 42 58` |
| Extended secret prefix | `04 46 42 57` | `04 46 42 59` |
| Bech32 HRP | `tfbt` | `rfbt` |
| DNS seeds | empty | empty |
| Fixed seeds | empty | empty |
| Assumeutxo entries | none | none |
| Minimum chain work | null | null |
| Default assumevalid | null | null |

Genesis blocks:

| Item | Fairbit testnet | Fairbit regtest |
|---|---|---|
| Timestamp | `1767225600` | `1767225660` |
| Bits | `0x1e01ffff` | `0x207fffff` |
| Nonce | `253876` | `0` |
| Coinbase value | `0` | `0` |
| Coinbase output | `OP_RETURN` | `OP_RETURN` |
| Txid / merkle root | `f836d1031998d283142ac9c896a60ead516f7ca198a8ea1d1512a005d4074372` | `bf6b804baa36a285ebc0e1f00b9538ba17b27b98dd1d2817f14efd8d1f9fc609` |
| Block hash | `00000130f4f65445640202435c1544e48d76d804fcf426b30c43a5b3743ec383` | `249829b004df19e9e9c404b1afe8d6e8e62448536e6e41921553d11afce0c4ba` |

Independent Python verification reconstructed both coinbase transactions and
80-byte headers from the source parameters. It confirmed:

- both txids and merkle roots match the source assertions;
- both block hashes match the source assertions;
- both block hashes satisfy their compact proof-of-work targets.

Chain selection:

- `ChainTypeToString()` and `ChainTypeFromString()` in
  `src/util/chaintype.cpp` support both Fairbit names.
- `CreateChainParams()` in `src/chainparams.cpp` creates both Fairbit
  parameter objects.
- `CreateBaseChainParams()` in `src/chainparamsbase.cpp` supplies both data
  directories and RPC ports.
- `GetNetworkForMagic()` in `src/kernel/chainparams.cpp` maps both Fairbit
  magics.
- `ArgsManager::GetUnrecognizedSections()` in `src/common/args.cpp` recognizes
  both Fairbit config sections.
- `bitcoin-cli` chain-name output and Qt chain switches include both Fairbit
  types.
- Unknown chain selection was verified at runtime:
  `bitcoind -chain=notachain` printed `Error: Unknown chain notachain.` and
  exited without starting.

No public seed or fixed seed is configured for either Fairbit chain. The
runtime checks used `-listen=0 -maxconnections=0 -dnsseed=0 -discover=0` and
bound RPC to `127.0.0.1` only.

---

## 5. Bitcoin Compatibility

The diff was inspected for every modified upstream source file.

Confirmed unchanged for Bitcoin:

- Bitcoin mainnet, testnet, testnet4, signet, and regtest chain parameters
  were not edited; the Fairbit classes are appended after the existing
  Bitcoin classes in `src/kernel/chainparams.cpp`.
- Bitcoin genesis hashes remain:
  - mainnet `000000000019d6689c085ae165831e934ff763ae46a2a6c172b3f1b60a8ce26f`
  - testnet `000000000933ea01ad0ee984209779baaec3ced90fa3f408719526f8d77f4943`
  - regtest `0f9188f13cb7b2c71f2a335e3a4fc328bf5beb436012afca590b1a11466e2206`
- Global `MAX_MONEY` remains `21,000,000 * COIN`.
- Global `MoneyRange()` remains `nValue >= 0 && nValue <= MAX_MONEY`.
- Bitcoin initial subsidy remains `50 * COIN`.
- Bitcoin halving interval remains `210,000` blocks.
- Bitcoin network magic, ports, address prefixes, witness HRP, difficulty
  parameters, and deployment settings are unchanged.
- `BitcoinMonetaryRules()` defaults to the original Bitcoin rules.
- `GetBlockSubsidy()` preserves Bitcoin results for all valid nonnegative
  heights, including the 64-halving cutoff.
- Single-argument `ParseMoney()` and `AmountFromValue()` retain Bitcoin's
  21,000,000 limit.
- `init.cpp` and `rpc/net.cpp` checks changed from explicit `REGTEST` checks to
  `IsMockableChain()`; Bitcoin regtest remains mockable and other Bitcoin
  chains remain non-mockable.

Non-consensus Bitcoin behavior differences found:

- `GetSubsidy(-1)` now returns `0` instead of the old C++ division result
  `50 * COIN`. No validation path uses negative block heights.
- `MutableTransactionSignatureCreator::CreateSig()` no longer rejects witness
  signing amounts above Bitcoin's `MAX_MONEY`; Bitcoin validation still
  rejects such transactions.
- `TxToUniv()` no longer applies the upper `MoneyRange` check to displayed
  fees.
- `bitcoin-tx` missing-amount sentinel changed from `MAX_MONEY` to
  `std::numeric_limits<CAmount>::max()`.
- `BlockWaitOptions::fee_threshold` default changed from `MAX_MONEY` to
  `std::numeric_limits<CAmount>::max()`.

No Bitcoin consensus or monetary regression was found.

---

## 6. Difficulty and Consensus Review

### Fairbit testnet

- `powLimit`: `000001ffff000000000000000000000000000000000000000000000000000000`
- Target timespan: 14 days (`1,209,600` seconds)
- Target spacing: 600 seconds
- Retarget interval: 2016 blocks
- `fPowAllowMinDifficultyBlocks`: true
- `fPowNoRetargeting`: false
- `enforce_BIP94`: false
- BIP34/BIP65/BIP66/CSV/Segwit heights: 1
- `DEPLOYMENT_TESTDUMMY`: `NEVER_ACTIVE`, period 2016, threshold 1512

Why the proof-of-work limit changed:

- The first candidate `0000ffff...` failed the `pow_tests` sanity check
  `UintToArith256(powLimit) < targ_max`.
- `targ_max` is `2^256 / (4 * nPowTargetTimespan)`. The check protects the
  multiply in `CalculateNextWorkRequired()` from overflow when the actual
  timespan is clamped to at most four times the target timespan.
- The final limit `000001ffff...` satisfies the bound and passes
  `pow_tests/ChainParams_FAIRBIT_TESTNET_sanity`.
- The genesis block was regenerated for the final limit with bits
  `0x1e01ffff` and nonce `253876`.

Internal consistency:

- Genesis target is at or below `powLimit`.
- Target timespan is an exact multiple of target spacing.
- `CalculateNextWorkRequired()` clamps the actual timespan to
  `[timespan/4, timespan*4]`, then multiplies and divides using
  `arith_uint256`.
- The `powLimit < targ_max` bound makes the retarget multiplication safe for
  the configured 14-day timespan.
- Minimum-difficulty blocks are intentionally enabled for testnet, matching
  Bitcoin testnet-style behavior.
- BIP94 timewarp mitigation is not enabled on Fairbit testnet. This is a
  provisional test-network choice and a production decision.

### Fairbit regtest

- `powLimit`: `7fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff`
- Target timespan: 24 hours (`86,400` seconds)
- Target spacing: 600 seconds
- Retarget interval: 144 blocks
- `fPowAllowMinDifficultyBlocks`: true
- `fPowNoRetargeting`: true
- `enforce_BIP94`: configurable regtest option, default false
- Mockable chain: true
- Default consistency checks: true
- BIP34/BIP65/BIP66/CSV heights: 1
- Segwit height: 0
- `DEPLOYMENT_TESTDUMMY`: start 0, period 144, threshold 108

Regtest uses no retargeting and constant difficulty. The functional test
mined past height 144 and confirmed difficulty did not change.

### Provisional settings and open production decisions

Provisional:

- testnet `powLimit` and Bitcoin-style retargeting
- testnet minimum-difficulty rule and lack of BIP94
- regtest no-retargeting and mockable settings
- both chains' activation heights and testdummy deployment
- both chains' monetary schedule and network identity

Outstanding production decisions:

- production genesis block and proof-of-work target
- production difficulty algorithm (ASERT or other) and parameters
- production activation/deployment schedule
- production magic, ports, prefixes, HRP, and BIP44 coin type
- public seeds, bootstrap nodes, checkpoints, assumevalid, chainwork, and
  snapshot metadata
- production monetary schedule approval
- whether Fairbit becomes the default chain for branded binaries

No difficulty algorithm was modified by this audit.

---

## 7. Runtime Verification

All runtime checks used isolated temporary data directories and local RPC
ports. No public networking was enabled.

### Fairbit regtest manual check

- `getblockchaininfo` reported chain `fairbit-regtest`.
- Genesis hash matched source:
  `249829b004df19e9e9c404b1afe8d6e8e62448536e6e41921553d11afce0c4ba`.
- Initial difficulty: `4.656542373906925e-10`.
- Generated address: `rfbt1qk89na9jyy2qq6hhdmxms3sdw8g0zsvp7d0zdjr`.
- First mined block at height 1 had coinbase output value `500.0`.
- A wallet transaction entered the mempool and confirmed in the next block.
- The node created and used a separate `fairbit-regtest` data directory.
- `getblocktemplate` with `{"rules":["segwit"]}` returned height 2,
  `coinbasevalue` `50000000000`, bits `207fffff`, and weight limit `4000000`.
- Functional test `feature_fairbit_regtest.py` also passed, covering excessive
  coinbase rejection (`bad-cb-amount`), reorganisation, and no-retargeting
  behavior.

### Fairbit testnet functional check

`feature_fairbit_testnet.py` passed:

- chain reported `fairbit-testnet`
- genesis matched
  `00000130f4f65445640202435c1544e48d76d804fcf426b30c43a5b3743ec383`
- genesis output value was `0`
- separate `fairbit-testnet` data directory was used
- Bitcoin addresses were rejected

### Bitcoin regtest manual check

- `getblockchaininfo` reported chain `regtest`.
- Genesis hash matched
  `0f9188f13cb7b2c71f2a335e3a4fc328bf5beb436012afca590b1a11466e2206`.
- Generated address began with `bcrt1`.
- First mined block at height 1 had coinbase output value `50.0`.
- A wallet transaction entered the mempool and confirmed.
- The node used a separate `regtest` data directory.

### Unknown chain check

`bitcoind -chain=notachain` printed `Error: Unknown chain notachain.` and did
not start.

---

## 8. Test Evidence

### Builds

- Incremental build of `test_bitcoin`, `bitcoind`, `bitcoin-cli`, and
  `bitcoin-tx`: exit 0.
- Incremental build of isolated `test_kernel` and `bitcoinkernel`: exit 0.
- Configured build options: `RelWithDebInfo`, `BUILD_TESTS=ON`,
  `ENABLE_WALLET=ON`, `BUILD_GUI=OFF`, `BUILD_KERNEL_LIB=OFF`,
  `ENABLE_IPC=OFF`, `BUILD_FUZZ_BINARY=OFF`.

### Executed tests

| Test | Result | Evidence |
|---|---|---|
| `fairbit_tests` | Passed | 5/5 cases, 320 assertions |
| `monetary_tests` | Passed | 8/8 cases, 371 assertions; uses obsolete D.1 vectors |
| `pow_tests` | Passed | 17/17 cases, 1062 assertions |
| `versionbits_tests` | Passed | 2/2 cases, 59,364 assertions |
| `test_kernel` | Passed | 20/20 cases, 0 failed |
| `feature_fairbit_testnet.py` | Passed | exit 0, `Tests successful` |
| `feature_fairbit_regtest.py` | Passed | exit 0, `Tests successful` |
| Full configured CTest | Passed | 376 configured, 375 passed, 0 failed, 1 skipped (`script_assets_tests`), exit 0, 254.64 s |

The four focused unit suites were run together: 32 test cases passed with
61,117 assertions and exit 0.

### Compiled versus executed

Compiled and executed:

- `test_bitcoin` unit suites
- `bitcoind`, `bitcoin-cli`, `bitcoin-tx`
- isolated `bitcoinkernel` and `test_kernel`

Not built or not executed:

- GUI/Qt targets (`BUILD_GUI=OFF`); Qt source changes were not compiled or
  visually tested
- IPC targets (`ENABLE_IPC=OFF`)
- fuzz targets (`BUILD_FUZZ_BINARY=OFF`); no Fairbit-specific fuzz target
- `bitcoin-util` and `bitcoin-wallet` binaries were not rebuilt or tested
- no public testnet sync or multi-host network test
- no functional test crosses a 210,000-block halving boundary
- no Fairbit snapshot/assumeutxo test
- no production mainnet startup test
- no external security audit or performance benchmark

---

## 9. Outstanding Integration Audit

### Wallet fee configuration

`CWallet::LoadWalletArgs()` in `src/wallet/wallet.cpp` still uses
single-argument `ParseMoney()` for wallet fee arguments. This caps accepted
values at 21,000,000 FBT. Normal fee settings work, and the functional wallet
transaction passed. A production wallet fee-policy audit is still needed.

### Mining RPCs and pool/miner compatibility

- `getblocktemplate` works on Fairbit regtest and returns the correct
  500 FBT coinbase value.
- `generatetoaddress` works and produces the correct reward.
- `submitblock` rejects an excessive Fairbit coinbase with `bad-cb-amount`.
- `BlockAssembler` and coinbase construction use chain-aware subsidy.
- `BlockWaitOptions` source default uses the maximum `CAmount`, but the IPC
  Cap'n Proto schema still defaults `feeThreshold` to Bitcoin's `maxMoney`.
- External pool/miner compatibility with 500 FBT rewards and 210,000,000 FBT
  total supply has not been tested beyond the local template path.

### GUI

GUI is disabled in the configured build. Qt source changes for chain names,
units, PSBT analysis, transaction display, and dummy addresses were not
compiled or tested. The dummy address helper intentionally returns an invalid
address with an invalid checksum; runtime validation confirmed both Fairbit
dummy strings are invalid as intended. Startup shortcut/autostart branding
still uses "Bitcoin" names for Fairbit chains.

### IPC

IPC is disabled. The IPC mining schema still uses Bitcoin's `maxMoney` and
`feeThreshold` default. A chain-aware IPC schema decision and build/test are
needed before IPC-based mining clients can be considered Fairbit-ready.

### Snapshot handling

`PopulateAndValidateSnapshot()` uses chain-aware `MoneyRange()` for coin
values. Both Fairbit chains have no assumeutxo entries. No Fairbit snapshot
test exists.

### Kernel API

- `btck_chain_parameters_create()` supports both Fairbit chain types.
- `btck_transaction_check_with_consensus_params()` provides chain-aware
  context-free transaction checking.
- Legacy `btck_transaction_check()` intentionally keeps Bitcoin rules.
- `test_kernel` verifies Fairbit chain-parameter handles and the new API with
  mainnet consensus parameters, but does not test a Fairbit-range transaction
  through the C API.

### What can an independent Fairbit user do now?

Verified working on isolated Fairbit regtest/testnet:

- start a Fairbit node with `-chain=fairbit-regtest` or
  `-chain=fairbit-testnet`
- use a separate Fairbit data directory
- create a wallet and generate Fairbit addresses
- mine blocks and receive the 500 FBT first reward
- send and confirm a wallet transaction
- use `getblocktemplate` for mining templates
- reject Bitcoin addresses and excessive coinbase rewards

Not yet production-ready:

- production mainnet identity and launch
- public peer discovery and sync
- production difficulty/activation/monetary approval
- chain-aware fee-policy argument parsing at the full Fairbit range
- verified GUI, IPC, fuzz, external signer, hardware wallet, and pool/miner
  integration
- production security reporting channel

---

## 10. Verified Facts Versus Unverified Report Claims

### Verified

- Branch, HEAD, unstaged state, and `git diff --check` result.
- Fairbit chain types, strings, magic, ports, data directories, prefixes,
  HRPs, empty seeds, and empty snapshot metadata.
- Genesis hashes, merkle roots, zero-value coinbases, and proof-of-work
  validity.
- 500 FBT initial subsidy, 210,000-block interval, 210,000,000 FBT maximum,
  zero genesis reward, height formula, final nonzero height, first zero height,
  total issuance, and unissued remainder.
- Chain-aware validation, mempool, wallet, RPC, PSBT, mining, kernel, and
  snapshot call paths.
- Bitcoin genesis hashes, monetary constants, and network identity remain
  unchanged.
- Builds, focused unit suites, kernel tests, both Fairbit functional tests,
  full CTest, runtime node behavior, wallet transaction flow, mining template,
  and unknown-chain rejection.

### Unverified or qualified

- GUI and Qt source changes were not compiled or visually tested.
- IPC source and schema were not compiled or tested.
- Fuzz targets were not built or run.
- `bitcoin-util` and `bitcoin-wallet` binaries were not rebuilt or tested.
- No public testnet sync, long-running network test, or multi-host test was
  run.
- No functional test crosses a 210,000-block halving boundary.
- No Fairbit snapshot test exists.
- No production mainnet identity or launch exists.
- The D.2 report's statement that `monetary_tests` passes is true, but that
  suite still uses obsolete D.1 100 FBT / 1,050,000 vectors.
- The D.2 monetary document's statement that `IsValid()` checks the schedule
  is not true in the current source.
- No external security audit or production readiness review was performed.

---

## 11. Remaining Blockers

1. Production Fairbit mainnet identity, genesis, magic, ports, prefixes, HRP,
   BIP44 coin type, seeds, checkpoints, assumevalid, chainwork, and snapshot
   metadata.
2. Production difficulty algorithm and activation/deployment schedule.
3. Production approval of the monetary schedule; 500 FBT / 210,000 blocks is
   still provisional.
4. Chain-aware fee-policy argument parsing for wallet, mining, and mempool
   configuration.
5. IPC mining schema update for Fairbit monetary values and IPC build/test.
6. GUI build and verification.
7. Fuzz build and Fairbit-specific fuzz coverage.
8. Fairbit kernel C API boundary tests and auxiliary tool verification.
9. External signer, hardware wallet, wallet backup/restore, and pool/miner
   compatibility testing.
10. Production security reporting channel and release/process controls.

---

## 12. Recommended Next Implementation Phase

**Phase D.3: Mining-readiness and chain-aware policy hardening.**

Recommended order:

1. Make wallet, mining, and mempool fee-argument parsing chain-aware by
   passing the selected chain's monetary rules to `ParseMoney()`.
2. Update `monetary_tests.cpp` and D.1 documents to the current 500 FBT /
   210,000-block schedule, or make the tests derive from chain parameters.
3. Add a pre-addition fee accumulation check in `ConnectBlock()`.
4. Update or explicitly isolate the IPC mining schema for Fairbit values and
   build/test IPC.
5. Add Fairbit kernel C API tests for values above Bitcoin's maximum.
6. Build and test GUI and fuzz targets; verify Qt chain names, units, PSBT,
   and startup branding.
7. Add a Fairbit mining integration test that exercises `getblocktemplate`,
   external coinbase construction, `submitblock`, and pool-style reward
   handling.
8. Only after those items, proceed to production mainnet parameter decisions
   and public-network readiness work.

---

## Appendix A — Audit Commands and Evidence Summary

- Git inventory: WSL Git at branch `fairbit`, HEAD
  `f0ab1465925dae3a0bac3953e0a67793571cd4d0`; 70 modified tracked files;
  31 untracked files at start; no staged files; `git diff --check` exit 0.
- Independent issuance and genesis verification: temporary Python integer
  script outside the repository; matched all reported schedule and genesis
  values.
- Main incremental build: exit 0.
- Kernel incremental build: exit 0.
- Focused unit tests: 32 cases, 61,117 assertions, exit 0.
- Kernel tests: 20 cases, 0 failed.
- Fairbit functional tests: both exit 0.
- Full CTest: 376 configured, 375 passed, 1 skipped, 0 failed, exit 0.
- Runtime checks: isolated Fairbit regtest, Fairbit testnet, and Bitcoin
  regtest nodes; local RPC only; temporary data directories removed after
  each check.
