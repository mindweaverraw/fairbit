# FAIRBIT — Phase D.1 Test Results

**Date:** 2026-12-17
**Branch:** `fairbit`
**Baseline HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`

## 1. Builds Verified

| Build | Configuration | Result |
|---|---|---|
| `test_bitcoin` | Existing `build/` (`RelWithDebInfo`, `BUILD_TESTS=ON`, `ENABLE_WALLET=ON`, `BUILD_GUI=OFF`, `BUILD_KERNEL_LIB=OFF`) | Exit 0 |
| `bitcoin-tx` | Existing `build/` | Exit 0 |
| `bitcoinkernel` + `test_kernel` | Isolated `/tmp/fairbit-kernel-build` with `BUILD_KERNEL_LIB=ON`, `BUILD_KERNEL_TEST=ON`, wallet/GUI/IPC/binaries OFF | Exit 0 |

Kernel compile note: the first isolated kernel build found one defect in the
new C API implementation: a dereference of the already-reference return from
`btck_ConsensusParams::get()`. It was fixed in `src/kernel/bitcoinkernel.cpp`;
the rebuild and `test_kernel` passed.

GUI and IPC were disabled in both configurations and were not compiled.

## 2. Focused Unit Suites

All commands used `./build/bin/test_bitcoin --run_test=<suite>` unless noted.

| Suite | Test cases | Result | Exit |
|---|---:|---|---:|
| `monetary_tests` | 8 | Passed | 0 |
| `validation_tests` | 5 | Passed | 0 |
| `amount_tests` | 4 | Passed | 0 |
| `transaction_tests` | 16 | Passed | 0 |
| `rpc_tests` | 15 | Passed | 0 |
| `wallet_tests` | 14 | Passed | 0 |
| `mempool_tests` | 5 | Passed | 0 |
| `psbt_tests` | 9 | Passed | 0 |
| `script_tests` | 21 | Passed | 0 |
| `coinstatsindex_tests` | 1 | Passed | 0 |
| `test_kernel` (isolated build) | 20 | Passed | 0 |

Two initial `monetary_tests` failures occurred because of test-code mistakes:
an incorrect 12.5 BTC satoshi literal and an input-precondition case that did
not satisfy `CheckTxInputs()` requirements. The test code was corrected; final
runs passed. No production check was removed or weakened.

## 3. Monetary Coverage Exercised

`src/test/monetary_tests.cpp` covers:

- Bitcoin defaults: global `MAX_MONEY` unchanged, default rules valid, Bitcoin
  subsidy preservation and 64-halving cutoff.
- All 74 approved FAIRBIT subsidy vectors, including height 0 = 0, first
  eligible block = 100 FBT, all era boundaries, final non-zero subsidy of one
  satoshi, first zero-subsidy block and permanence of zero thereafter.
- Era/issuance totals across the 34-era schedule and final money supply.
- Cross-chain transaction checks: values valid on FAIRBIT but above Bitcoin
  `MAX_MONEY` rejected under Bitcoin rules and accepted under FAIRBIT rules;
  output-total and negative checks.
- `CTransaction::GetValueOut()` boundaries at both chain maxima and overflow
  handling.
- `Consensus::CheckTxInputs()` boundaries at both chain maxima and expected
  reject reasons.
- Amount parsing/display/compression behavior with explicit maximums.

The explicit consensus-parameter kernel check is in
`src/test/kernel/test_kernel.cpp` and passed as part of `test_kernel`.

## 4. Full Configured Unit Suite

Command:

```text
ctest --test-dir build --output-on-failure -j2
```

Result:

- Exit 0
- 375 configured tests
- 374 passed
- 1 skipped: `script_assets_tests` (reported as Skipped by the project's
  configured test harness)
- Total real time: 295.88 seconds

## 5. Not Run / Limitations

- No FAIRBIT functional or integration test was run because no FAIRBIT chain
  identity or `ChainType` exists; creating one is explicitly blocked by the
  Phase 4 owner-decision boundary.
- GUI tests were not run; `BUILD_GUI=OFF`. GUI source changes were not compiled.
- IPC tests were not run; `ENABLE_IPC=OFF`.
- Fuzz targets were not built; affected fuzz call sites were updated to compile
  against the new signatures, but no fuzz run was performed.
- No claim is made that a FAIRBIT node can start, mine, sync, validate a
  genesis block, load a snapshot or run FAIRBIT RPC/wallet integration. Those
  require owner-approved chain identity in
  `PHASE_D1_REMAINING_BLOCKERS.md`.

## 6. Repository Integrity Checks

- `git diff --check` passed before final delivery.
- No staged files.
- No commits, amends, rebases or pushes.
- Baseline branch and HEAD remain `fairbit` at
  `f0ab1465925dae3a0bac3953e0a67793571cd4d0`.
- Source changes are limited to monetary architecture, validation plumbing,
  non-consensus consumer updates, kernel API addition and related tests.
