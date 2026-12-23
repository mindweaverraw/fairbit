# FAIRBIT — Phase D.2 Test Results

**Date:** 2026-12-17
**Branch:** `fairbit`
**Baseline HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`

## 1. Builds Verified

| Build | Configuration | Result |
|---|---|---|
| `test_bitcoin` | Existing `build/` (`RelWithDebInfo`, `BUILD_TESTS=ON`, `ENABLE_WALLET=ON`, `BUILD_GUI=OFF`, `BUILD_KERNEL_LIB=OFF`, `ENABLE_IPC=OFF`) | Exit 0 |
| `bitcoind` | Existing `build/` | Exit 0 |
| `bitcoin-cli` | Existing `build/` | Exit 0 |
| `bitcoin-tx` | Existing `build/` | Exit 0 |
| `bitcoinkernel` + `test_kernel` | Isolated `/tmp/fairbit-kernel-build` with `BUILD_KERNEL_LIB=ON`, `BUILD_KERNEL_TEST=ON` | Exit 0 |

GUI, IPC, and fuzz targets were not built because they are disabled in the
configured build. No compile error remained in the final build.

## 2. Focused Unit Suites

All commands used `./build/bin/test_bitcoin --run_test=<suite>`.

| Suite | Test cases | Result | Exit |
|---|---:|---|---:|
| `fairbit_tests` | 5 | Passed | 0 |
| `monetary_tests` | 8 | Passed | 0 |
| `pow_tests` | 17 | Passed | 0 |
| `versionbits_tests` | 2 | Passed | 0 |
| `validation_tests` | 5 | Passed | 0 |
| `amount_tests` | 4 | Passed | 0 |
| `transaction_tests` | 16 | Passed | 0 |
| `rpc_tests` | 15 | Passed | 0 |
| `wallet_tests` | 14 | Passed | 0 |
| `mempool_tests` | 5 | Passed | 0 |
| `psbt_tests` | 9 | Passed | 0 |
| `script_tests` | 21 | Passed | 0 |
| `coinstatsindex_tests` | 1 | Passed | 0 |
| `argsman_tests` | 16 | Passed | 0 |
| `key_io_tests` | 3 | Passed | 0 |
| `test_kernel` (isolated build) | 20 | Passed | 0 |

The kernel test binary ran all 20 cases with `--log_level=test_suite`; the
`btck_chainparams_tests` case now checks handle creation for both
`ChainType::FAIRBIT_TESTNET` and `ChainType::FAIRBIT_REGTEST`, in addition to
the existing signet cases. `test_kernel` ended with `*** No errors detected`.

## 3. Failures Found and Corrected During D.2

1. **Testnet pow limit exceeded retarget overflow bound.** The first candidate
   limit `0000ffff...` failed
   `pow_tests/ChainParams_FAIRBIT_TESTNET_sanity` because
   `UintToArith256(powLimit) < targ_max` was false for the 14-day timespan.
   The limit was changed to `000001ffff...`; the testnet genesis was mined
   again with bits `0x1e01ffff` and nonce `253876`, and all references were
   updated. `pow_tests` then passed (17 cases, exit 0).
2. **Functional wallet setup imported a Bitcoin testnet WIF.** The upstream
   deterministic test wallet key uses Bitcoin testnet prefixes, which
   Fairbit rejects. The regtest functional test now creates Fairbit wallets
   directly instead of importing that key.
3. **Functional testnet `-listen=0` conflicted with the framework bind
   argument.** The extra argument was removed; testnet started with the
   framework-assigned port.
4. **Functional regtest called the wrapped mining RPC directly.** Calls were
   changed to the framework `self.generatetoaddress(...)` helper with explicit
   Fairbit addresses and `sync_fun=self.no_op` where nodes are intentionally
   disconnected.

No production consensus check was removed or weakened to fix a test.

## 4. Functional Tests

Executed standalone with the build's test configuration:

```text
python3 test/functional/feature_fairbit_regtest.py --configfile=build/test/config.ini
python3 test/functional/feature_fairbit_testnet.py --configfile=build/test/config.ini
```

Both exited 0 with `Tests successful`.

Verified behavior:

- **Fairbit testnet:** starts at its own genesis hash
  `00000130f4f65445640202435c1544e48d76d804fcf426b30c43a5b3743ec383`,
  reports chain `fairbit-testnet`, uses data directory `fairbit-testnet`,
  genesis output value is 0, and Bitcoin addresses are rejected.
- **Fairbit regtest:** two nodes start at genesis hash
  `249829b004df19e9e9c404b1afe8d6e8e62448536e6e41921553d11afce0c4ba`,
  report chain `fairbit-regtest`, use data directories `fairbit-regtest`,
  generate `rfbt1...` Bech32 addresses, reject Bitcoin addresses, and mine the
  first block with a 500 FBT coinbase output.
- **Wallet and fees:** a wallet transaction is broadcast from node 0,
  confirmed, and the confirming coinbase output equals `500 FBT + fee`.
- **Excessive coinbase rejection:** a block with coinbase value
  `500 FBT + 1 satoshi` is rejected by `submitblock` with
  `bad-cb-amount`.
- **Reorganisation:** after disconnecting nodes, node 1 mines a longer chain;
  after reconnecting, both nodes converge on node 1's tip and node 0's old
  tip has `confirmations == -1`.
- **No-retargeting regtest:** after mining past height 144, reported
  difficulty is unchanged.
- **Invalid chain selection:** `bitcoind -chain=notachain` prints
  `Error: Unknown chain notachain.` and does not start.
- Both Fairbit functional tests are registered in
  `test/functional/test_runner.py`. The standalone invocations were used for
  verification because the in-tree test runner expects `test/config.ini`
  while this build generates `build/test/config.ini`.

## 5. Full Configured CTest Suite

Command:

```text
ctest --test-dir build -j2 --output-on-failure
```

Result:

- Exit 0
- 376 configured tests
- 375 passed
- 0 failed
- 1 skipped: `script_assets_tests` (reported by CTest as Skipped)
- Total real time: `266.17` seconds

## 6. Not Run / Limitations

- GUI was not compiled or tested (`BUILD_GUI=OFF`); Qt source edits were not
  exercised.
- IPC was not compiled or tested (`ENABLE_IPC=OFF`).
- Fuzz targets were not built or run; no Fairbit-specific fuzz target exists.
- No public testnet bootstrap, long-running sync, or multi-host network test
  was run; both networks are isolated and have no public seeds.
- No functional test crosses a 210,000-block halving boundary; exact subsidy
  era boundaries and totals are covered by `fairbit_tests` vectors.
- No production mainnet startup, genesis, launch, or readiness test was run
  because no production mainnet identity exists.
- No external security audit or independent performance benchmark was run.

## 7. Repository Audit

- `git diff --check` exited 0 at final audit.
- No staged changes (`git diff --cached` empty).
- No commits, amends, rebases, resets, cleans, stashes, or pushes.
- Branch remains `fairbit` at
  `f0ab1465925dae3a0bac3953e0a67793571cd4d0`.
- All D.1 and D.2 source/test/doc changes remain uncommitted; D.2 documents
  are under `fairbit-docs/`.
