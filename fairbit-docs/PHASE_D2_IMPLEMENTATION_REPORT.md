# FAIRBIT — Phase D.2 Implementation Report

**Date:** 2026-12-17
**Branch:** `fairbit`
**Baseline HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Status:** IMPLEMENTED FOR ISOLATED FAIRBIT TESTNET AND REGTEST ONLY.
Not a production mainnet launch.

## A. Authorization, Scope, and Baseline

Phase D.2 implements the isolated provisional FAIRBIT testnet and regtest
identities, the provisional 500 FBT monetary schedule, genesis blocks, tests,
documentation, builds, and a Git audit. It does not create a production
FAIRBIT mainnet identity, does not launch a network, and does not change
Bitcoin consensus or monetary behavior.

Baseline before edits:

- Branch `fairbit` at `f0ab1465925dae3a0bac3953e0a67793571cd4d0`.
- No staged changes, commits, pushes, resets, or deletions were performed.
- Phase B, C, D.0, and D.1 documentation and D.1 monetary work were preserved.
- All D.1 and D.2 changes remain uncommitted/unstaged in the working tree.

## B. D.1 Monetary Foundation Audit

The Phase D.1 chain-aware monetary layer was audited before adding chain
identity. Three defects were fixed without changing Bitcoin defaults:

1. `CheckTransaction()` now checks accumulated output value before signed
   addition so a Fairbit-range sum cannot overflow `CAmount`.
2. `Consensus::CheckTxInputs()` now checks individual and accumulated input
   values before signed addition.
3. `MonetaryRules::IsValid()` now requires
   `initial_subsidy <= max_money`.

Files: `src/consensus/monetary.h`, `src/consensus/tx_check.cpp`,
`src/consensus/tx_verify.cpp`. D.1 tests pass after the changes. The global
`MAX_MONEY = 21,000,000 * COIN`, global `MoneyRange()`, and all Bitcoin chain
parameters are unchanged.

## C. Chain Identity Implementation

Added two closed-enum chain types and all associated selection paths:

- `ChainType::FAIRBIT_TESTNET` with string `fairbit-testnet`;
- `ChainType::FAIRBIT_REGTEST` with string `fairbit-regtest`.

Updated chain selection and chain-specific plumbing in:

- `src/util/chaintype.h/.cpp`;
- `src/common/args.cpp` (config section recognition);
- `src/chainparamsbase.cpp/.h` (data directory, RPC port, chain names);
- `src/chainparams.cpp` (`CreateChainParams`);
- `src/kernel/chainparams.h/.cpp` (`FairbitTestNetParams`,
  `FairbitRegTestParams`, magic mapping);
- `src/kernel/bitcoinkernel.h/.cpp` and wrapper (kernel chain-type constants
  and creation mapping);
- `src/init.cpp`, `src/rpc/net.cpp`, `src/bitcoin-cli.cpp`;
- `src/qt/guiutil.cpp`, `src/qt/guiconstants.h`, `src/qt/networkstyle.cpp`.

The default chain remains Bitcoin mainnet. Unknown chain names still fail
with `Error: Unknown chain <name>.` (verified with `notachain`).

See `PHASE_D2_NETWORK_PARAMETERS.md` for exact magic, ports, data
directories, seeds, prefixes, HRP, and difficulty values.

## D. Genesis Block Construction

Each chain has its own mined genesis block with zero-value coinbase and
OP_RETURN message. No Bitcoin genesis block is reused.

- Testnet: timestamp `1767225600`, bits `0x1e01ffff`, nonce `253876`,
  txid/merkle
  `f836d1031998d283142ac9c896a60ead516f7ca198a8ea1d1512a005d4074372`,
  hash
  `00000130f4f65445640202435c1544e48d76d804fcf426b30c43a5b3743ec383`.
- Regtest: timestamp `1767225660`, bits `0x207fffff`, nonce `0`,
  txid/merkle
  `bf6b804baa36a285ebc0e1f00b9538ba17b27b98dd1d2817f14efd8d1f9fc609`,
  hash
  `249829b004df19e9e9c404b1afe8d6e8e62448536e6e41921553d11afce0c4ba`.

The testnet pow limit and genesis were adjusted after `pow_tests` found that
the first candidate pow limit exceeded the retarget overflow bound. The final
limit `000001ffff...` satisfies `UintToArith256(powLimit) < targ_max`, and
`pow_tests` passes.

## E. Provisional Monetary Schedule

Both chains configure:

- initial eligible-block subsidy `500 FBT` (`50,000,000,000` satoshis);
- halving interval `210,000` eligible blocks;
- maximum money `210,000,000 FBT` (`21,000,000,000,000,000` satoshis);
- zero genesis reward/premine;
- integer-only right shift;
- `era = (height - 1) / 210,000` for `height > 0`.

The initial subsidy and interval produce 36 nonzero eras, final nonzero
subsidy `1 sat`, first zero-subsidy block `7,560,001`, total issued
`20,999,999,996,850,000` satoshis, and unissued dust `3,150,000` satoshis.
This is a provisional test-network schedule, not an approved production
schedule. See `PHASE_D2_MONETARY_VERIFICATION.md`.

