# FAIRBIT — PHASE D.3.1A: VERIFIED BASELINE PRESERVATION & D.4 READINESS GATE

Date: 2026-12-18
Mode: inspection and documentation only
Working directory: `/home/fairbitdev/projects/fairbit`

This report is the only file created or modified by Phase D.3.1A. No source, test, configuration,
consensus parameter or prior documentation file was changed.

## 1. Repository Identity

| Item | Verified value |
|---|---|
| `pwd -P` | `/home/fairbitdev/projects/fairbit` |
| `git rev-parse --show-toplevel` | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin remote | `https://github.com/mindweaverraw/fairbit.git` |
| Other project directories in `/home/fairbitdev/projects` | `fairbit`, `fairbit-verification` |

Identity matches the Phase D.3.1 closure report. Gate passes.

## 2. Baseline Git State (captured before creating this report)

### 2.1 Branch, HEAD, remote

- Branch: `fairbit`
- HEAD: `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
- Origin: `https://github.com/mindweaverraw/fairbit.git`
- HEAD and branch unchanged from Phase D.3.1.

### 2.2 Staged-file status

- `git diff --cached --name-only`: empty (0 files staged).

### 2.3 `git diff --check`

- Exit code: 0 (no whitespace errors).

### 2.4 `git diff --stat`

```
 README.md                              |  25 +++--
 src/bitcoin-cli.cpp                    |   8 +-
 src/bitcoin-tx.cpp                     |   5 +-
 src/chainparams.cpp                    |  10 ++
 src/chainparamsbase.cpp                |   4 +
 src/chainparamsbase.h                  |   2 +-
 src/common/args.cpp                    |   2 +
 src/common/types.h                     |   7 ++
 src/compressor.h                       |   3 +-
 src/consensus/params.h                 |  11 ++
 src/consensus/tx_check.cpp             |   8 +-
 src/consensus/tx_check.h               |   4 +-
 src/consensus/tx_verify.cpp            |  18 +--
 src/consensus/tx_verify.h              |   3 +-
 src/core_io.cpp                        |   3 +-
 src/init.cpp                           |  16 ++-
 src/interfaces/chain.h                 |   4 +
 src/ipc/capnp/mining.capnp             |   4 +-
 src/ipc/test/ipc_tests.cpp             |   1 +
 src/kernel/bitcoinkernel.cpp           |  18 ++-
 src/kernel/bitcoinkernel.h             |  26 +++++
 src/kernel/bitcoinkernel_wrapper.h     |   9 +-
 src/kernel/chainparams.cpp             | 200 +++++++++++++++++++++++++++++++++
 src/kernel/chainparams.h               |   4 +
 src/net_processing.cpp                 |  10 +-
 src/node/interfaces.cpp                |   4 +
 src/node/mempool_args.cpp              |   7 +-
 src/node/miner.cpp                     |  16 ++-
 src/node/mining_args.cpp               |   6 +-
 src/node/mining_args.h                 |   7 +-
 src/node/mining_types.h                |   5 +-
 src/node/psbt.cpp                      |  15 +--
 src/node/psbt.h                        |   4 +-
 src/primitives/transaction.cpp         |   8 +-
 src/primitives/transaction.h           |   4 +-
 src/psbt.cpp                           |   2 +-
 src/qt/bitcoinunits.cpp                |   3 +-
 src/qt/guiconstants.h                  |   2 +
 src/qt/guiutil.cpp                     |  24 +++-
 src/qt/networkstyle.cpp                |   2 +
 src/qt/psbtoperationsdialog.cpp        |   5 +-
 src/qt/transactiondesc.cpp             |   3 +-
 src/qt/transactionrecord.cpp           |   3 +-
 src/rpc/blockchain.cpp                 |  12 +-
 src/rpc/mempool.cpp                    |  11 +-
 src/rpc/net.cpp                        |   2 +-
 src/rpc/rawtransaction.cpp             |  12 +-
 src/rpc/rawtransaction_util.cpp        |  10 +-
 src/rpc/util.cpp                       |  23 +++-
 src/rpc/util.h                         |  10 +-
 src/script/sign.cpp                    |  28 +++--
 src/script/sign.h                      |   9 +-
 src/test/CMakeLists.txt                |   2 +
 src/test/fuzz/coins_view.cpp           |   4 +-
 src/test/fuzz/psbt.cpp                 |   2 +-
 src/test/fuzz/transaction.cpp          |   4 +-
 src/test/kernel/test_kernel.cpp        |  30 +++++
 src/test/pow_tests.cpp                 |  10 ++
 src/test/sighash_tests.cpp             |   2 +-
 src/test/transaction_tests.cpp         |  18 +--
 src/test/txospenderindex_tests.cpp     |   2 +-
 src/test/util/setup_common.cpp         |   2 +-
 src/test/versionbits_tests.cpp         |   4 +-
 src/txmempool.cpp                      |   4 +-
 src/txmempool.h                        |   3 +-
 src/util/chaintype.cpp                 |   8 +
 src/util/chaintype.h                   |   2 +
 src/util/moneystr.cpp                  |   9 +-
 src/util/moneystr.h                    |   5 +-
 src/validation.cpp                     |  37 +++---
 src/wallet/coinselection.cpp           |   5 +-
 src/wallet/receive.cpp                 |  12 +-
 src/wallet/rpc/coins.cpp               |   7 +-
 src/wallet/rpc/spend.cpp               |   4 +-
 src/wallet/rpc/transactions.cpp        |   2 +-
 src/wallet/scriptpubkeyman.cpp         |   4 +-
 src/wallet/scriptpubkeyman.h           |   6 +-
 src/wallet/spend.cpp                   |   2 +-
 src/wallet/spend.h                     |   5 +-
 src/wallet/wallet.cpp                  |  24 ++--
 test/functional/test_framework/util.py |   4 +-
 test/functional/test_runner.py         |   2 +
 82 files changed, 678 insertions(+), 189 deletions(-)
```

### 2.5 Complete tracked modified-file list (82 files)

```
README.md
src/bitcoin-cli.cpp
src/bitcoin-tx.cpp
src/chainparams.cpp
src/chainparamsbase.cpp
src/chainparamsbase.h
src/common/args.cpp
src/common/types.h
src/compressor.h
src/consensus/params.h
src/consensus/tx_check.cpp
src/consensus/tx_check.h
src/consensus/tx_verify.cpp
src/consensus/tx_verify.h
src/core_io.cpp
src/init.cpp
src/interfaces/chain.h
src/ipc/capnp/mining.capnp
src/ipc/test/ipc_tests.cpp
src/kernel/bitcoinkernel.cpp
src/kernel/bitcoinkernel.h
src/kernel/bitcoinkernel_wrapper.h
src/kernel/chainparams.cpp
src/kernel/chainparams.h
src/net_processing.cpp
src/node/interfaces.cpp
src/node/mempool_args.cpp
src/node/miner.cpp
src/node/mining_args.cpp
src/node/mining_args.h
src/node/mining_types.h
src/node/psbt.cpp
src/node/psbt.h
src/primitives/transaction.cpp
src/primitives/transaction.h
src/psbt.cpp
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
src/script/sign.h
src/test/CMakeLists.txt
src/test/fuzz/coins_view.cpp
src/test/fuzz/psbt.cpp
src/test/fuzz/transaction.cpp
src/test/kernel/test_kernel.cpp
src/test/pow_tests.cpp
src/test/sighash_tests.cpp
src/test/transaction_tests.cpp
src/test/txospenderindex_tests.cpp
src/test/util/setup_common.cpp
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
src/wallet/scriptpubkeyman.cpp
src/wallet/scriptpubkeyman.h
src/wallet/spend.cpp
src/wallet/spend.h
src/wallet/wallet.cpp
test/functional/test_framework/util.py
test/functional/test_runner.py
```

### 2.6 Complete untracked-file list (before this report)

```
5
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
fairbit-docs/PHASE_D21_INDEPENDENT_AUDIT.md
fairbit-docs/PHASE_D2_IMPLEMENTATION_REPORT.md
fairbit-docs/PHASE_D2_MONETARY_VERIFICATION.md
fairbit-docs/PHASE_D2_NETWORK_PARAMETERS.md
fairbit-docs/PHASE_D2_REMAINING_BLOCKERS.md
fairbit-docs/PHASE_D2_TEST_RESULTS.md
fairbit-docs/PHASE_D3_1_FINAL_CLOSURE_REPORT.md
fairbit-docs/PHASE_D3_1_IMPLEMENTATION_REPORT.md
fairbit-docs/PHASE_D3_1_PARSING_CALLSITE_AUDIT.md
fairbit-docs/PHASE_D3_1_REGRESSION_TEST_RESULTS.md
fairbit-docs/PHASE_D3_1_REMAINING_BLOCKERS.md
fairbit-docs/PHASE_D3_2_IMPLEMENTATION_REPORT.md
fairbit-docs/PHASE_D3_2_MINING_RPC_RESULTS.md
fairbit-docs/PHASE_D3_2_PARSING_CALLSITE_AUDIT.md
fairbit-docs/PHASE_D3_2_PARSING_TEST_ANALYSIS.md
fairbit-docs/PHASE_D3_2_REGRESSION_TEST_RESULTS.md
fairbit-docs/PHASE_D3_2_REMAINING_BLOCKERS.md
fairbit-docs/PHASE_D3_2_WALLET_FUNCTIONAL_RESULTS.md
fairbit-docs/PHASE_D3_3_IMPLEMENTATION_REPORT.md
fairbit-docs/PHASE_D3_3_MINING_RPC_RESULTS.md
fairbit-docs/PHASE_D3_3_PARSER_ROOT_CAUSE.md
fairbit-docs/PHASE_D3_3_REGRESSION_RESULTS.md
fairbit-docs/PHASE_D3_3_REMAINING_BLOCKERS.md
fairbit-docs/PHASE_D3_3_WALLET_RESULTS.md
fairbit-docs/PHASE_D3_IMPLEMENTATION_REPORT.md
fairbit-docs/PHASE_D3_MINING_READINESS.md
fairbit-docs/PHASE_D3_MONETARY_INTEGRATION.md
fairbit-docs/PHASE_D3_REMAINING_BLOCKERS.md
fairbit-docs/PHASE_D3_TEST_RESULTS.md
fairbit-docs/PHASE_D3_WALLET_RPC_VERIFICATION.md
fairbit-docs/research/
src/consensus/monetary.h
src/test/fairbit_tests.cpp
src/test/monetary_tests.cpp
test/functional/feature_fairbit_regtest.py
test/functional/feature_fairbit_testnet.py
```