## F. Difficulty, Address, and Auxiliary Parameters

- Fairbit testnet uses Bitcoin-style 2016-block retargeting, 600-second
  spacing, 14-day timespan, min-difficulty blocks, and no `NEVER_ACTIVE`
  testdummy deployment.
- Fairbit regtest uses 600-second spacing, 144-block interval, 24-hour
  timespan, no retargeting, min-difficulty blocks, mockable chain, consistency
  checks enabled, and a configurable BIP94 option.
- Both have unique provisional Base58/WIF/extended-key prefixes and Bech32
  HRPs (`tfbt`, `rfbt`), empty seed lists, empty assumevalid/chainwork, and no
  snapshots.
- No ASERT, production activation schedule, public seed, DNS seed, BIP44 coin
  type, or production mainnet parameter was added.

## G. Tests Added and Verified

Unit tests added/extended:

- `src/test/fairbit_tests.cpp` (5 cases): chain selection args, network
  identity, monetary schedule/supply, transaction/input limits, address/WIF
  separation.
- `src/test/pow_tests.cpp`: Fairbit testnet/regtest chain parameter cases.
- `src/test/versionbits_tests.cpp`: Fairbit deployment cases.
- `src/test/kernel/test_kernel.cpp`: kernel chain-parameter handles for both
  Fairbit chain types.
- `src/test/CMakeLists.txt`: registered `fairbit_tests`.

Functional tests added and registered in `test/functional/test_runner.py`:

- `feature_fairbit_regtest.py`: chain identity, Fairbit data directory,
  address rejection, first reward 500 FBT, wallet transaction relay/confirm,
  fee-inclusive coinbase reward, excessive coinbase rejection
  (`bad-cb-amount`), reorganisation, and no-retargeting difficulty.
- `feature_fairbit_testnet.py`: testnet startup at its own genesis, zero
  genesis value, chain path, and Bitcoin-address rejection.

Test framework support was added in `test/functional/test_framework/util.py`
for the two Fairbit chain names. Testnet genesis/config values are checked.
Functional test regtest wallet setup creates Fairbit wallets directly because
the upstream deterministic testnet WIF prefix is invalid on Fairbit.

Exact commands and results are in `PHASE_D2_TEST_RESULTS.md`.

## H. Bitcoin Preservation and Safety

- Bitcoin `MAX_MONEY`, global `MoneyRange()`, subsidy schedule, chain
  parameters, genesis, ports, prefixes, deployments, and network magic are
  unchanged.
- Existing Bitcoin unit suites, including `monetary_tests`, `validation_tests`,
  `transaction_tests`, `wallet_tests`, `rpc_tests`, `mempool_tests`,
  `psbt_tests`, `script_tests`, `pow_tests`, and `versionbits_tests`, pass.
- Full configured CTest result is recorded in `PHASE_D2_TEST_RESULTS.md`.
- No production security claim is made. No production network was launched.
- No commit, push, stage, reset, clean, stash, rebase, or deletion was done.

## I. Documentation and Remaining Blockers

D.2 documents created under `fairbit-docs/`:

- `PHASE_D2_IMPLEMENTATION_REPORT.md` (this report);
- `PHASE_D2_NETWORK_PARAMETERS.md`;
- `PHASE_D2_MONETARY_VERIFICATION.md`;
- `PHASE_D2_TEST_RESULTS.md`;
- `PHASE_D2_REMAINING_BLOCKERS.md`.

`README.md` records the under-development Fairbit identity, retained Bitcoin
Core attribution and MIT license, and the absence of a verified security
reporting channel. Production mainnet identity, seeds, BIP44 coin type,
production activation/difficulty rules, GUI/IPC/fuzz verification, and a
security reporting channel remain blockers. See
`PHASE_D2_REMAINING_BLOCKERS.md`.

## J. Final Repository State and Acceptance

- Branch `fairbit` at baseline HEAD `f0ab1465925dae3a0bac3953e0a67793571cd4d0`.
- No commits, pushes, staged files, or destructive Git actions.
- Phase D.1 modifications and untracked D.1/D.2 source/tests remain uncommitted.
- `git diff --check` passed; no staged changes.
- This is a provisional isolated test-network implementation, not production
  Fairbit mainnet readiness.

Acceptance summary:

- [x] D.1 monetary foundation audited and overflow/validation issues fixed
- [x] Isolated `fairbit-testnet` and `fairbit-regtest` chain types and parameters
- [x] Unique genesis block for each Fairbit chain; zero genesis reward
- [x] Provisional 500 FBT / 210,000-block schedule and 210,000,000 FBT limit
- [x] Unique magic, ports, data dirs, address/WIF/ext-key prefixes, Bech32 HRP
- [x] No public seeds, assumevalid, snapshots, or chainwork
- [x] Bitcoin consensus and monetary behavior preserved
- [x] Unit, kernel, build, functional, and CTest checks run (results documented)
- [x] D.2 documentation and README updated
- [ ] Production Fairbit mainnet identity and launch — deliberately not done
- [ ] GUI/IPC/fuzz builds and production security/support channels — not done