After this task, the only additional untracked file is this report:
`fairbit-docs/PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md`.

The zero-byte root file `5` is preserved (0 bytes, mtime Dec 17 14:26). Its provenance is
unknown and it was not touched.

### 2.7 `git status --short` summary

- Modified tracked files: 82 (` M` entries listed in 2.5).
- Staged: 0.
- Untracked: 53 entries before this report (listed in 2.6), including the `fairbit-docs/` directory
  entries and the pre-existing stray file `5`.
- No deleted or renamed tracked files.

## 3. Build Configuration and Outputs

Build directory: `/home/fairbitdev/projects/fairbit/build` (pre-existing CMake configuration).

| CMakeCache key | Value |
|---|---|
| `CMAKE_HOME_DIRECTORY` | `/home/fairbitdev/projects/fairbit` |
| `CMAKE_BUILD_TYPE` | `RelWithDebInfo` |
| `BUILD_TESTS` | `ON` |
| `ENABLE_WALLET` | `ON` |
| `ENABLE_IPC` | `OFF` |
| `CMAKE_MAKE_PROGRAM` | `/usr/bin/gmake` |

Existing binaries in `build/bin/`:

| File | Size (bytes) | Timestamp |
|---|---:|---|
| `test_bitcoin` | 649,193,288 | Dec 18 09:11 |
| `bitcoind` | 308,789,848 | Dec 18 09:13 |
| `bitcoin-cli` | 23,714,032 | Dec 18 09:13 |
| `bitcoin-tx` | 52,122,832 | Dec 18 09:14 |
| `bitcoin-wallet` | 141,809,584 | Dec 18 09:14 |

Other build artifacts and object files are preserved. No build or configure command was run in
Phase D.3.1A.

## 4. Report-to-Repository Consistency Check

Compared `fairbit-docs/PHASE_D3_1_FINAL_CLOSURE_REPORT.md` with actual repository state:

| Claim in D.3.1 report | Actual state | Result |
|---|---|---|
| Branch `fairbit`, HEAD `f0ab1465...`, origin `mindweaverraw/fairbit` | Same | Consistent |
| `git diff --stat`: 82 files, 678 insertions, 189 deletions | Same | Consistent |
| `git diff --check` exit 0 | Exit 0 | Consistent |
| `git diff --cached` empty | Empty (0 files) | Consistent |
| Untracked `src/consensus/monetary.h`, `src/test/monetary_tests.cpp`, `src/test/fairbit_tests.cpp`, `feature_fairbit_regtest.py`, `feature_fairbit_testnet.py` | All present | Consistent |
| Stray 0-byte root file `5` preserved | Present, 0 bytes | Consistent |
| Build outputs `test_bitcoin`, `bitcoind`, `bitcoin-cli`, `bitcoin-tx`, `bitcoin-wallet` | All present with reported sizes | Consistent |
| Fee-sign assertion in `feature_fairbit_regtest.py` corrected to `< Decimal("0")` | Line 99 is `assert tx_info["fee"] < Decimal("0")` | Consistent |
| CTest result: 154 passed, 1 skipped (`script_assets_tests`), 5 not run | CTest log tail shows the same 5 not-run entries and 1 skipped | Consistent |
| CMake config: RelWithDebInfo, `BUILD_TESTS=ON`, `ENABLE_WALLET=ON`, `ENABLE_IPC=OFF` | Same | Consistent |

No discrepancy was found. No lengthy tests were rerun in this phase; the CTest results are taken
from the log written during D.3.1 (`/tmp/fairbit_ctest.log`).

## 5. Outstanding Test and Verification Limitations

1. **IPC not compiled or tested**: `ENABLE_IPC=OFF` in the current build configuration and no
   `capnp` binary is present. IPC schema (`src/ipc/capnp/mining.capnp`) and `src/ipc/test/ipc_tests.cpp`
   changes have not been compiled or run. The roadmap document notes IPC tests apply
   "if IPC is enabled".
2. **Five auxiliary CTest entries not run** (their test binaries were not built):
   `univalue_test`, `univalue_object_test`, `noverify_tests_DISCOVERY_FAILURE`,
   `tests_DISCOVERY_FAILURE`, `secp256k1.exhaustive_tests`. These are non-Fairbit subprojects.
   `script_assets_tests` is skipped by the test suite itself.
3. **Offline `bitcoin-tx`** still uses Bitcoin `MAX_MONEY` defaults because it has no chain
   parameters. This is documented and is not a consensus path.
4. **Fairbit mainnet** is not implemented or claimed; only `fairbit-testnet` and `fairbit-regtest`
   exist.
5. **Functional verification scope**: mining, wallet and RPC checks ran on isolated
   regtest/testnet networks. No public network was used.

## 6. D.4 Readiness Assessment

### 6.1 What D.3.1 conclusively verified
- Fairbit monetary rules and their validation (`MonetaryRules`, `IsValid`, chain parameter
  initialization).
- Fairbit subsidy schedule for all 36 eras and boundary heights, plus max supply accounting.
- Bitcoin monetary behaviour preservation.
- Chain-aware monetary call-site audit across consensus, mining, RPC, wallet, signing and Qt code.
- Successful build of `test_bitcoin`, `bitcoind`, `bitcoin-cli`, `bitcoin-tx`, `bitcoin-wallet`.
- Unit and consensus test results (monetary, fairbit, 54 consensus-related cases; 154/160 CTest
  entries pass, 1 skipped, 5 auxiliary not run).
- Functional mining, wallet and RPC behaviour on Fairbit regtest and chain startup on Fairbit
  testnet.

### 6.2 What remains unverified
- IPC schema and tests (IPC disabled, no `capnp`).
- The five auxiliary non-Fairbit CTest entries.
- Offline `bitcoin-tx` chain-aware monetary behaviour (documented limitation).
- Mainnet behaviour (not part of the current implementation scope).

### 6.3 Does any issue block D.4?
No known issue blocks D.4. IPC verification is not proven to be a D.4 dependency: the project
roadmap lists IPC tests only "if IPC is enabled", and IPC is disabled in the current configuration.
The 5 auxiliary CTest entries are outside the Fairbit source changes. The offline `bitcoin-tx`
limitation is not a consensus path.

### 6.4 Risk from the modified working tree
All Fairbit work exists only as uncommitted working-tree changes (82 modified tracked files plus
untracked source/test files and documentation). This is a preservation risk, not a technical
blocker:
- An accidental reset, clean, checkout, stash or branch switch would destroy the work.
- The diff mixes D.1–D.3.1 changes with no commit checkpoints; review of later changes relies on
  this baseline.
- Several Fairbit implementation files are untracked, so `git diff` does not show them.

### 6.5 Safeguards before D.4 begins
1. Keep the working tree unchanged unless an authorized phase explicitly asks for edits.
2. Do not run `git reset`, `git clean`, `git checkout`, `git stash`, `git rebase`, or branch
   switches.
3. Keep `build/` and its artifacts; do not delete or recreate it.
4. Preserve the zero-byte root file `5` until its provenance is established.
5. Capture a fresh `git status --short`, `git diff --stat`, and `git diff --check` before and
   after any later phase.
6. If durable checkpointing of the D.1–D.3.1 work is wanted before D.4, obtain explicit user
   authorization for a commit; it is not authorized here.
7. Any D.4 task that enables IPC must first arrange `capnp` and build/test IPC.

## 7. Phase D.3.1A Decision

**D.4 readiness: READY WITH CONDITIONS.**

Reasons:
- The repository identity and Phase D.3.1 report match the actual state.
- The monetary consensus implementation was built and verified by unit, consensus and functional
  tests.
- No blocking technical defect or unresolved consensus issue is known.
- Conditions: preserve the uncommitted working tree without destructive Git commands, keep the
  existing build artifacts, and verify IPC separately if D.4 enables IPC. The 5 auxiliary CTest
  entries remain not run and offline `bitcoin-tx` keeps its documented Bitcoin-limit default.

Phase D.4 was not started. Work stops here pending explicit authorization.
