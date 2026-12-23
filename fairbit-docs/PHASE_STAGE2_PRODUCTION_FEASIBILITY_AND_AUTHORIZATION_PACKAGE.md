# FAIRBIT — STAGE 2 PRODUCTION FEASIBILITY AND AUTHORIZATION PACKAGE

**Date:** 2026-12-22
**Phase:** Stage 2 production feasibility and authorization preparation (documentation only)
**Repository:** `/home/fairbitdev/projects/fairbit`
**Branch:** `fairbit`
**HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Mode:** Read-only inspection and documentation. No source, test, build or report edit.
**Status:** **FEASIBILITY ASSESSMENT COMPLETE — PRODUCTION IMPLEMENTATION NOT AUTHORIZED — STAGE 2 IMPLEMENTATION NOT AUTHORIZED**

---

## Evidence labels used in this report

| Label | Meaning |
|---|---|
| **OBSERVED** | Directly read from the current repository files, Git state, or build metadata during this phase. |
| **INFERRED** | A conclusion derived from observed evidence. Not directly executed or tested in this phase. |
| **RECOMMENDED** | A technical recommendation. Not an approval and not a decision. |
| **UNRESOLVED** | Requires explicit owner decision. |

This report does not modify production rules, consensus code, tests, CMake, build configuration, genesis, network parameters, or historical reports. No build or test was run. No genesis block was mined or generated. No commit or staging was done.

---

## 1. Executive Summary

**Overall feasibility verdict: FEASIBLE WITH CONDITIONS — production implementation is NOT AUTHORIZED.**

Fairbit production is technically reachable from the current codebase, but the repository is not production-ready. The monetary engine is in good shape. The production chain, difficulty rules, genesis block, network identity, wallet identity and release process are not built or approved.

Key conclusions:

1. **Monetary architecture: conditionally ready.** The chain-specific monetary design is implemented and Stage 1 test-only verification passed for synthetic production rules (100 FBT, 1,050,000-block interval, 210,000,000 FBT maximum, Interpretation A, integer-only, downward rounding). Global Bitcoin `MAX_MONEY` and global `MoneyRange` remain unchanged, as approved (`src/consensus/amount.h:26-27`; `src/consensus/monetary.h:30-104`).
2. **Production chain type: absent.** There is no `ChainType::FAIRBIT`. The enum has only `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST` (`src/util/chaintype.h:10-20`). The chain-parameter factories, CLI switches, base params, kernel API, GUI and functional test framework currently cover only the two provisional Fairbit test chains.
3. **Difficulty: major unresolved production blocker.** There is no ASERT implementation in `src/`. Current difficulty is Bitcoin's periodic retarget logic (`src/pow.cpp:13-133`). The approved 60-second production spacing is not compatible with a 14-day/2,016-block retarget assumption without explicit design. Difficulty algorithm and parameters need an owner decision.
4. **Genesis: no production genesis exists.** The two Fairbit genesis blocks are test-only, zero-value, OP_RETURN designs (`src/kernel/chainparams.cpp:741-750` and `834-843`). A production genesis design must be approved, generated reproducibly outside consensus source, cross-verified, and then frozen. No production values are invented in this report.
5. **Network identity: not approved.** Phase C proposals exist (`fairbit-docs/PHASE_C_NETWORK_PARAMETERS.md`), but no production magic, ports, prefixes, HRP, seeds, coin type or defaults are approved. Proposed values must not be treated as final.
6. **Wallet and tooling: partial.** Most wallet and RPC paths use chain monetary rules (`src/node/interfaces.cpp:569-572`; `src/wallet/receive.cpp:34,42,83,90,154`; `src/wallet/wallet.cpp:1736,2220,2264`). Legacy defaults and tools still use Bitcoin limits (`src/wallet/wallet.cpp:3016`; `src/rpc/util.cpp:117-130`; `src/bitcoin-tx.cpp:208,557-566`). Hardware-wallet, external-signer, backup and coin-type compatibility are not verified.
7. **Security and release: no certification, no disclosure process, no release process.** `README.md:15-20` states no verified Fairbit security disclosure channel exists. No independent review, reproducible-build attestation, signed release or incident-response plan exists.
8. **Testing: Stage 1 evidence covers monetary rules only.** Stage 1 passed 18/18 `monetary_tests` and 5/5 `fairbit_tests`, plus four mandatory regression suites. GUI, IPC, fuzz and benchmark targets are disabled in the current build (`build/CMakeCache.txt:38,54,57,379`). Functional tests cover provisional chains only.
9. **Many owner decisions remain.** Section 14 registers 35 production decisions. None is approved by this report. Recommendations are not approvals.

**Recommendation:** do not authorize production implementation as one large change. Approve decisions first, then authorize small, separately gated production phases in the order in Section 15. Stage 2 implementation remains **NOT AUTHORIZED**.

---

## 2. Stage 1 Closure Reference

**OBSERVED — Stage 1 closure document:**

| Item | Verified value |
|---|---|
| Report path | `fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md` |
| Report size | 90,454 bytes, 1,837 lines |
| Report SHA-256 | `c69e59df77f5a5e783543c6188348a71892360ef61e38f1e6ec0083aaad4091c` |
| Report Git status | untracked (`??`) |
| Stage 1 verdict recorded | PASS within Stage 1 test-only scope; Gate G1 passed |
| Authorized source/test file | `src/test/monetary_tests.cpp` only |
| `src/test/monetary_tests.cpp` SHA-256 | `38f3a47c72d011ce13bea720e4d7f02a3f1165d51814cc43cfb65e12aeef32e6` |
| Protected `.save` file SHA-256 | `e27ba5ac56d5fa06f22b9dbe88905679c775674956c5f8749325c1d2509ce74c` |

Stage 1 evidence summary (from the completion report, not rerun in this phase):

- Three consecutive autonomous verification cycles passed.
- `monetary_tests`: 18/18 passed (10 pre-existing + 8 new production/preservation tests). CTest #70 passed.
- `fairbit_tests`: 5/5 passed. CTest #71 passed.
- Mandatory regressions passed: `amount_tests` 4/4, `compress_tests` 6/6, `transaction_tests` 16/16, `validation_tests` 5/5.
- Independent arithmetic confirmed 34 nonzero eras, total `20,999,999,988,450,000` satoshis, residual `11,550,000`, last nonzero height `35,700,000`, first zero height `35,700,001`.
- Stage 1 built incremental up-to-date checks only; no clean rebuild was performed.
- Stage 1 tests use synthetic `Consensus::MonetaryRules` and synthetic `Consensus::Params`. They do **not** prove production chain wiring.
- Stage 1 report states Stage 2, production chain identity, genesis, activation, difficulty, production parameters and launch remain **NOT AUTHORIZED / NOT ESTABLISHED**.

**OBSERVED — documented correction:** the Stage 1 report Section A.5 item 9 provisional total was corrected from `20,999,999,968,500,000` to `20,999,999,996,850,000` (line 1692), with an evidence note at line 1158 that Sections 17.2-17.4 exit-code markers were terminal observations, not literal raw-log contents. The older untracked historical report `fairbit-docs/PHASE_D21_INDEPENDENT_AUDIT.md:327` still contains the old provisional total; it was not modified because historical reports are read-only.

**Current source counts (OBSERVED):** `src/test/monetary_tests.cpp` contains 15 `BOOST_AUTO_TEST_CASE` and 3 `BOOST_FIXTURE_TEST_CASE` definitions (18 cases), matching the Stage 1 closure evidence. `src/test/fairbit_tests.cpp` contains 5 `BOOST_AUTO_TEST_CASE` definitions.

---

## 3. Existing Architecture Baseline

### 3.1 Repository identity and preservation baseline (OBSERVED at start of this phase)

| Item | Observed value |
|---|---|
| Working directory / Git root | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin | `https://github.com/mindweaverraw/fairbit.git` |
| Upstream | `https://github.com/bitcoin/bitcoin.git` |
| Modified tracked files | 82 |
| Staged files | 0 |
| Tracked diff stat | `82 files changed, 678 insertions(+), 189 deletions(-)` |
| `git diff --check` | exit 0, no output |
| Untracked paths (`git status --porcelain -uall`) | 72 |
| Total `git status --porcelain -uall` entries | 154 (82 modified + 72 untracked) |
| Tracked file hash manifest | 3,021 entries saved outside the repo |
| Untracked file hash manifest | 72 entries saved outside the repo |
| Root zero-byte file `5` | present, SHA-256 `e3b0c442...b7852b855` |
| Existing build binaries | `bitcoind`, `bitcoin-cli`, `bitcoin-tx`, `bitcoin-wallet`, `test_bitcoin` |
| Existing target report before this phase | absent |

**Baseline preservation method:** SHA-256 manifests for tracked and untracked files, status, diffstat and `git diff --check` output were written to `/tmp/fairbit_stage2_baseline_20261222/`. This report is the only new repository file expected after this phase.

### 3.2 Existing Fairbit documentation (OBSERVED)

All documents are in `fairbit-docs/`. Existing untracked historical reports include Phase B, Phase C, D.0, D.1, D.2, D.3, D.3.1-D.3.3, D.4A-D.4H and D.4H.1-D.4H.3, plus the Stage 1 completion report and `PHASE_D4H3_STAGE1_AUTHORIZATION_CLARIFICATION_REPORT.md.save`. Controlling documents for this package:

| Document | Role |
|---|---|
| `PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md` | Historical production monetary policy approval (2026-12-16). |
| `PHASE_D4B_PRODUCTION_MONETARY_SPECIFICATION_OWNER_APPROVAL.md` | Owner selection of production monetary specification (2026-12-18). |
| `PHASE_D4C_FINAL_MONETARY_CONVENTION_AND_MAX_MONEY_DECISION_REVIEW.md` | Interpretation A vs B and max-money analysis. |
| `PHASE_D4D_MONETARY_VALIDATION_ARCHITECTURE_AND_OWNER_DECISION_REVIEW.md` | Chain-specific validation architecture review. |
| `PHASE_D4F_CONSOLIDATED_OWNER_MONETARY_APPROVAL_AND_IMPLEMENTATION_READINESS_AUDIT.md` | Consolidated approval record for D4D-001, D4D-002A, D4D-002B, D4D-003. |
| `PHASE_D4G_MONETARY_IMPLEMENTATION_DESIGN_AND_CONSENSUS_CHANGE_PLAN.md` | Monetary implementation design, call paths, test matrix, proposed stages. |
| `PHASE_D4H_OUTSTANDING_DECISIONS_AND_IMPLEMENTATION_AUTHORIZATION_READINESS.md` | 16-item outstanding decision register (D4H-001 to D4H-016). |
| `PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md` | Stage 1 test-only closure and evidence. |
| `PHASE_C_NETWORK_PARAMETERS.md` | Proposed network identity options and values (not approved). |
| `PHASE_C_GENESIS_DESIGN.md` | Proposed genesis design method (values not finalized). |
| `PHASE_C_ASERT_ANALYSIS.md` | Proposed ASERT difficulty research (not approved, no code). |
| `PHASE_C_TEST_STRATEGY.md` | Proposed test matrix and acceptance checks. |
| `PHASE_D2_NETWORK_PARAMETERS.md`, `PHASE_D2_REMAINING_BLOCKERS.md`, `PHASE_D3_1_REMAINING_BLOCKERS.md` | Provisional implementation and blocker history. |

### 3.3 Controlling approved monetary decisions (OBSERVED / OWNER APPROVED, implementation not authorized)

| Decision ID | Subject | Approved value |
|---|---|---|
| D4D-001 | Subsidy height convention | Interpretation A |
| D4D-002A | Maximum supply | 210,000,000 FBT = 21,000,000,000,000,000 satoshis |
| D4D-002B | Validation architecture | Option 2 — chain-specific `Consensus::MonetaryRules`; do not change global `MAX_MONEY` / `MoneyRange` |
| D4D-003 | Test-network disposition | Option A — preserve provisional test profile separately |

Existing Stage 1 completion report records these as `OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED`.

### 3.4 Current provisional Fairbit implementation (OBSERVED)

`src/util/chaintype.h:10-20` defines only two Fairbit chain types: `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST`.

`src/kernel/chainparams.cpp` defines:

| Chain | Class / lines | Monetary parameters | Spacing | Difficulty |
|---|---|---|---|---|
| `FAIRBIT_TESTNET` | `FairbitTestNetParams`, lines 692-777 | 500 FBT initial, 210,000 interval, 210,000,000 FBT max, `FAIRBIT_ELIGIBLE_BLOCKS`, lines 698-701 | 600 s (`10 * 60`, line 712) | Bitcoin periodic retarget, `fPowAllowMinDifficultyBlocks = true`, `fPowNoRetargeting = false`, `powLimit = 000001ffff...`; test-only genesis at lines 738-750 |
| `FAIRBIT_REGTEST` | `FairbitRegTestParams`, lines 783-870 | 500 FBT initial, 210,000 interval, 210,000,000 FBT max, `FAIRBIT_ELIGIBLE_BLOCKS`, lines 791-794 | 600 s (`10 * 60`, line 805) | `fPowAllowMinDifficultyBlocks = true`, `fPowNoRetargeting = true`, `powLimit = 7fff...`; test-only genesis at lines 831-843 |

Provisional test chain identity values (OBSERVED):

| Parameter | `FAIRBIT_TESTNET` | `FAIRBIT_REGTEST` |
|---|---|---|
| Chain string | `fairbit-testnet` | `fairbit-regtest` |
| Message start | `46 42 54 02` | `46 42 54 03` |
| P2P port | 19377 | 19444 |
| RPC port | 19376 | 19443 |
| Data directory | `fairbit-testnet` | `fairbit-regtest` |
| Base58: PUBKEY / SCRIPT / SECRET | 90 / 124 / 155 | 91 / 125 / 156 |
| Extended pub / priv prefixes | `04 46 42 56` / `04 46 42 57` | `04 46 42 58` / `04 46 42 59` |
| Bech32 HRP | `tfbt` | `rfbt` |
| Seeds / fixed seeds | empty | empty |
| Minimum chain work / assume-valid | zero / empty | zero / empty |
| Genesis timestamp | 1767225600 | 1767225660 |
| Genesis `nBits` | `0x1e01ffff` | `0x207fffff` |
| Genesis output value | 0 | 0 |

Sources: `src/kernel/chainparams.cpp:692-777`, `783-870`; `src/chainparamsbase.cpp:53-56`.

### 3.5 Current build and test infrastructure (OBSERVED)

| Setting | Value | Source |
|---|---|---|
| CMake generator | Unix Makefiles | `build/CMakeCache.txt:595` |
| Build type | RelWithDebInfo | `build/CMakeCache.txt:100` |
| `BUILD_TESTS` | ON | `build/CMakeCache.txt:63` |
| `BUILD_GUI` | OFF | `build/CMakeCache.txt:57` |
| `ENABLE_IPC` | OFF | `build/CMakeCache.txt:379` |
| `BUILD_FUZZ_BINARY` | OFF | `build/CMakeCache.txt:54` |
| `BUILD_BENCH` | OFF | `build/CMakeCache.txt:38` |
| Test registration | `build/src/test/CTestTestfile.cmake` has 310 `add_test` entries (grep count; D.4H reported 160 `ctest -N` entries at that time) | inspected |

Existing Fairbit functional tests (OBSERVED):

- `test/functional/feature_fairbit_testnet.py`: checks `fairbit-testnet` identity, genesis hash, data directory, rejected Bitcoin addresses.
- `test/functional/feature_fairbit_regtest.py`: checks regtest identity, 500 FBT first reward, template coinbase value, 210,000,000 FBT RPC boundary, wallet transaction, valid/excessive coinbase block, reorg, no-retargeting.
- Registered in `test/functional/test_runner.py:105-106`; config writer handles Fairbit chain names at `test/functional/test_framework/util.py:529-531`.

### 3.6 Existing production-related blockers (OBSERVED)

1. No production `ChainType::FAIRBIT` (`src/util/chaintype.h:10-20`).
2. No production `CChainParams` class or factory (`src/kernel/chainparams.h:195-206`; `src/kernel/chainparams.cpp:692-870` has test classes only).
3. No production genesis block, hash, timestamp, message, target or script.
4. No ASERT code and no difficulty design wired for 60-second production spacing (`src/pow.cpp:13-133`).
5. No production network identity (magic, P2P/RPC ports, datadir, prefixes, HRP, seeds, coin type).
6. No production activation schedule or deployments.
7. No production chain work, assume-valid or snapshot metadata.
8. Bitcoin global monetary defaults remain in legacy helpers/tools (`src/rpc/util.cpp:117-130`, `src/bitcoin-tx.cpp:208,557-566`, `src/wallet/wallet.cpp:3016`).
9. GUI (`BUILD_GUI=OFF`), IPC (`ENABLE_IPC=OFF`), fuzz and benchmark builds are unavailable.
10. `README.md:15-20` explicitly states no verified security disclosure channel exists.
11. No production wallet compatibility verification (BIP44 coin type, hardware wallets, external signers, backup/restore).
12. No independent security review, reproducible-build attestation or release process.

---

## 4. Approved Monetary Specification

**OBSERVED — controlling specification (must not be reinterpreted):**

| Parameter | Approved value |
|---|---|
| Initial block subsidy | 100 FBT = 10,000,000,000 satoshis |
| Target block spacing | 60 seconds |
| Halving interval | 1,050,000 eligible blocks |
| Maximum supply | 210,000,000 FBT = 21,000,000,000,000,000 satoshis |
| Precision | 8 decimal places; `COIN = 100,000,000` |
| Genesis reward | 0 |
| Premine | None |
| Subsidy schedule | Interpretation A: height `<= 0` gives 0; for height `>= 1`, `era = (height - 1) / 1,050,000`; subsidy = `10,000,000,000 >> era`; era `>= 64` gives 0 |
| Arithmetic | Consensus subsidy/range arithmetic: integer-only; no floating point; downward truncation |
| Residual | Unissued rounding residual remains unissued |
| Expected total issuance | 20,999,999,988,450,000 satoshis (209,999,999.8845 FBT) |
| Expected residual | 11,550,000 satoshis (0.1155 FBT) |
| Last nonzero subsidy height | 35,700,000 (era 33, subsidy 1 satoshi) |
| First zero subsidy height | 35,700,001 |
| Nonzero eras | 34 |

**Approved architecture constraints:**

- Do not change global Bitcoin `MAX_MONEY` (`src/consensus/amount.h:26`) or global `MoneyRange` (`src/consensus/amount.h:27`).
- Use chain-specific `Consensus::MonetaryRules` (`src/consensus/monetary.h:30-94`) carried by `Consensus::Params` (`src/consensus/params.h:91-135`).
- Maintain explicit chain context.
- Preserve existing provisional Fairbit testnet and regtest monetary settings independently (D4D-003): 500 FBT / 210,000 blocks / 600 seconds / 210,000,000 FBT maximum.

**OBSERVED current implementation match:**

- `Consensus::MonetaryRules` fields: `max_money`, `initial_subsidy`, `halving_interval`, `schedule` (`src/consensus/monetary.h:30-34`).
- `MoneyRange` uses instance `max_money` (`src/consensus/monetary.h:36-39`).
- `IsValid` limits `max_money <= INT64_MAX / 2` and requires valid schedule (`src/consensus/monetary.h:41-54`).
- `GetSubsidy` implements `BITCOIN_HALVING` and `FAIRBIT_ELIGIBLE_BLOCKS` with integer shifting only (`src/consensus/monetary.h:57-94`).
- `BitcoinMonetaryRules()` preserves Bitcoin defaults and has `static_assert` equality to global `MAX_MONEY` (`src/consensus/monetary.h:98-104`).
- Consensus call paths use chain rules: `CheckTransaction` (`src/consensus/tx_check.cpp:19-67`), `CheckTxInputs` (`src/consensus/tx_verify.cpp:170-220`), `GetValueOut` (`src/primitives/transaction.cpp:98-108`), `GetBlockSubsidy` (`src/validation.cpp:1834-1837`), `CheckBlock` (`src/validation.cpp:3921-3972`), `ConnectBlock` (`src/validation.cpp:2298,2534-2538,2602-2606`), mempool (`src/validation.cpp:796-890`; `src/txmempool.cpp:431,534`).
- No `double` or `float` in `src/test/monetary_tests.cpp` (Stage 1 report; source search previously confirmed).

**Consensus versus policy arithmetic (OBSERVED):** the integer-only rule applies to consensus subsidy and monetary range calculations (`CAmount`, `Consensus::MonetaryRules`, `GetValueOut` and validation paths). It does not mean all policy code is float-free. Policy and fee-estimation code uses floating point: the rolling minimum fee-rate calculation uses `double` (`src/txmempool.cpp:884,893`, including `double halflife` and a cast to `double`), and fee-estimation statistics use floating-point calculations (`src/policy/fees/block_policy_estimator.cpp`). Fee, relay and estimation policy and fee rounding are registered as S2D-033 and must be audited separately from integer consensus monetary arithmetic.

**INFERRED:** the approved monetary logic itself needs no rewrite. Production work is parameter wiring to a production chain context plus verification with production values through real chain, mining, wallet, RPC and reorg tests.

---

## 5. Production Chain Architecture

This section lists every subsystem needed for a production `ChainType::FAIRBIT`. No file was edited.

### 5.1 ChainType definitions

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | `enum class ChainType` at `src/util/chaintype.h:10-20`: `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST`. String conversion at `src/util/chaintype.cpp:12-28` and `32-51`. |
| Required production integration | Add `ChainType::FAIRBIT` (name subject to approval). Add string conversion (`fairbit` proposed). Update every exhaustive `switch (ChainType)` so compiler warnings catch omissions. Kernel C enum and wrapper additions if kernel API is in scope (`src/kernel/bitcoinkernel.h:549-550`; `src/kernel/bitcoinkernel_wrapper.h:52-53`). |
| Dependencies | Chain string decision (S2D-012); network identity; chain params factory. |
| Bitcoin regression risks | Adding an enum member can break exhaustive switches in files not covered by the GUI/IPC build. Missing cases are mostly compile-time due to `assert(false)` switches, but tests that loop over chain types (`src/test/versionbits_tests.cpp:449`) must be updated. |
| Required tests | Enum round-trip, string parsing, unknown chain rejection, all switch coverage, kernel wrapper enum if built. |
| Safe to proceed? | Yes as a small, separately authorized task after chain identity approval. Not authorized now. |

### 5.2 Chain parameter factories and chain params classes

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | `CreateChainParams` switch at `src/chainparams.cpp:133-172`; `SelectParams` at 175-179. `CChainParams` getters and factories at `src/kernel/chainparams.h:90-112,195-206`. Production-like template exists as `FairbitTestNetParams` (`src/kernel/chainparams.cpp:692-777`) and `FairbitRegTestParams` (783-870). |
| Required production integration | New production class (name e.g. `FairbitMainParams`, not fixed), factory declaration and switch cases, args readers (`MainNetOptions` or new options), consensus fields set to approved production values, production network identity, genesis, seeds, bootstrap values. |
| Dependencies | S2D-002, S2D-003..S2D-021, genesis freeze. |
| Bitcoin regression risks | If `ChainType::MAIN` is replaced instead of adding a new type, all Bitcoin mainnet tests and upstream compatibility break (Phase C Option 2 risk). Recommended Option 1 preserves Bitcoin mainnet. |
| Required tests | Chain params sanity (`src/test/pow_tests.cpp:213-215` pattern; `src/test/fairbit_tests.cpp:100-190`), monetary parameter assertions, isolation from Bitcoin and provisional test values, kernel params tests (`src/test/kernel/test_kernel.cpp:679-700,1380`). |
| Safe to proceed? | Yes only after decisions and genesis are approved. |

### 5.3 Kernel chain-type mappings

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | C API values `btck_ChainType_FAIRBIT_TESTNET` (5), `_REGTEST` (6) at `src/kernel/bitcoinkernel.h:549-550`; C++ wrapper enum at `src/kernel/bitcoinkernel_wrapper.h:52-53`; parameter factory switch at `src/kernel/bitcoinkernel.cpp:843-866`. |
| Required production integration | Add production kernel enum value, wrapper mapping and factory case if kernel API is included in production scope. |
| Dependencies | ChainType addition, C API numbering policy. |
| Bitcoin regression risks | Changing existing C enum numeric values is ABI-breaking. Only append. Kernel tests may assert enum count. |
| Required tests | Kernel chain params creation, enum stability, chain-aware `CheckTransaction` tests (`src/test/kernel/test_kernel.cpp:1366-1382`). |
| Safe to proceed? | Yes if kernel API is in scope; owner must decide whether production kernel exposure is required. |

### 5.4 Node startup and initialization

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | `SetupServerArgs` builds base and chain params for every chain (`src/init.cpp:483-500`). `SelectParams` called during init via `src/common/init.cpp:43`. Chain read at `src/init.cpp:974`. `src/init.cpp:1190` special-cases `MAIN`. |
| Required production integration | Add production base/chain params variables to server args defaults, any production-specific help text, default chain selection policy if Fairbit-branded binaries should default to Fairbit instead of Bitcoin mainnet (currently default is `ChainType::MAIN`, `src/common/args.cpp:955`), and check special cases that branch on `MAIN` (for example `src/init.cpp:1190`). |
| Dependencies | Chain params, base params, default-chain decision (S2D-012), binary naming (S2D-015). |
| Bitcoin regression risks | Changing the default chain breaks Bitcoin-mode expectations and tests. Recommendation: keep default `main` unless the owner explicitly approves a branded default. |
| Required tests | Node startup on each chain, config section warning behavior (`src/common/args.cpp:154-164`), datadir separation, `-chain` and `-fairbit` flag tests. |
| Safe to proceed? | After chain identity and default policy approval. |

### 5.5 CLI chain selection

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | `src/common/args.cpp:912-955` (`GetChainType`, `GetChainArg`) handles `-chain`, `-regtest`, `-signet`, `-testnet`, `-testnet4`. `LIST_CHAIN_NAMES` at `src/chainparamsbase.h:46` lists seven names. CLI RPC port help and chain label at `src/bitcoin-cli.cpp:145-174,434-451`. |
| Required production integration | Add production chain string to `LIST_CHAIN_NAMES`, `ChainTypeFromString`/`ToString`, `GetUnrecognizedSections` available sections (`src/common/args.cpp:154-164`), CLI switch and help text. Optionally add `-fairbit` flag (Phase C lists as unresolved). `bitcoin-tx`, `bitcoin-wallet`, `bitcoin-util` call `SelectParams` (`src/bitcoin-tx.cpp:103`; `src/bitcoin-wallet.cpp:91`; `src/bitcoin-util.cpp:83`). |
| Dependencies | S2D-012, S2D-015, S2D-025 for offline tool policy. |
| Bitcoin regression risks | Argument combination validation must reject multi-chain flags. Adding `-fairbit` is additive; changing defaults is not. |
| Required tests | Unit tests for parsing and mutual exclusion; functional CLI tests; config section recognition. |
| Safe to proceed? | After chain-name and flag decision. |

### 5.6 RPC initialization

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | RPC layer is chain-agnostic; RPC port comes from `CBaseChainParams` (`src/chainparamsbase.cpp:42-57`). RPC monetary callers mostly pass chain `max_money` (`src/rpc/rawtransaction_util.cpp:135,248`, `src/rpc/mempool.cpp:130,145,383,1446,1454` per D.4H; `src/rpc/blockchain.cpp:1881` uses target spacing). Single-argument `AmountFromValue`/`ParseFeeRate` default to `MAX_MONEY` (`src/rpc/util.cpp:117-130`). |
| Required production integration | Add production RPC port to chain base params. Audit every RPC call site for chain-aware monetary range. Decide offline tool behavior. Ensure RPC help text is correct. |
| Dependencies | S2D-014, S2D-025. |
| Bitcoin regression risks | Changing shared helpers' defaults would break Bitcoin compatibility. Use explicit chain-aware overloads. |
| Required tests | RPC amount boundaries 0, 1 satoshi, max, max+1, negative; fee parsing; wallet RPC boundaries; `getblocktemplate`, `getblockchaininfo` chain field. |
| Safe to proceed? | Yes after port and tool policy decisions; no consensus risk. |

### 5.7 P2P networking

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | Message magic comes from `Params().MessageStart()` at `src/net.cpp:728`, checked at `src/net.cpp:763-764`; V1/V2 transport and BIP324 use it (`src/net.cpp:1097`, `src/bip324.cpp:37`). `GetNetworkForMagic` maps magics to chain types (`src/kernel/chainparams.cpp:918-944`). Fixed seeds and DNS seeds come from chain params (`src/kernel/chainparams.h:101-104`). Default P2P port from chain params (`src/kernel/chainparams.h:91`). |
| Required production integration | Add production magic to `GetNetworkForMagic`, production default P2P port, seed lists (proposed empty at launch), user agent policy, `nMinimumChainWork` and `defaultAssumeValid` (proposed zero/empty at launch). Ensure no Bitcoin bootstrap values leak. |
| Dependencies | S2D-013, S2D-014, S2D-016, S2D-018, S2D-006, S2D-007. |
| Bitcoin regression risks | Magic collision would cause cross-network handshakes and address-book/snapshot confusion; `addrdb.cpp:43,107`, `protocol.cpp:10-11`, `node/blockstorage.cpp:1118` compare magic. Do not alter existing magics. |
| Required tests | Magic equality/inequality against all Bitcoin and Fairbit test networks; `GetNetworkForMagic` round-trip; two production nodes handshake; wrong-magic rejection; peer discovery only via approved seeds; address-book isolation. |
| Safe to proceed? | Only after magic/ports/seeds/chainwork approval. |

### 5.8 GUI chain selection

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | `src/qt/guiutil.cpp:105-155` has per-chain dummy bech32 addresses and `IsFairbitChain` covering only test chains. `src/qt/networkstyle.cpp:19-27,84-95` maps chain type to app name/colors. `src/qt/guiconstants.h:56-57` defines Fairbit testnet/regtest app names. `src/qt/intro.cpp:143` selects chain; `src/qt/bitcoin.cpp:606` creates network style from chain. `src/qt/forms/overviewpage.ui:195,221` has stale 21,000,000 BTC labels per D.4H/D.4G. |
| Required production integration | Add production cases to dummy address switch, network style table, app name constant, currency display policy (`CURRENCY_UNIT` is `BTC` at `src/policy/feerate.h` per D.4G), stale label removal, placeholder text. |
| Dependencies | S2D-016 (HRP), S2D-015 (app name/binary), S2D-023 (display unit), GUI build setup. |
| Bitcoin regression risks | Exhaustive switch compile errors if production enum is added and GUI is built later; stale hard-coded 21M labels are wrong for both Bitcoin and Fairbit UX. |
| Required tests | GUI build, address placeholder/validation per chain, unit display, amount entry boundaries, window title/branding, no Bitcoin address accepted on Fairbit. |
| Safe to proceed? | Not now: GUI is disabled (`BUILD_GUI=OFF`) and design is unverified. Conditional on GUI scope decision. |

### 5.9 Data-directory selection

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | Base params data dir at `src/chainparamsbase.cpp:42-57`. `ArgsManager::GetDataDir` appends `BaseParams().DataDir()` (`src/common/args.cpp` data-dir methods; default Bitcoin root `~/.bitcoin` at `src/common/args.cpp` `GetDefaultDataDir`). Config/settings files remain `bitcoin.conf`/`settings.json` (`src/common/args.cpp` constants). |
| Required production integration | Production base params data-dir name (proposed `fairbit`). Decide whether config file name remains `bitcoin.conf` or changes to `fairbit.conf` and binary names (Phase C proposal; not approved). Wallet/db app id already uses magic bytes (`src/wallet/db.cpp:150`; `src/wallet/sqlite.cpp:199,339`), giving chain separation if magic is unique. |
| Dependencies | S2D-012, S2D-013, S2D-015. |
| Bitcoin regression risks | Sharing Bitcoin mainnet data dir or magic would merge wallets, peers and blocks. Renaming config file is a compatibility/UX decision and can break tooling. |
| Required tests | Datadir path per chain, wallet db network id mismatch rejection, config section handling, backup/restore across chains. |
| Safe to proceed? | After identity and naming decisions. |

### 5.10 Address and key encodings

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | `src/key_io.cpp` reads `Params()` Base58 prefixes for P2PKH (33/98), P2SH (40/105), WIF (219/235), xpub (250/260), xprv (273/286), and Bech32 HRP for destinations (295+). Per-chain prefixes are set in `src/kernel/chainparams.cpp`. |
| Required production integration | Assign approved production Base58 P2PKH/P2SH/WIF prefixes, extended-key prefixes and Bech32 HRP. Generate and verify deterministic encode/decode vectors. |
| Dependencies | S2D-016. |
| Bitcoin regression risks | Prefix collision produces valid-looking addresses across chains and dangerous send errors. Bech32 HRP collisions cause address confusion. |
| Required tests | Base58Check and Bech32/Bech32m round-trip vectors, wrong-chain validation rejection, WIF and xpub/xprv round-trip, deterministic address vectors, GUI dummy address validity. |
| Safe to proceed? | After prefix/HRP approval. |

### 5.11 Wallet chain-awareness

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | `interfaces::Chain::getMonetaryRules` (`src/interfaces/chain.h:128`) implemented by `src/node/interfaces.cpp:569-572`. Wallet uses chain rules in `receive.cpp:34,42,83,90,154`, `wallet.cpp:1736,2220,2264`, `rpc/coins.cpp:572-580`, `rpc/spend.cpp:228,573`, `rpc/transactions.cpp:773`. No-chain fallback at `wallet.cpp:3016` uses `MAX_MONEY`. Signing defaults use `MAX_MONEY` (`src/script/sign.h:66-67,134`; `src/common/types.h:57`; `src/wallet/scriptpubkeyman.h:136,389`), while chain-aware wallet signing passes chain max (`wallet.cpp:2220`). Wallet DB network id uses message start (`src/wallet/db.cpp:150`; `src/wallet/sqlite.cpp:199,339`). External signer passes chain type string (`src/wallet/external_signer_scriptpubkeyman.cpp:58`). |
| Required production integration | Ensure every production wallet path has chain context; review no-chain fallback; verify descriptor/import/backup behavior; drive BIP44 derivation policy; verify external signer and hardware wallet naming; confirm fee estimation and dust policy at production amounts. |
| Dependencies | S2D-017, S2D-026, S2D-012, chain params. |
| Bitcoin regression risks | Changing legacy signing defaults or descriptors globally can break Bitcoin wallets and tests. Wallet DB uses magic; magic change after wallet creation invalidates wallet loading. |
| Required tests | Wallet unit and functional tests: create/load/backup/restore, send/receive, coin selection, fee rounding, descriptor import/export, wrong-network wallet rejection, external signer if in scope, BIP44 derivation vectors. |
| Safe to proceed? | After wallet and identity decisions; no consensus change. |

### 5.12 Consensus validation

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | `CheckBlock` obtains `money` (`src/validation.cpp:3924`) and calls `CheckTransaction` (3965). `ConnectBlock` gets `money` (2298), checks accumulated fees (2534-2538), coinbase value (2602-2606). `GetBlockSubsidy` delegates to chain rules (1834-1837). `CheckTransaction` (tx_check.cpp:19-67) and `CheckTxInputs` (tx_verify.cpp:170-220) enforce chain limits with pre-addition guards. `GetValueOut` takes explicit `max_money` (transaction.cpp:98-108). |
| Required production integration | No monetary logic change expected. Wire production chain params (100 FBT, 1,050,000, 210,000,000 FBT, Interpretation A, 60 s spacing) and difficulty rules into production chain context. Verify timestamp, deployments, BIP34/65/66/CSV/SegWit/Taproot heights and block version rules. |
| Dependencies | Chain params, difficulty, activation decisions. |
| Bitcoin regression risks | Any change to shared consensus validation can alter Bitcoin behavior. Recommendation: production values live only in production chain params and difficulty dispatch; Bitcoin defaults untouched. |
| Required tests | Production-value boundary tests in `CheckTransaction`, `CheckTxInputs`, `GetValueOut`, `CheckBlock`, `ConnectBlock`, mining, reorg, deployment activation, malformed blocks/transactions. |
| Safe to proceed? | Only inside an authorized production chain implementation phase; monetary engine itself is stable. |

### 5.13 Mining and block assembly

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | `BlockAssembler::CreateNewBlock` computes `block_reward = nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())` (`src/node/miner.cpp:190`), sets `nBits = GetNextWorkRequired(...)` (around line 232), uses `fPowAllowMinDifficultyBlocks` (89, 471). `AddToBlock` adds fees without explicit bound (`src/node/miner.cpp:287` per D.4H). |
| Required production integration | Difficulty dispatch for 60 s production chain; coinbase construction with zero genesis reward (genesis not mined); explicit fee accumulation bounds (`nFees <= money.max_money - fee`) recommended; template chainwork and next-target RPC behavior; pool/stratum compatibility not in repository. |
| Dependencies | S2D-003, S2D-004, S2D-019, S2D-005; mining phase authorization. |
| Bitcoin regression risks | Fee-bound hardening affects all chains if placed in shared code; must not change valid block construction. Difficulty dispatch must not alter Bitcoin `GetNextWorkRequired`. |
| Required tests | Template subsidy equals validation subsidy; excessive coinbase rejected; fee overflow guard; next `nBits` matches ASERT; minimum-difficulty policy absent on production; reorg mining; RPC `getblocktemplate`/`submitblock`. |
| Safe to proceed? | After difficulty and mining decisions. Miner fee hardening is a separate non-consensus task. |

### 5.14 Test registration and functional testing

| Aspect | Detail |
|---|---|
| Existing implementation (OBSERVED) | `src/test/CMakeLists.txt` registers `monetary_tests.cpp` and `fairbit_tests.cpp` (per D.4H: lines 70-71). Functional tests registered at `test/functional/test_runner.py:105-106`; framework chain config support at `test/functional/test_framework/util.py:529-531`. Stage 1 tests are unit-only with synthetic rules. |
| Required production integration | Add production chain unit tests and functional tests (chain start, genesis, subsidy boundaries, mining, reorg, difficulty, wallet, RPC, P2P). If production genesis is frozen, add fail-if-changed tests. Do not weaken existing provisional tests; keep provisional profile intact. |
| Dependencies | Production chain implementation, genesis, difficulty, identity. |
| Bitcoin regression risks | Test framework changes for new chain names must not alter Bitcoin behavior; existing two Fairbit functional tests must keep testing provisional 500 FBT chain. |
| Required tests | See Section 11. |
| Safe to proceed? | Test-only additions can proceed only inside an authorized test phase; production chain tests require implemented chain. |

---

## 6. Consensus Design

### 6.1 Subsidy calculation

**OBSERVED:** `Consensus::MonetaryRules::GetSubsidy` (`src/consensus/monetary.h:57-94`) implements Interpretation A under `FAIRBIT_ELIGIBLE_BLOCKS`: height `<= 0` returns 0; for positive height, `era = (int64_t(height) - 1) / halving_interval`; `era >= 64` returns 0; otherwise right-shifts `initial_subsidy` by era. `GetBlockSubsidy` (`src/validation.cpp:1834-1837`) is the single source used by mining (`src/node/miner.cpp:190`), block validation (`src/validation.cpp:2602`), RPC (`src/rpc/blockchain.cpp:2223`), coinstats index (`src/index/coinstatsindex.cpp:110`) and tests.

**INFERRED:** production wiring sets `initial_subsidy = 100 * COIN`, `halving_interval = 1,050,000`, `max_money = 210,000,000 * COIN`, `schedule = FAIRBIT_ELIGIBLE_BLOCKS`. No subsidy code change is needed.

**UNRESOLVED:** none for the formula. Production chain parameter wiring requires owner authorization of the implementation phase.

### 6.2 Monetary range enforcement

**OBSERVED:** global `MAX_MONEY = 21'000'000 * COIN` and global `MoneyRange` remain unchanged (`src/consensus/amount.h:26-27`). Chain-specific limits flow through `MonetaryRules` (`src/consensus/monetary.h:30-39`) and `Consensus::Params::GetMonetaryRules()` (`src/consensus/params.h:133-135`). `IsValid` enforces `max_money <= INT64_MAX / 2`.

### 6.3 Transaction input validation

**OBSERVED:** `Consensus::CheckTxInputs` (`src/consensus/tx_verify.cpp:170-220`) checks each input with `money.MoneyRange` and pre-addition guard `nValueIn > money.max_money - coin.out.nValue` (191-193), computes output with `tx.GetValueOut(money.max_money)` (201), and checks fee range (209-211).

### 6.4 Output validation

**OBSERVED:** `CheckTransaction` (`src/consensus/tx_check.cpp:19-67`) rejects negative outputs (35-36), outputs above `money.max_money` (37-38), and aggregate pre-addition overflow (39-40). `CTransaction::GetValueOut(max_money)` (`src/primitives/transaction.cpp:98-108`) applies the same explicit limit and throws on violation.

### 6.5 Coinbase reward validation

**OBSERVED:** `ConnectBlock` computes `blockReward = nFees + GetBlockSubsidy(height, consensus)` and checks `block.vtx[0]->GetValueOut(money.max_money) > blockReward` → `bad-cb-amount` (`src/validation.cpp:2602-2606`). Accumulated fees checked at 2534-2538. Genesis reward is 0 under approved policy and the existing Fairbit test genesis outputs are 0.

### 6.6 Fee accumulation and overflow protection

**OBSERVED:** consensus checks accumulated fees and pre-addition overflow (`src/validation.cpp:2534-2538`). `MonetaryRules::IsValid` bounds max money well below `INT64_MAX`, making `nFees + subsidy` fit in `int64_t` under valid chain rules. Miner-side `BlockAssembler::AddToBlock` adds `nFees += entry.GetFee()` with no explicit bound (`src/node/miner.cpp:287`). **INFERRED:** a maliciously high fee transaction in the mempool or an implementation bug could overflow miner-side arithmetic before consensus rejection; hardening is recommended (D4H-008).

### 6.7 Block validation

**OBSERVED:** `CheckBlock` (`src/validation.cpp:3921-3972`) passes chain `MonetaryRules` to `CheckTransaction` (3924, 3965). `ConnectBlock` uses chain rules for fees and coinbase. **INFERRED:** no production-profile consensus defect found in inspection; runtime verification with real production chain context remains required.

### 6.8 Proof-of-work validation

**OBSERVED:** `CheckProofOfWork` (`src/pow.cpp:140-144`) / `DeriveTarget` (`src/pow.cpp:146-159`) / `CheckProofOfWorkImpl` (`src/pow.cpp:161-170`) validate compact bits against `params.powLimit` and header hash. Current Fairbit test chains use Bitcoin-style SHA-256d proof of work. **INFERRED:** production should use the existing header PoW algorithm (double SHA-256) unless the owner selects a different algorithm, which would require substantial consensus changes and is not recommended for initial launch. The explicit algorithm choice is S2D-031. Proof-of-work security assumptions (launch hashrate, rental-attack exposure, 51% attack economics and selfish-mining considerations) are S2D-035.

### 6.9 Difficulty retargeting and 60-second spacing

**OBSERVED:**

- Current `GetNextWorkRequired` uses periodic retarget at `DifficultyAdjustmentInterval() = nPowTargetTimespan / nPowTargetSpacing` and min-difficulty rules for test chains (`src/pow.cpp:13-48`).
- `CalculateNextWorkRequired` clamps timespan to 1/4..4x and scales target (`src/pow.cpp:50-85`).
- `PermittedDifficultyTransition` assumes periodic retarget and factor bounds (`src/pow.cpp:88-133`).
- No ASERT symbol exists in `src/` (search returned no matches).
- Fairbit test chains use 600-second spacing and Bitcoin periodic retarget; regtest has `fPowNoRetargeting = true`.
- `PHASE_C_ASERT_ANALYSIS.md` proposes aserti3-2d with 60-second spacing, 7,200-second half-life, genesis anchor with synthetic parent time `genesis nTime - 60`, `powLimit` `0x00000000ffff...` (compact `0x1d00ffff`), integer fixed-point math, truncation-toward-zero division, target clamps. It also notes `PermittedDifficultyTransition` must be replaced or bypassed for ASERT chains, and the full official BCH test vectors were not downloaded in Phase C (only 29 sampled vectors passed).
- Header sync, net_processing, RPC and validation use `nPowTargetSpacing` in timeouts, pruning and estimates (`src/net_processing.cpp:1438,1443,4543,6168,6464`; `src/validation.cpp:5526`; `src/rpc/blockchain.cpp:1881`).

**INFERRED — interaction of 60-second spacing with current difficulty algorithm:**

- If the current periodic algorithm were kept with production spacing 60 s and a 14-day timespan, the adjustment interval becomes `1,209,600 / 60 = 20,160` blocks. A single difficulty adjustment would take about 14 days, and early hashrate changes would be absorbed slowly. The minimum-difficulty test rule is not suitable for production.
- If the timespan were shortened instead, the owner must approve exact parameters and analyze manipulation risk. The approved target spacing alone does **not** define a difficulty algorithm.
- ASERT is the documented proposal, but no code or approved parameters exist. The genesis timestamp and `nBits` are its anchor inputs, so genesis and difficulty decisions are coupled.
- Provisional testnet difficulty settings (600 s, min-difficulty flag, periodic retarget, test `powLimit`) must **not** be copied to production.
- Low early chainwork makes bootstrap vulnerable to reorgs and difficulty manipulation. Timestamp manipulation and timewarp defenses must be specified for the chosen algorithm.

**UNRESOLVED — consensus choices requiring owner approval:**

1. Difficulty algorithm (ASERT recommended by Phase C research, or another).
2. ASERT parameters: half-life, anchor strategy, synthetic parent time, clamp policy.
3. Production `nPowTargetSpacing` implementation and whether `nPowTargetTimespan` remains in consensus params for compatibility.
4. Production `powLimit` and genesis `nBits`.
5. `PermittedDifficultyTransition` and header-sync rule for ASERT.
6. Minimum chain work and assume-valid policy.
7. Whether BIP94 timewarp rule is enabled (`enforce_BIP94`).
8. Block version and versionbits deployment rules for production.
9. Minimum-difficulty policy (recommended: disabled on production).

### 6.10 Chain reorganisation

**OBSERVED:** reorg behavior is standard Bitcoin most-work chain selection (`src/chain.cpp:145` work calculation uses `nPowTargetSpacing`). Functional test covers a simple 2-block reorg on provisional regtest (`feature_fairbit_regtest.py`).

**INFERRED:** reorg safety depends on difficulty rules, timestamp rules, checkpoint/assume-valid policy, and wallet reorg handling. Long-range reorg and eclipse resistance depend on chainwork, peer diversity and bootstrap design. New low-work chains are especially vulnerable before sufficient independent hashrate exists.

### 6.11 Versionbits and deployment activation

**OBSERVED:** Fairbit test chains set BIP34/65/66/CSV/SegWit to height 1 (regtest SegWit 0) and TESTDUMMY deployment inactive/shorter windows (`src/kernel/chainparams.cpp:702-719,795-812`). Mainnet has full Bitcoin deployment and buried activation heights (`src/kernel/chainparams.cpp:115-146`). Tests iterate all chain types (`src/test/versionbits_tests.cpp:449`).

**UNRESOLVED:** production activation heights for BIP34, BIP65, BIP66, CSV, SegWit, Taproot; versionbits deployment configuration and start/timeout/min activation heights; `MinBIP9WarningHeight`; block version policy. Starting with all rules active from height 1 is simple and testable but is an owner protocol decision. Ensure Bitcoin mainnet activation is untouched.

### 6.12 Mempool policy

**OBSERVED:** mempool validation uses chain monetary rules: `MemPoolAccept::PreChecks` passes `money` to `CheckTxInputs` (`src/validation.cpp:796-890`), `CTxMemPool::check` takes `MonetaryRules` (`src/txmempool.cpp:431,534`), fee argument parsing uses chain max (`src/node/mempool_args.cpp:47,63,72,87`; `src/node/mining_args.cpp:67,69` per D.4H). Fee policy constants and relay caps have not had a full 210M-range audit (D.2 blockers).

**UNRESOLVED (S2D-033):** production mempool, fee and relay policy at large Fairbit amounts (max tx fee, dust, min relay fee, package limits, fee filter cap, fee estimation and fee rounding) — owner/engineering decision if non-default policy is wanted; otherwise Bitcoin-derived defaults apply and must be reviewed. Consensus subsidy and monetary range checks stay integer-only, while policy and fee-estimation paths include floating-point calculations (for example `src/txmempool.cpp:884,893`).

### 6.13 Block assembly

**OBSERVED:** `CreateNewBlock` uses `GetBlockSubsidy`, `GetNextWorkRequired`, `UpdateTime`, mempool chunk selection (`src/node/miner.cpp:160-250`). Genesis is not mined.

**INFERRED:** block assembly needs difficulty dispatch and fee-bound hardening. No production mining tooling (pool software, Stratum) exists in the repository.

### 6.14 Consensus choices requiring owner approval — summary

All items in Section 6.9 plus activation schedule, BIP94, minimum-difficulty policy, chainwork/assume-valid, proof-of-work algorithm and security assumptions (S2D-031, S2D-035), fee/relay/mempool policy (S2D-033), cross-chain replay-mitigation acceptance (S2D-034), genesis version fields (S2D-032) and any change to monetary parameters. None is approved by this report.

---

## 7. Genesis Block Design

**Status: DESIGN SPECIFICATION ONLY. No genesis block is mined, generated, installed or activated. No final values are invented.**

### 7.1 Requirements (OBSERVED / OWNER APPROVED)

- Genesis reward: 0 FBT (zero premine). Genesis creates no spendable or unspendable value.
- No premine, founder allocation or hidden supply.
- Subsidy at height 0 is 0; issuance starts at height 1 (Interpretation A, D4D-001).
- Genesis is the ASERT anchor under the proposed difficulty strategy (genesis `nBits`, synthetic parent time `genesis nTime - 60`), per `PHASE_C_ASERT_ANALYSIS.md` Section 5.
- Genesis must not copy Bitcoin's timestamp message, output key, magic or other identity values.
- Production genesis constants must not be hard-coded until generated reproducibly and verified by two independent implementations, then approved.

### 7.2 Existing mechanism (OBSERVED)

`src/kernel/chainparams.cpp` provides:

- `CreateGenesisBlock(pszTimestamp, genesisOutputScript, nTime, nNonce, nBits, nVersion, genesisReward)` at lines 37-56: creates one coinbase transaction (`prevout` null, scriptSig from timestamp helper, one output with `nValue = genesisReward`, `scriptPubKey = genesisOutputScript`), sets header fields, computes `BlockMerkleRoot`.
- A Bitcoin-specific overload at lines 59-75 with hard-coded Bitcoin timestamp text and public-key script.
- Both Fairbit test classes build genesis with a Fairbit-specific timestamp string, a zero-value `OP_RETURN` script, explicit `nTime`, `nNonce`, `nBits`, version 1 and reward 0 (`src/kernel/chainparams.cpp:738-750` and `831-843`), then assert the computed genesis hash and merkle root. Existing Fairbit testnet and regtest genesis values are test-only and must not be reused for production.

**INFERRED:** a production genesis builder should either extend `CreateGenesisBlock` usage with fully explicit Fairbit parameters or add a dedicated Fairbit genesis helper outside Bitcoin defaults. Existing test genesis blocks should stay unchanged.

### 7.3 Design items and candidate options

| Item | Candidate options | Security / operational implications | Status |
|---|---|---|---|
| Genesis timestamp `nTime` | **Option A (recommended):** a fixed documented historical or launch-planning UTC timestamp chosen by the owner. **Option B:** timestamp at actual launch, generated then. | A fixed timestamp makes genesis reproducible and lets ASERT anchor constants freeze early. Must be non-negative, must not falsely claim historical events, and must be clearly documented. Too far in the future conflicts with node time checks at start. | UNRESOLVED (S2D-007) |
| Genesis coinbase scriptSig | **Option A (recommended):** single deterministic ASCII provenance message specific to Fairbit, with documented push encoding. **Option B:** BIP34-style push of `nBits` and/or height plus message, even though genesis is not BIP34 validated. | Deterministic bytes are required for reproducibility. Message should be short, unique and non-misleading. Must not reuse Bitcoin's message. | UNRESOLVED (S2D-008) |
| Genesis output value | **Option A (approved policy):** 0 satoshis. **Option B (not recommended):** Bitcoin-style nominal unspendable reward. | Zero value makes zero premine unambiguous and avoids supply-accounting debate. Option B contradicts the approved zero-premine accounting intent. | APPROVED: 0 |
| Genesis output script | **Option A (recommended):** `OP_RETURN <short provenance data>` (same shape as test genesis). **Option B:** provably unspendable script such as `OP_FALSE OP_RETURN <data>`. **Option C:** empty script (`OP_RETURN` alone) to minimize bytes. | All options carry 0 value because genesis is not in UTXO set. Clear, documented, deterministic bytes are required. Do not use a spendable-looking key script. | UNRESOLVED (S2D-009) |
| Block version | **Option A (recommended):** version 1, matching existing genesis helpers. **Option B:** other version with explicit justification. | Committed in header hash; changing later changes genesis. Version must satisfy header rules. | UNRESOLVED (S2D-032) |
| Coinbase transaction version and locktime | **Option A (recommended):** version 1 (or documented standard), `nLockTime = 0`, sequence `0xffffffff`. | Must serialize deterministically and match Bitcoin Core serialization exactly. | UNRESOLVED (S2D-032) |
| Proof-of-work algorithm | **Option A (recommended):** existing double-SHA-256 header PoW. **Option B:** alternative PoW (for example memory-hard or ASIC-resistant). | Option A reuses inspected, tested validation code (`CheckProofOfWork` `src/pow.cpp:140-144`, `DeriveTarget` `src/pow.cpp:146-159`, `CheckProofOfWorkImpl` `src/pow.cpp:161-170`) and standard tooling. Option B requires deep consensus work, new review, new exploit analysis and is not recommended for initial launch. | UNRESOLVED (S2D-031; security assumptions S2D-035) |
| Initial difficulty target `nBits` | **Option A (recommended for launch):** `powLimit` compact bits, proposed `0x1d00ffff` with `powLimit = 0x00000000ffff...`. **Option B:** harder calibrated target estimated from launch hashrate. | Easiest target reduces bootstrap stall risk but allows fast initial blocks if hashrate is high; ASERT adjusts. A hard target without evidence risks launch stall. Exact value must be approved with `powLimit`. | UNRESOLVED (S2D-005) |
| Nonce generation and tie-break | **Option A (recommended):** deterministic search from nonce 0 upward; stop at lowest valid nonce. Tie-break: fixed fields, lowest nonce; if no nonce in 2^32, change only a documented field and record it. | Reproducibility requires an exact, documented rule. Do not choose a "pretty" nonce. | UNRESOLVED (S2D-010) |
| Merkle root | Derived from single coinbase txid (double SHA-256, no witness). Not an independent choice. | Must match independent implementation exactly. | Derived after S2D-008/S2D-009 |
| Genesis hash | Derived from 80-byte header; must satisfy `hash <= target(nBits)` and be cross-verified by two independent implementations before freeze. | Immutable once chain exists; changes all downstream data. | UNRESOLVED until generated and approved (S2D-011) |
| Network identity coupling | Genesis hash, magic, ports, prefixes must all be distinct from Bitcoin and provisional test chains. | Collision risks are severe (see Section 8 and 10). | UNRESOLVED (S2D-013/S2D-016) |
| Reproducible generation | Deterministic standalone generator script (C++ or Python) outside consensus code, taking only approved inputs, emitting block hex/hash/merkle/txid/target/proof; second independent implementation must match; then constants added to production chain params with assertions. | Prevents accidental mismatch and gives audit trail. Must be performed only under explicit authorization; this report does not generate or run it. | UNRESOLVED procedure approval (S2D-011) |

### 7.4 Genesis–difficulty coupling (OBSERVED / INFERRED)

The proposed ASERT genesis anchor uses `anchor_height = 0`, `anchor_parent_time = genesis nTime - 60`, `anchor_target = target(genesis nBits)`. Therefore genesis timestamp and `nBits` must be frozen before ASERT vectors and consensus constants are finalized. Conversely, changing the difficulty algorithm or parameters may change the required genesis `nBits` design.

### 7.5 Security and operational notes

- Genesis is loaded directly and not validated by `ConnectBlock`; still it must serialize/parse and match asserted hash and merkle root.
- A zero-value genesis output is cleaner than Bitcoin's unspendable 50 BTC artifact.
- The genesis message must not claim facts that are not true and must not copy Bitcoin's newspaper message.
- No production genesis hash or merkle root should be published as final before verification and owner approval.
- Anyone can independently reproduce the block from the documented inputs; this is the audit advantage of a deterministic generator.

---

## 8. Network Identity and Infrastructure

### 8.1 Comparison of existing configurations (OBSERVED)

| Parameter | Bitcoin mainnet | Bitcoin testnet3 | Bitcoin testnet4 | Bitcoin signet | Bitcoin regtest | Fairbit testnet | Fairbit regtest | Phase C proposal (UNRESOLVED) |
|---|---|---|---|---|---|---|---|---|
| Chain string | `main` | `test` | `testnet4` | `signet` | `regtest` | `fairbit-testnet` | `fairbit-regtest` | `fairbit` |
| Magic (hex) | `f9 be b4 d9` | `0b 11 09 07` | `1c 16 3f 28` | derived from challenge | `fa bf b5 da` | `46 42 54 02` | `46 42 54 03` | `46 42 54 01` |
| Default P2P port | 8333 | 18333 | 48333 | 38333 | 18444 | 19377 | 19444 | 9377 |
| Default RPC port | 8332 | 18332 | 48332 | 38332 | 18443 | 19376 | 19443 | 9376 |
| Data directory | `""` (root) | `testnet3` | `testnet4` | `signet` | `regtest` | `fairbit-testnet` | `fairbit-regtest` | `fairbit` |
| Base58 P2PKH / P2SH / WIF | 0 / 5 / 128 | 111 / 196 / 239 | 111 / 196 / 239 | 111 / 196 / 239 | 111 / 196 / 239 | 90 / 124 / 155 | 91 / 125 / 156 | `0xE5` / `0xB1` / `0xE6` |
| xpub / xprv | `0488B21E` / `0488ADE4` | testnet values | testnet values | testnet values | `043587CF` / `04358394` | `04464256` / `04464257` | `04464258` / `04464259` | `04464254` / `04464255` |
| Bech32 HRP | `bc` | `tb` | `tb` | `tb` | `bcrt` | `tfbt` | `rfbt` | `fbt` |
| DNS seeds | Bitcoin seeds | Bitcoin testnet seeds | testnet4 seeds | signet seeds | none | none | none | none at launch |
| Fixed seeds | Bitcoin mainnet fixed seeds | test seeds | testnet4 seeds | signet seeds | none | none | none | none at launch |
| Minimum chain work / assume-valid | set | set | set | set | zero / empty | zero / empty | zero / empty | zero / empty at launch |
| Users | Bitcoin | Bitcoin test | Bitcoin test | Bitcoin test | Bitcoin dev | Fairbit dev | Fairbit dev | Fairbit production |

Sources: `src/kernel/chainparams.cpp:110-200` (Bitcoin main), 240-430 (testnet/testnet4), 490-560 (regtest/signet), 692-870 (Fairbit test chains); `src/chainparamsbase.cpp:42-57`; `src/util/chaintype.cpp:12-51`; `PHASE_C_NETWORK_PARAMETERS.md:31-74`.

### 8.2 Production identity choices (all UNRESOLVED)

| Item | Candidate options | Technical/security implications | Proposed in Phase C? | Status |
|---|---|---|---|---|
| Mainnet chain identity | Option 1: add `ChainType::FAIRBIT` preserving Bitcoin chains (recommended). Option 2: replace Bitcoin mainnet (not recommended). Option 3: Fairbit-only fork layout (highest maintenance). | Option 1 keeps upstream tests and history; must prevent Bitcoin bootstrap leakage and define default chain. Option 2 breaks Bitcoin tests and increases accidental assumption mixing. Option 3 largest divergence. | Option 1 recommended | UNRESOLVED (S2D-001) |
| Magic bytes | Any unique 4-byte value not used by any known network. Phase C suggests `46 42 54 01`. | Collision causes peer cross-talk, address-book mixing, snapshot/block-file confusion and wallet DB network-id conflict. Must verify collision against known networks before approval. | `46 42 54 01` proposed | UNRESOLVED (S2D-013) |
| P2P port | Phase C suggests 9377. Must check IANA/registered service usage and deployment environment. | Collision causes connection failures or unintended cross-service traffic. Not security-critical for consensus but operationally important. | 9377 proposed | UNRESOLVED (S2D-014) |
| RPC port | Phase C suggests 9376. | Same as P2P port; RPC must not be publicly exposed. | 9376 proposed | UNRESOLVED (S2D-014) |
| Data directory | Phase C suggests `fairbit`. | Separation from Bitcoin data prevents accidental wallet/chain mixing. Must be set in base params. | `fairbit` proposed | UNRESOLVED (S2D-015) |
| Config file / binary names / user agent | Whether to keep `bitcoin.conf`, `bitcoind`, etc. or add `fairbit` names/aliases; user agent `/FAIRBIT:0.1.0/` proposed. | Renaming affects scripts, packaging and support. Must retain MIT attribution. Must not claim Bitcoin Core identity. | proposed, aliases unresolved | UNRESOLVED (S2D-015) |
| Base58 P2PKH/P2SH/WIF prefixes | Must be unique against Bitcoin and all known networks; Phase C suggests `0xE5`, `0xB1`, `0xE6`. | Collision creates addresses valid on two chains; send errors can burn funds. Must verify generated address prefix behavior with vectors. | proposed | UNRESOLVED (S2D-016) |
| Extended key prefixes | Phase C suggests xpub `04464254`, xprv `04464255`. Must differ from Bitcoin, testnet and provisional Fairbit values. | Collision makes wrong-chain key import possible; text prefixes could confuse users. Verify vectors. | proposed | UNRESOLVED (S2D-016) |
| Bech32 HRP | Phase C suggests `fbt`. Must differ from `bc`, `tb`, `bcrt`, `tfbt`, `rfbt` and any known network. | HRP collision causes cross-chain address confusion; wrong-chain validation must reject. | proposed | UNRESOLVED (S2D-016) |
| DNS seeds | Recommended: none at launch; operator-provided `-seednode`/`-addnode`; add real seeds only after infrastructure exists and owner approval. | Invented or unowned seeds enable eclipse/hijack risk. Empty seed list makes bootstrap manual but honest and safe. | empty at launch proposed | UNRESOLVED (S2D-018) |
| Initial peers | Operator seed nodes; no hard-coded unknown peers. | Centralized bootstrap is an eclipse point; multiple independent seed nodes recommended and must be documented. | proposed | UNRESOLVED (S2D-018) |
| BIP44 coin type | No SLIP-0044 allocation claimed. Options: apply for a SLIP-0044 coin type (external process, e.g. 0x80000000+registered value) or use a project-internal derivation path. | Wrong or conflicting coin type breaks hardware wallet compatibility and could cause address reuse across chains. Must not self-invent a registered number. | unresolved | UNRESOLVED (S2D-017) |
| Checkpoints | Upstream removed checkpoints; `-checkpoints` only warns that option has no effect (`src/init.cpp:960-963`). | Cannot rely on checkpoints in this codebase. Chainwork and assume-valid/minimum-chain-work policies are the available knobs. | no checkpoints | UNRESOLVED (S2D-006/S2D-021) |
| Assume-valid / minimum chain work / snapshot metadata | Zero/empty at launch; populate only from real chain data with owner approval. | Fake or Bitcoin-copied values could cause invalid sync trust; zero values are safe at launch but slower. Snapshot data must never be Bitcoin's. | proposed | UNRESOLVED (S2D-006/S2D-021/S2D-022) |
| Network separation | Unique magic, ports, datadir, prefixes, HRP, wallet DB app id and no Bitcoin seeds. | Required to prevent cross-chain confusion, replay-related user mistakes and data corruption. | proposed | UNRESOLVED (covered by S2D-012..018) |

**RECOMMENDED:** adopt Option 1 (new production chain type) with fully unique identity values, empty seeds at launch, zero chainwork/assume-valid, and separate data dir. All proposed Phase C values require verification and explicit approval before code.

---

## 9. Wallet and Transaction Compatibility

### 9.1 Chain-aware paths (OBSERVED)

- `interfaces::Chain::getMonetaryRules` exposes active chain rules (`src/interfaces/chain.h:128`; `src/node/interfaces.cpp:569-572`).
- Wallet balance/credit checks use chain `MoneyRange` (`src/wallet/receive.cpp:34,42,83,90,154`).
- Wallet fee/amount RPCs use chain max (`src/wallet/rpc/coins.cpp:572-580`; `src/wallet/rpc/spend.cpp:228,573`; `src/wallet/rpc/transactions.cpp:773`).
- Wallet signing passes chain max (`src/wallet/wallet.cpp:2220,2264`).
- Fee estimation uses `chain().getFeeRateEstimate`, mempool min fee and relay dust fee (`src/wallet/fees.cpp:29-98`).
- Coin selection uses chain context (`src/wallet/spend.cpp:960`; `src/wallet/coinselection.cpp` modified in baseline).
- Wallet DB app id uses message magic (`src/wallet/sqlite.cpp:199,339`; `src/wallet/db.cpp:150`), so unique magic separates wallets.
- Wallet config parsing and transaction output checks use chain-aware helpers in inspected paths; Stage 1 tests cover chain-aware parsing/signing at production limits (`src/test/monetary_tests.cpp`).

### 9.2 Assumptions and gaps (OBSERVED)

| Area | Gap / Bitcoin assumption | Evidence | Risk |
|---|---|---|---|
| Wallet no-chain fallback | Falls back to `MAX_MONEY` if chain pointer absent. | `src/wallet/wallet.cpp:3016` | A Fairbit wallet without chain context could reject valid >21M amounts. Ensure chain is always present; consider fail-closed for Fairbit. |
| Signing defaults | Default `max_money` is `MAX_MONEY` in legacy interfaces. | `src/script/sign.h:66-67,134`; `src/common/types.h:57`; `src/wallet/scriptpubkeyman.h:136,389` | Any Fairbit caller not passing chain max rejects valid amounts. Audit all callers. |
| RPC parsing defaults | Single-argument `AmountFromValue` / `ParseFeeRate` use `MAX_MONEY`. | `src/rpc/util.cpp:117-130` | Audit every RPC caller; keep Bitcoin-default behavior for compatibility. |
| Offline `bitcoin-tx` | Local `AmountFromValue` uses global `MoneyRange`; single-argument `ParseMoney`. No chain selection. | `src/bitcoin-tx.cpp:208,557-566,651`; `src/util/moneystr.cpp:45-48` | Rejects valid Fairbit amounts above 21M unless policy changes. Owner policy decision D4H-002/S2D-025. |
| Fee rounding and fee estimation | Consensus subsidy and monetary range checks use integer satoshis only; `CFeeRate` fee computation is integer-based. Policy and fee-estimation code does use floating point: the rolling minimum fee-rate calculation uses `double` (`src/txmempool.cpp:884,893`, `double halflife` and a `double` cast) and fee-estimation statistics use floating-point calculations (`src/policy/fees/block_policy_estimator.cpp`). | `src/wallet/fees.cpp`, `src/policy/feerate.h`, `src/txmempool.cpp:884,893`, `src/policy/fees/block_policy_estimator.cpp` (inspection) | Verify fee rounding, estimation and relay behavior at large Fairbit amounts and high fee rates; keep policy floating point separate from integer consensus monetary arithmetic. Owner decision S2D-033. |
| Transaction construction and signing | PSBT and signing code modified in baseline for chain limits (`src/node/psbt.cpp`, `src/script/sign.cpp`, `src/psbt.cpp`). | `git status` baseline; D.3 reports | Re-verify PSBT, multisig, Taproot, external signer, hardware wallet with production chain identity. |
| Address validation | Reads `Params()` prefixes/HRP. | `src/key_io.cpp` | Wrong-network validation depends on approved unique identity. |
| Import/export and backup | Wallet dump/import uses chain strings/magic; historical report notes upstream deterministic test keys use Bitcoin prefixes. | `PHASE_D2_REMAINING_BLOCKERS.md`; `src/wallet/dump.cpp` reference | Verify dump/import between same chain and rejection across chains; backup restore on production identity. |
| Hardware wallets | Not implemented in repository; external signer integration passes chain type string (`src/wallet/external_signer_scriptpubkeyman.cpp:58`). | OBSERVED | Hardware wallets depend on external apps supporting Fairbit BIP44/coin type and address prefixes. Unverified; not required for node consensus but needed for user self-custody usability. |
| BIP44 integration | No SLIP-0044 coin type approved. | `PHASE_C_NETWORK_PARAMETERS.md:73` | Owner decision S2D-017; do not invent a registered number. |
| GUI unit / labels | `CURRENCY_UNIT` is `BTC`; stale 21M labels in overview page. | D.4G/D.4H; `src/qt/forms/overviewpage.ui:195,221` | Product/UX decision S2D-023; GUI not built. |
| IPC | `maxMoney` schema constant equals Bitcoin limit. | `src/ipc/capnp/mining.capnp:15`; `src/ipc/test/ipc_tests.cpp:29`; `ENABLE_IPC=OFF` | Must not use Bitcoin constant as Fairbit limit. Decision S2D-024. |

**INFERRED:** wallet transaction compatibility with production monetary values is mostly present through chain context, but complete audit and production-chain functional tests are required. No wallet source change is proven necessary except the known hardening/policy decisions.

---

## 10. Security Assessment

**This is a design and code-inspection assessment, not a security certification.**

| Area | Current state (OBSERVED) | Risks / required controls (INFERRED / RECOMMENDED) |
|---|---|---|
| Integer overflow / underflow | `CAmount` is `int64_t` (`src/consensus/amount.h:12`); `MonetaryRules::IsValid` bounds max money `<= INT64_MAX/2` (`monetary.h:41-54`); pre-addition guards in tx output check (`tx_check.cpp:35-40`), input check (`tx_verify.cpp:191-193`), fee accumulation (`validation.cpp:2534-2538`), `GetValueOut` (`transaction.cpp:98-108`). Miner fee accumulation lacks explicit bound (`node/miner.cpp:287`). | Keep pre-addition checks. Harden miner fee accumulation. Add overflow boundary tests for production max and sums near INT64_MAX. |
| Monetary inflation | `GetBlockSubsidy` delegates to chain rules; coinbase `> fees + subsidy` rejected (`validation.cpp:2602-2606`); supply total never exceeds approved max; residual 11,550,000 unissued. | Verify with production chain functional mining across era boundary; verify coinstatsindex/total supply checks; independent supply audit before launch. |
| Invalid coinbase rewards | ConnectBlock checks coinbase value out and accumulated fees; Stage 1 tests block-level fee overflow and production rule tests. | Add production-chain tests for exact subsidy, subsidy+1, wrong era, fees, zero genesis, coinbase maturity. |
| Consensus divergence | Chain-specific monetary rules implemented; Bitcoin defaults preserved. Production chain params not wired. Difficulty rewrite is the highest divergence risk. | Do not fork shared validation logic; use chain params dispatch; independent reimplementation checks for subsidy and ASERT; cross-node sync tests. |
| Difficulty manipulation | No ASERT code; periodic retarget with min-difficulty test rules is unsuitable for production; low initial chainwork. | Approve algorithm and parameters with explicit manipulation analysis; consider timestamp/timewarp defenses; bootstrap hashrate and seed-node plan; monitor hashrate/timestamp anomalies. |
| Proof-of-work security assumptions | No documented launch hashrate, rental-attack exposure, 51% attack cost or selfish-mining analysis exists. | Define and owner-approve S2D-035 assumptions; document 51% and reorg response; monitor hash rate and chainwork. |
| Timestamp manipulation | Standard MTP/future-time checks apply; ASERT uses block timestamps; synthetic parent time convention. | Review timewarp/BIP94 choice, future-time limit, median-time-past and timestamp attack cost; test boundary timestamps. |
| Long-range reorganisation | Standard most-work rule (`src/chain.cpp:145`); new chain has low chainwork; no checkpoints (removed upstream). | Minimum chain work, finality/monitoring, independent seed nodes, exchange confirmation policy, checkpoint-like operational policies do not replace consensus; document reorg risk and wallet confirmation guidance. |
| Eclipse attacks | Seeds proposed empty at launch; peers manual; message magic unique. | Require multiple independent seed nodes, diversify peer connections, document `-addnode`/`-seednode` hardening; monitor peer diversity. |
| Network identity collisions | No production identity yet; provisioning separates test/Bitcoin magics. Magic checked in net and address DB (`net.cpp:728,763-764`; `addrdb.cpp:43,107`). | Collision-check every proposed magic/port/prefix/HRP against known networks; add vectors/tests; never copy Bitcoin values. |
| Replay and cross-chain confusion | Transaction serialization has no chain id; distinct chain magic and unique address prefixes reduce accidental cross-chain use, but raw signed transactions could be replayed on another chain if the same UTXO/key conditions exist. Wallet DB uses magic. | Unique key/address encodings, distinct magic, do not reuse Bitcoin keys/addresses, document cross-chain replay risk, use distinct derivation paths and coin type; test wrong-network address/wallet rejection. Explicit acceptance of or requirement for additional replay mitigation is S2D-034. |
| Wallet signing errors | Chain-aware signing passes chain max; legacy defaults remain. Chain changes in PSBT/sign code present in baseline. | Audit all signing callers, test PSBT/external signer/multisig/Taproot with production rules; fail-closed when chain context missing in Fairbit binary. |
| RPC exposure | RPC uses cookie/user-password auth; no production deployment/config exists. RPC monetary callers mostly chain-aware; single-argument helpers keep Bitcoin default. | Do not expose RPC publicly; document binding/auth; audit monetary arguments; test boundary errors. |
| Supply verification | `coinstatsindex.cpp:110` uses `GetBlockSubsidy`; `gettxoutsetinfo` path exists; no production chain to verify. | Independent supply computation tool and audit before/after launch; verify total issued ≤ max and exact schedule; publish verification method. |
| Build and release integrity | Existing binaries built locally; no release process, reproducible build attestation, signed tags or deterministic build verification. | Define reproducible build instructions (depends/guix or documented environment), signed release tags/binaries, checksums, dependency pinning, CI evidence; retain MIT/Bitcoin attributions. |
| Security disclosure | `README.md:15-20` says no verified Fairbit security disclosure channel exists. | Establish a real, tested disclosure address/process and incident-response procedure before public testnet/mainnet launch (S2D-027). |
| Dependency / upstream supply chain | Repository is Bitcoin Core fork with modifications; upstream remote configured. | Track upstream changes deliberately; review modifications; pin builds; run dependency/security checks; do not blindly merge upstream consensus changes without review. |

### 10.1 Independent review requirements (RECOMMENDED)

- Independent review of consensus monetary parameters and subsidy schedule implementation with production chain context.
- Independent implementation of the subsidy schedule and any ASERT difficulty function, compared against C++ on fixed vectors.
- Independent review of genesis construction and reproducibility from documented inputs.
- Independent review of difficulty algorithm, anchor, timestamp and reorg economics.
- Review of chain identity values for collisions (magic, ports, prefixes, HRP, xPub/xPrv, coin type).
- Wallet/RPC/signing review for chain-context correctness and large-amount behavior.
- Penetration/network review before public launch (P2P, RPC, wallet, operational setup).
- Reproducible-build verification and release-signing review.
- Independent technical review gates must occur before genesis constants are frozen (Phase P2) and before difficulty vectors or parameters are frozen or merged (Phase P3), and again before release. These gates are not deferred only to Phase P6.

### 10.2 Security disclosure and incident-response (RECOMMENDED, NOT PRESENT)

- Publish a verified security contact and encryption key/process; remove the README statement only after a real channel exists.
- Define severity triage, embargo policy, patch/release procedure, and coordinated disclosure.
- Define incident response for consensus bug, chain halt, reorg, supply anomaly, key compromise and RPC/network compromise.
- Establish monitoring for chain tip, difficulty anomalies, supply, node versions and network partitions.
- No claim of security certification or production readiness is made here.

---

## 11. Testing and Verification Strategy

### 11.1 Test categories

**Mandatory tests (must pass before any production release authorization):**

| Category | Tests | Objective pass criteria | Required evidence |
|---|---|---|---|
| Unit — monetary | Production subsidy boundary heights (0, 1, 1,050,000, 1,050,001, 2,100,000, 2,100,001, 35,700,000, 35,700,001, large heights), 34-era sum, residual, range bounds, isolation from Bitcoin. | Exact integer values match Section 4; no float; Bitcoin limit unchanged; provisional profile unchanged. | Test output, exit codes, test names, source diff limited to tests. |
| Unit — transactions/inputs | `CheckTransaction`, `CheckTxInputs`, `GetValueOut`, overflow/pre-addition, max/max+1/negative, fee boundaries, fee accumulation. | Valid boundary accepted; invalid rejected with expected reason; no overflow. | Unit logs and exit codes. |
| Unit — chain params | Production chain type strings, base params, prefixes, HRP, magic uniqueness, genesis assertions, monetary params, spacing, difficulty flags, deployment config. | Params match approved values; all magics/prefixes unique; genesis hash/merkle assertions match approved constants. | Unit logs, vector files, independent comparison. |
| Unit — validation/block | `CheckBlock`, `ConnectBlock` coinbase/fee checks, production subsidy agreement between mining and validation, rejection of invalid coinbase/era. | Mining template subsidy equals validation subsidy; excessive coinbase rejected; zero genesis reward. | Unit/functional logs. |
| Unit — PoW/difficulty | ASERT vectors (official + independent), compact bits round-trip, clamp, division semantics, overflow; header transition acceptance/rejection. | All official and independent vectors pass; wrong `nBits` rejected; no overflow. | Vector test output and independent script comparison. |
| Unit — key/address/wallet | Base58/WIF/xpub/xprv/Bech32 prefix round-trips, wrong-chain rejection, wallet DB network id, signing/PSBT boundaries, coin selection/fee rounding. | Deterministic vectors pass; wrong-chain rejected; production max accepted; above rejected. | Unit/wallet logs. |
| Genesis validation | Reproducible build of genesis from documented inputs by two independent implementations; hash ≤ target; merkle/txid/serialization equality; zero output value; no premine. | Exact match between implementations and C++ constants; approval record. | Generator output, cross-verification log, owner approval, source constants review. |
| Functional — production chain | Node start from production genesis, chain identity, datadir, address validation, mining blocks, subsidy at height 1, wallet send/receive, RPC boundaries, no Bitcoin address accepted. | All assertions pass on built production chain. | Functional test logs and commands. |
| Functional — multi-node sync | Two or more nodes connect with production magic, sync headers/blocks, reject Bitcoin/test magic peers, exchange transactions. | Sync completes; wrong magic rejected; peers stable. | Functional logs. |
| Reorganisation | Competing branches, including across era boundary and difficulty changes; wallet reorg handling. | Chain with more work wins; subsidy by height correct; wallet state consistent; no stale coins. | Functional logs. |
| Mining | `getblocktemplate`, `submitblock`, valid/invalid coinbase, fee inclusion, next `nBits` correctness, no min-difficulty on production. | Templates build valid blocks; invalid blocks rejected; difficulty matches rule. | Functional/RPC logs. |
| Regression | Existing Bitcoin unit tests, provisional Fairbit `monetary_tests`/`fairbit_tests`, functional Fairbit tests. | All existing tests pass; Bitcoin behavior unchanged; provisional 500 FBT profile unchanged. | Full test logs and exit codes. |
| Build | Clean build of node, CLI, wallet, tests from documented configuration. | Build succeeds with warnings reviewed; binaries hashes recorded. | Build logs, cache config, binary hashes. |

**Conditional tests (required only if the feature is in release scope):**

| Category | Condition | Pass criteria |
|---|---|---|
| GUI tests | If GUI is shipped (`BUILD_GUI=ON`). | Build, chain selection, address/unit display, amount entry boundaries, branding; no stale 21M BTC labels. |
| IPC tests | If IPC is shipped (`ENABLE_IPC=ON` with capnp). | Schema/limit handling is chain-aware; no Bitcoin limit applied to Fairbit; mining/validation IPC tests pass. |
| Fuzz testing | If fuzz build authorized. | Fuzz targets for monetary rules, parsing, validation, PSBT, PoW run without crash; Fairbit targets added; corpus results recorded. |
| Hardware wallet / external signer | If claimed as supported. | Real device or external signer round-trip with approved BIP44 path and prefixes; documented limitations. |
| Benchmarks | If performance claims are made. | Reproducible benchmark results recorded. |

**Optional tests (recommended for maturity):**

- Long-running multi-node stability/soak test (days/weeks) with periodic mining, reorgs, restarts, wallet activity, peer churn.
- Testnet (public or private) launch rehearsal with real seed nodes and monitoring.
- Property-based/property fuzz tests for subsidy and difficulty invariants.
- Cross-implementation full-chain verification (independent block validation on sample history).
- Disaster recovery drills (backup/restore, reindex, wallet recovery, seed-node loss).

### 11.2 Objective pass criteria and evidence requirements

- Every mandatory test must have: exact command, configuration, commit/worktree identity, exit code, raw log saved, and test result summary. Do not claim pass without evidence.
- Monetary and difficulty tests must use exact integer expectations with no tolerance.
- Independent verification scripts must be reproducible and recorded; no reliance on one implementation.
- All existing Bitcoin and provisional Fairbit tests must remain passing.
- Zero unauthorized source changes: diff must be limited to the authorized scope.
- Clean rebuild evidence is required for production binaries (not only incremental builds).
- Functional test evidence must include production chain identity, genesis and subsidy checks.
- Security review findings must be recorded with disposition.
- Release evidence must include reproducible build comparison, signed artifacts and checksums.

### 11.3 Existing testing limitations (OBSERVED)

- Stage 1 builds were incremental up-to-date checks; no clean rebuild.
- Stage 1 tests cover synthetic monetary rules, not production chain wiring.
- Stage 1 did not run full CTest, functional tests, GUI, IPC, fuzz, benchmarks or wallet suites.
- Current functional Fairbit tests verify only provisional 500 FBT chains.
- `build/` has `BUILD_GUI=OFF`, `ENABLE_IPC=OFF`, `BUILD_FUZZ_BINARY=OFF`, `BUILD_BENCH=OFF`.

---

## 12. Implementation Dependency Graph

### 12.1 Ordered dependencies by category

**A. Architecture decisions (engineering + owner acceptance)**

- A1. Confirm Option 1: add production chain type, preserve Bitcoin and provisional Fairbit chains (S2D-001).
- A2. Decide production test-chain layout and whether new production testnet/regtest types are added (S2D-002).
- A3. Decide kernel API exposure and IPC/GUI scope (S2D-024, S2D-023, A4).
- A4. Decide default chain and binary naming/branding (S2D-012, S2D-015).
- A5. Define production wallet/BIP44/external signer policy (S2D-017, S2D-026).

**B. Owner-approved protocol decisions**

- B1. Proof-of-work algorithm, launch security assumptions and difficulty algorithm/parameters (S2D-031, S2D-035, S2D-003, S2D-004, S2D-005, S2D-006). Final ASERT parameters and vectors depend on frozen genesis anchor inputs from B2.
- B2. Genesis input design and freeze: timestamp, scriptSig/output, block version, coinbase transaction version/locktime, nonce rule, reproducible generation and final constant freeze (S2D-007 to S2D-011, S2D-032; P0 freezes design inputs, D2/P2 performs generation, E3 review and final freeze). Genesis inputs are frozen before dependent difficulty parameters and before final production chain parameters.
- B3. Activation heights, deployments, BIP94, minimum-difficulty policy and production block header version policy (S2D-019, S2D-005, S2D-006, S2D-029).
- B4. Confirm production monetary wiring does not alter approved values (S2D-020; already approved; implementation only).
- B5. Fee, relay and mempool policy at the production range (S2D-033).
- B6. Cross-chain replay-mitigation acceptance or requirement (S2D-034).

**C. Production configuration decisions**

- C1. Network identity: chain string, magic, ports, datadir/config/binary names, user agent (S2D-012 to S2D-015).
- C2. Address prefixes, HRP, BIP44 coin type (S2D-016, S2D-017).
- C3. Seeds/bootstrap, minimum chain work, assume-valid, snapshot/metadata (S2D-018, S2D-006, S2D-021, S2D-022).
- C4. Wallet, GUI, IPC, offline tool policy (S2D-025, S2D-026, S2D-023, S2D-024).
- C5. Security disclosure, incident response, release policy (S2D-027, S2D-028, S2D-030).

**D. Implementation tasks (only after explicit phase authorization)**

- D1. Add production chain-type scaffolding without production consensus chain params (after A1 and needed identity decisions). Do not register a production chain-params factory that can start a production node yet.
- D2. Build reproducible genesis generator from frozen inputs, cross-verify and freeze constants (after B2 inputs; explicit authorization required; independent review gate E3 before freeze).
- D3. Implement difficulty dispatch/ASERT using frozen genesis anchor inputs (after B1 algorithm decision and D2 freeze; independent review gate E2 before merge or parameter freeze).
- D4. Integrate final production chain params and consensus fields with frozen genesis constants and difficulty dispatch (after D1, D2, D3, B3, C1, C2, C3; E1/E2/E3 gates cleared).
- D5. Wire mining, wallet, RPC, kernel, GUI/IPC if in scope (after D4, C4, B5; includes miner fee hardening).
- D6. Add unit/functional/regression tests (parallel with authorized tasks, production-chain tests after D4).
- D7. Build clean binaries and evidence (after D4-D6).
- D8. Establish disclosure channel, incident response and release process (before public launch).

**E. Security and independent technical review tasks**

- E1. Independent monetary/subsidy verification (before D4 acceptance).
- E2. Independent difficulty/ASERT review and vector verification (gate before difficulty freeze or merge in D3, not only at release).
- E3. Independent genesis reproducibility and identity collision review (gate before genesis freeze in D2 and before D4).
- E4. Consensus, wallet, RPC, P2P, fee-policy and replay security review (after D5, before public testnet or release).
- E5. Reproducible build and release artifact audit (after D7).
- E6. Operational security review (seeds, monitoring, key management; before public testnet or launch).

**F. Release and deployment tasks**

- F1. Private multi-node and testnet rehearsal; public testnet only after E4/E6 findings are dispositioned and separately authorized.
- F2. Release candidate build, reproducible comparison, signed tags/checksums.
- F3. Launch configuration, seed-node operations, monitoring, incident plan.
- F4. Mainnet launch only after explicit final owner authorization. **Not authorized by this package.**

### 12.2 Critical path

```text
Owner decisions (S2D-001..S2D-035)
  -> Option 1 chain architecture + identity policy (S2D-001, S2D-012..018, S2D-034)
  -> PoW algorithm, security assumptions and difficulty design (S2D-003..006, S2D-031, S2D-035)
  -> Chain-type scaffolding only (D1/P1; no production consensus chain params)
  -> Genesis inputs frozen -> generator + cross-verification -> E3 review -> genesis freeze (S2D-007..011, S2D-032; D2/P2)
  -> Difficulty/ASERT implementation using frozen genesis anchor -> E2 review -> merge/freeze (D3/P3)
  -> Final production chain params integration (D4/P4; after D2 and D3)
  -> Mining/RPC/wallet/kernel integration (D5/P5; includes S2D-033 fee policy)
  -> Unit + functional + reorg + mining + wallet tests (D6)
  -> Clean build + E4/E5 broad independent security and release audit (D7, E1-E6)
  -> Private rehearsal + release process (F1-F2)
  -> Final owner launch approval (F3-F4)
```

### 12.3 Blockers on the critical path

1. Missing owner decisions (at minimum chain architecture, difficulty, PoW algorithm/security assumptions, genesis, identity, fee policy, replay-mitigation acceptance).
2. Coupling between genesis `nTime`/`nBits` and difficulty anchor; genesis inputs must be frozen before final ASERT constants and final chain params.
3. No ASERT implementation or approved parameters.
4. No production chain type or final production chain parameters.
5. No production genesis.
6. Disabled GUI/IPC/fuzz build; no production functional test.
7. No security disclosure channel, independent audit, reproducible release process.
8. Legacy monetary defaults in tools/wallet fallback still need policy/audit.

---

## 13. Risk Register

| ID | Risk | Likelihood | Impact | Evidence / cause | Mitigation / recommendation | Status |
|---|---|---|---|---|---|---|
| R-001 | Bitcoin regression from shared consensus edits | Medium | Critical | Production wiring touches shared chain params and difficulty dispatch. | Keep production values chain-specific; never change Bitcoin defaults; full Bitcoin regression suite; separate phases. | Open |
| R-002 | Difficulty algorithm mismatch / 60 s spacing flaw | High | Critical | No ASERT code; current pow.cpp periodic retarget; provisional 600 s settings unsuitable. | Owner-approved algorithm; independent review; official vectors; reorg/manipulation tests. | Open |
| R-003 | Genesis constants wrong or non-reproducible | Medium | Critical | No production genesis; coupled to ASERT anchor. | Deterministic generator + two independent implementations + owner freeze before implementation. | Open |
| R-004 | Network identity collision (magic/ports/prefixes/HRP) | Medium | High | Phase C values only proposals; no collision verification recorded. | Collision-check and vectors; owner approval; tests comparing all chains. | Open |
| R-005 | Cross-chain replay or user address confusion | Medium | High | Raw tx format has no chain id; user may reuse keys/addresses. | Unique magic/prefixes/HRP/coin type; document risk; reject wrong-network addresses; never reuse Bitcoin keys. | Open |
| R-006 | Monetary limit leak via legacy/tool paths | Medium | Medium | `bitcoin-tx`, single-arg RPC helpers, wallet fallback use Bitcoin limit. | Audit callers; keep compatibility defaults; explicit chain context; tests at 21M and 210M. | Open |
| R-007 | Miner fee overflow / invalid template | Low | Medium | `node/miner.cpp:287` lacks bound; consensus rejects later. | Add pre-addition fee bounds and tests in authorized mining phase. | Open |
| R-008 | Low early chainwork / long-range reorg | High | High | New chain, empty seeds/chainwork, no checkpoints. | Seed-node plan, independent operators, confirmation policies, minimum chain work after real data, monitoring. | Open |
| R-009 | Eclipse attack at bootstrap | Medium | High | Empty seeds at launch; manual peer setup. | Multiple independent seed nodes; peer diversity guidance; monitoring. | Open |
| R-010 | Timestamp/difficulty manipulation | Medium | High | ASERT uses timestamps; timewarp rules unresolved. | Choose BIP94/timewarp rule; test timestamp boundaries; monitor anomalies. | Open |
| R-011 | Invalid coinbase inflation | Low | Critical | Consensus checks exist; production chain not tested end-to-end. | Production-chain coinbase boundary and era tests; independent supply verification. | Open |
| R-012 | Wallet signing/PSBT regression at production amounts | Medium | High | Legacy defaults; modified signing code; no production-chain wallet tests. | Full signing audit and tests; fail-closed chain context; external signer check. | Open |
| R-013 | Hardware wallet / BIP44 incompatibility | High | Medium | No coin type approved; external signer support unverified. | Owner coin-type decision; document limitations; compatibility test if claimed. | Open |
| R-014 | GUI/IPC/fuzz unverified | High | Medium | Disabled in build; stale GUI labels; IPC Bitcoin constant. | Separate build/setup authorization; fix labels/schema design; verify before claiming support. | Open |
| R-015 | No security disclosure / incident process | High | High | README states none exists. | Establish verified channel and incident-response procedure before public network. | Open |
| R-016 | Release integrity not established | High | High | No reproducible builds, signed releases or release process. | Define reproducible build, signing, checksum and CI evidence before release. | Open |
| R-017 | Documentation/history inconsistency | Medium | Low | Older reports contain stale statuses/typo (e.g., D21 total); Stage 1 report corrected in place per authorization. | Use Stage 1 closure + this package as current references; corrections only under explicit authorization. | Partially controlled |
| R-018 | Scope creep / production work without authorization | Medium | High | Feasibility docs could be mistaken for approval. | Explicit authorization boundaries; stop on any required source change; owner gates. | Open |
| R-019 | Proof-of-work security assumptions undefined | Medium | High | No launch hashrate, rental-attack, 51% attack or selfish-mining assumptions documented. | Owner-approved S2D-035 assumptions; monitoring and confirmation policy; independent review. | Open |
| R-020 | Fee/relay policy and fee estimation unverified at 210M range | Medium | Medium | Bitcoin-derived defaults not audited; policy/fee estimation uses floating point while consensus monetary range is integer. | Owner decision S2D-033; audit and boundary tests; keep policy floating point separate from consensus arithmetic. | Open |
| R-021 | Cross-chain replay-mitigation acceptance not recorded | Medium | Medium | Raw transactions carry no chain id; distinct identity prevents confusion but not raw transaction replay. | Explicit owner decision S2D-034; distinct keys/derivation paths/coin type; user documentation and tests. | Open |

---

## 14. Outstanding Owner Decisions

**Decision register rules:** recommendations are not approvals. Status is `OPEN — OWNER APPROVAL REQUIRED` unless marked approved. Every decision requires explicit owner approval before related implementation.

| ID | Question | Available alternatives | Technical advantages | Technical disadvantages | Security implications | Dependencies | Recommended option (if supported) | Owner approval required | Current status |
|---|---|---|---|---|---|---|---|---|---|
| S2D-001 | Chain architecture: how to add production Fairbit? | A) Add `ChainType::FAIRBIT`, preserve Bitcoin + provisional chains; B) replace Bitcoin mainnet; C) Fairbit-only fork layout. | A: least invasive, preserves upstream tests/history, easy review. B: default main becomes Fairbit. C: clean product identity. | A: Bitcoin code remains in binary; default UX must be set. B: breaks many upstream tests/merges; consensus assumption mixing risk. C: largest divergence and test rewrites. | A minimizes regression risk; B/C increase chance of Bitcoin parameter leakage. | None. | **A** (Phase C recommendation). | Yes | OPEN |
| S2D-002 | Production testnet/regtest layout: keep provisional two test chains unchanged and add production chain only, or add production-specific testnet/regtest? | A) Keep provisional `fairbit-testnet`/`fairbit-regtest` unchanged; add only production `fairbit`. B) Add new production-aligned test chains. C) Repurpose provisional test chains (violates D4D-003). | A preserves approved D4D-003 and existing tests. B gives production-schedule testnets. C reduces chain types. | A: production schedule not exercised on a long-lived test network unless added. B: more chain types/tests. C: breaks approved preservation and existing tests. | A lowest risk to existing evidence; C would change test identity and tests. | S2D-001, D4D-003. | **A** now; B optional later if public testnet desired. | Yes | OPEN |
| S2D-003 | Difficulty algorithm for production 60 s spacing? | A) ASERT (aserti3-2d); B) Bitcoin periodic retarget with tuned timespan; C) Other DAA. | A: per-block adjustment, documented proposal, handles hashrate changes quickly. B: reuses existing code. C: can target specific attacks. | A: new consensus code and vector work. B: slower adjustment, manipulation windows, 60 s with 14-day interval is 20,160 blocks. C: unknown review cost. | A reduces hashrate oscillation risk if correctly implemented; B risks long difficulty lag and manipulation. | S2D-004, S2D-005, S2D-011. | **A** (ASERT), conditional on independent review and official vectors. | Yes | OPEN |
| S2D-004 | ASERT parameters if selected: half-life, anchor strategy, synthetic parent time, clamp policy, division semantics. | Phase C proposal: half-life 7,200 s; genesis anchor height 0; parent time `genesis nTime - 60`; powLimit clamp; truncation-toward-zero; 16-bit fixed point. Alternatives: different half-life; future fixed anchor; dynamic anchor. | Genesis anchor is deterministic from genesis; 7,200 s is 120 blocks at 60 s. | Too-short half-life amplifies noise/manipulation; long-range anchor needs future data. | Wrong division/clamp/overflow can shift difficulty catastrophically; full official vectors must be verified. | S2D-003, S2D-007, S2D-009/S2D-011 (genesis nBits). | **Phase C proposal after full official vector verification**, or owner-chosen half-life. | Yes | OPEN |
| S2D-005 | Production `powLimit` and genesis `nBits`? | A) `powLimit = 0x00000000ffff...`, compact `0x1d00ffff` (easiest launch target). B) Harder calibrated target based on expected hashrate. | A: bootstrap easier, safe clamp for early blocks. B: reduces early fast-block risk. | A: high early block rate until difficulty adjusts; mining manipulation during low difficulty. B: risk launch stall if hashrate lower than estimated. | Must match ASERT overflow assumptions; too-easy early chain allows rapid reorg/mining. | S2D-003, S2D-004. | **A** for initial launch with monitoring, unless owner has measured hashrate evidence for B. | Yes | OPEN |
| S2D-006 | `nMinimumChainWork`, `defaultAssumeValid`, snapshot metadata, `enforce_BIP94`, and checkpoint policy? | A) Zero/empty at launch, no snapshots, checkpoints unavailable (removed upstream). B) Add values later from real chain data. C) Pre-set fabricated values (rejected). | A is honest and safe. B can speed sync after real data exists. | A: slower initial sync/header protection. | Fabricated or Bitcoin-copied values cause trust failure; zero values reduce checkpoint-like protection at launch. | S2D-001, S2D-003, S2D-007. | **A** at launch; B only with real data and owner approval. | Yes | OPEN |
| S2D-007 | Genesis timestamp policy and exact `nTime`? | A) Fixed documented UTC timestamp chosen before generation. B) Timestamp at launch. | A enables reproducible freeze and ASERT anchor constants. B is event-accurate. | Both must not be future-dated relative to node startup; fixed timestamp must be clearly documented. | Wrong timestamp affects ASERT anchor and initial sync time checks. | S2D-003/S2D-004. | **A** with owner-chosen documented timestamp. | Yes | OPEN |
| S2D-008 | Genesis coinbase scriptSig message and encoding? | A) Short Fairbit-specific ASCII provenance message, deterministic push encoding. B) Include `nBits` and/or height push plus message. | A simple and reproducible. B follows Bitcoin core genesis style more closely (not required for genesis). | Must avoid copying Bitcoin text; encoding must be documented exactly. | Message is committed in genesis hash; misleading text is permanent. | S2D-007, S2D-009. | **A**; exact bytes owner-approved. | Yes | OPEN |
| S2D-009 | Genesis output script? | A) `OP_RETURN <short data>`; B) `OP_FALSE OP_RETURN <data>`; C) empty `OP_RETURN`. | All zero-value and unspendable; A matches existing test genesis shape. | Script bytes affect merkle root/hash; needs exact approval. | Zero value avoids premine ambiguity; do not use spendable key script. | S2D-008, S2D-010. | **A** with short documented data. | Yes | OPEN |
| S2D-010 | Genesis nonce search rule? | A) Deterministic search from 0 upward, lowest valid nonce, documented fallback if exhausted. B) Arbitrary mined nonce with documented method. | A reproducible and auditable. B simpler to pick a favorite. | B less reproducible and potentially non-deterministic. | Reproducibility is key to independent verification. | S2D-005, S2D-007..009. | **A**. | Yes | OPEN |
| S2D-011 | Repro procedure and freeze of genesis timestamp/script/nBits/nonce/merkle/hash? | A) Deterministic generator + second independent implementation + owner sign-off then freeze constants. B) Single implementation freeze (not recommended). | A gives audit and reproducibility. B faster but weaker. | A takes extra work; any later change invalidates downstream constants. | Errors in frozen genesis are catastrophic and unrecoverable after launch. | S2D-005, S2D-007..010, S2D-003/004. | **A**; this report does not generate or freeze any value. | Yes | OPEN |
| S2D-012 | Production chain string, CLI flag and default chain? | A) `fairbit` string via `-chain=fairbit`, keep Bitcoin `main` default, optional `-fairbit` alias later. B) Add `-fairbit` now. C) Make Fairbit the default chain. | A additive and low risk. B convenient; C product-brand default. | C breaks Bitcoin default expectations and tests; B extra work. | Default chain mistakes can start wrong network; clear chain strings reduce confusion. | S2D-001, S2D-015. | **A** unless owner explicitly wants branded default later. | Yes | OPEN |
| S2D-013 | Production mainnet magic bytes? | A) `46 42 54 01` (Phase C proposal) after collision check. B) Another unique 4-byte value. | `FBT`+version is recognizable and distinct from provisional 02/03. | Must verify no collision with known protocols/networks. | Collision risks peer/wallet/datadir mix-ups. | S2D-001. | **A** if collision check passes. | Yes | OPEN |
| S2D-014 | Production default P2P port and RPC port? | A) 9377 / 9376 (Phase C). B) Other free registered/operationally suitable ports. | A memorable and non-Bitcoin. | Must verify availability and deployment firewall/service conventions. | Exposed RPC is dangerous; ports are not security boundaries. | S2D-001, S2D-015. | **A** if registration/availability checks pass. | Yes | OPEN |
| S2D-015 | Production datadir, config filename, binary names, user agent and aliases? | A) datadir `fairbit`, keep `bitcoin.conf`/binary names initially, user agent `/FAIRBIT:<version>/`. B) Full `fairbit` naming with aliases. | A minimal compatibility impact. B clearer branding. | B needs packaging, scripts, docs and support work; A may confuse brand identity. | Distinct datadir required; config naming affects operations not consensus. | S2D-012, S2D-013. | **A** for first implementation; naming review before release. | Yes | OPEN |
| S2D-016 | Production Base58 prefixes (P2PKH/P2SH/WIF), extended-key prefixes, Bech32 HRP? | A) Phase C proposals: `0xE5`/`0xB1`/`0xE6`, xpub `04464254`, xprv `04464255`, HRP `fbt`. B) Another collision-free set. | A has design work and expected textual forms. | Must verify exact vectors and avoid collisions with known networks; P2PKH `0xE5` typically gives `F` addresses (verify). | Prefix/HRP collision causes address confusion and loss risk. | S2D-001, S2D-012. | **A** after collision and vector verification. | Yes | OPEN |
| S2D-017 | BIP44 coin type and wallet derivation policy? | A) Apply for a SLIP-0044 registration and use it once granted. B) Project-internal derivation path until registration. C) Reuse existing coin type (not recommended). | A industry compatible. B no waiting. C works with existing tools. | B breaks hardware wallet default derivation. C causes cross-chain key/address reuse and confusion. | Reuse of Bitcoin/other coin type increases cross-chain replay/address-reuse risk. | S2D-026, S2D-016. | **A**; use documented temporary path only if owner accepts compatibility limits. | Yes | OPEN |
| S2D-018 | Seed/bootstrap nodes and DNS/fixed seed policy? | A) No DNS/fixed seeds at launch; operator-provided seed nodes via config; owner-approved real seeds later. B) Hard-code seeds now. | A avoids invented/unowned infrastructure. B improves discovery. | A requires manual config. B risks unavailable or hijacked seeds. | Unverified or centralized seeds enable eclipse attacks. | S2D-013, S2D-014. | **A**. | Yes | OPEN |
| S2D-019 | Activation heights and deployments? | A) Activate BIP34/65/66/CSV/SegWit/Taproot at height 1 or defined early heights; testdummy/versionbits inactive. B) Staggered future activation schedule. | A simple and auditable for new chain. B allows staged validation. | B adds complexity and versionbits coordination. | Wrong activation allows invalid scripts or consensus split. | S2D-003, S2D-005, S2D-011. | **A** with exact heights owner-approved; define block version policy. | Yes | OPEN |
| S2D-020 | Confirm production monetary wiring values and preservation of provisional profile? | Approved values: 100 FBT, 1,050,000, 210M FBT, Interpretation A, 60 s, provisional profile unchanged. | Matches D4D-001/002A/002B/003. | No alternative recommended. | Any deviation breaks approved monetary policy. | S2D-001, S2D-003. | **Confirm approved values only**; do not change provisional profile. | Yes (confirmation) | APPROVED POLICY; implementation not authorized |
| S2D-021 | Operational reorg/confirmation and chainwork policy (including whether to publish checkpoints/assume-valid once real data exists)? | A) No static checkpoints; publish validation/confirmation guidance; update min chain work/assume-valid only from real data. B) Hard-code checkpoints (codebase removed checkpoint support). | A matches code and avoids maintenance. B unavailable without code work. | A relies on chainwork and monitoring. | Weak assumptions can enable invalid sync or reorg surprises. | S2D-006, S2D-018. | **A** at launch. | Yes | OPEN |
| S2D-022 | Prune height, assumed blockchain size, chain tx data, headers sync params for production? | A) Conservative small launch values (e.g., prune 100,000 per Phase C), realistic 0/placeholder size, standard headers-sync params. B) Other values. | A avoids fake historical data. B can be tuned. | Placeholder sizes may show wrong disk warnings until measured. | Wrong assumptions could mislead operators or prune too aggressively. | S2D-015, S2D-011. | **A** with owner-reviewed exact values. | Yes | OPEN |
| S2D-023 | GUI scope and display unit naming (`FBT` vs `BTC`)? | A) Defer GUI; fix labels before any GUI release. B) Build GUI now with `FBT` unit. C) Build GUI with Bitcoin unit maintained. | A focuses on consensus first. B gives product identity. C avoids unit changes. | GUI disabled currently; stale 21M labels wrong for both chains. | UI amount confusion can cause user loss if labels/units wrong. | S2D-001, S2D-016, GUI build setup. | **A** defer until consensus/chain decisions; then fix labels and decide unit. | Yes | OPEN |
| S2D-024 | IPC scope and monetary-limit handling? | A) Keep IPC disabled for initial production; B) Enable IPC with chain-aware limits in messages/node enforcement; C) Leave Bitcoin schema constant as-is (not safe for Fairbit limits). | A avoids unbuilt path. B supports external mining clients. | IPC needs capnp build and tests; C risks rejecting/accepting wrong limits. | Incorrect limit handling could affect mining/validation integration. | S2D-001, build setup. | **A** now; **B** if IPC required later. | Yes | OPEN |
| S2D-025 | Offline `bitcoin-tx` monetary limit policy? | A) Keep Bitcoin-compatible default limit and document it. B) Add chain-aware mode. C) Change default to Fairbit limit (breaks Bitcoin compatibility). | A preserves compatibility. B supports Fairbit tooling. C simple for Fairbit. | B adds tool work; C breaks Bitcoin behavior and tests. | Rejecting valid Fairbit amounts is usability issue; accepting above Bitcoin limit in Bitcoin mode is compatibility issue. | D4H-002. | **A** now; **B** in later tool phase if needed. | Yes | OPEN |
| S2D-026 | Wallet compatibility scope: BIP44, hardware wallets, external signer, backup/restore, fail-closed chain context? | A) Require chain context and document compatibility; implement BIP44 after coin type; B) Support external signer/hardware wallets explicitly; C) Minimal internal daemon wallet only. | A/B give user self-custody options. C reduces scope. | A requires coin-type and testing. B depends on external vendors. C limits usability. | Missing chain context or wrong derivation can lead to invalid signing or address confusion. | S2D-017, S2D-016, S2D-024. | **A** first; decide B separately. | Yes | OPEN |
| S2D-027 | Security disclosure channel and incident-response process? | A) Establish verified email/key, triage, embargo, patch process before public testnet/mainnet. B) Defer until launch (not recommended). | A enables responsible disclosure. B less work. | B leaves users unable to report vulnerabilities safely and raises zero-day risk. | Essential for security response. | S2D-030, release phase. | **A** before any public network. | Yes | OPEN |
| S2D-028 | Release, signing and reproducible-build process? | A) Documented reproducible build (depends/guix or fixed environment), signed tags/binaries, checksums, CI evidence. B) Local builds only. | A auditability and supply-chain trust. B faster. | A requires infrastructure and discipline. B weak supply-chain integrity. | Users cannot verify binaries match source. | S2D-027, S2D-030. | **A**. | Yes | OPEN |
| S2D-029 | Production block header version and deployment bits policy? | A) Version 1 baseline with inactive/defined deployments consistent with S2D-019. B) Specific versionbits signaling plan. | A simple. B future flexibility. | Must match validation and mining template. | Wrong version rules can reject valid blocks or allow unsupported versions. | S2D-019, S2D-003. | **A** unless versionbits campaign approved. | Yes | OPEN |
| S2D-030 | Final production activation and launch authorization (including genesis freeze)? | A) Separate explicit owner authorization after all gates and audits. B) Authorization tied to this package (not valid). | A clear safety gate. | A slower; B unsafe. | Launch without gates can permanently freeze wrong genesis/consensus. | All prior decisions and gates. | **A**; no launch authorized here. | Yes | OPEN |
| S2D-031 | Explicit production proof-of-work algorithm? | A) Existing double-SHA-256 (SHA-256d) header PoW; B) alternative algorithm (for example memory-hard or ASIC-resistant); C) delegated/merged mining (requires separate design). | A reuses inspected validation code (`CheckProofOfWork` `src/pow.cpp:140-144`, `DeriveTarget` `src/pow.cpp:146-159`, `CheckProofOfWorkImpl` `src/pow.cpp:161-170`) and standard tooling. B may change mining distribution. C could borrow security but needs major changes. | A exposes the chain to SHA-256 ASIC rental markets. B/C need deep consensus work, new review and tooling; C changes trust and security assumptions. | Algorithm choice determines 51% attack cost, rental exposure, selfish-mining risk and verification surface. | S2D-035, S2D-003, S2D-005, S2D-011. | **A** for initial launch; alternatives require separate feasibility and security review. | Yes | OPEN |
| S2D-032 | Genesis block header version and coinbase transaction version/locktime? | A) Header version 1; coinbase transaction version 1; `nLockTime = 0`; sequence `0xffffffff`; B) other values with explicit rationale. | A matches existing genesis helpers and standard serialization, simple reproducibility. B might align with future transaction rules. | A may need explicit handling if later versions are required. B adds ambiguity and serialization review. | These fields are committed in the genesis hash and txid; changing them later invalidates genesis and all chain data. | S2D-007 to S2D-011. | **A** unless a specific version policy is approved. | Yes | OPEN |
| S2D-033 | Fee, relay and mempool policy, including dust, minimum relay fee, maximum transaction fee, fee filters, package limits and fee estimation? | A) Inherit Bitcoin-derived defaults after audit; B) Fairbit-specific values for 210M supply and 60 s spacing; C) mixed policy. | A is lowest code change. B can tune dust, fee limits and estimation to Fairbit scale. C is flexible. | A may carry assumptions tuned for Bitcoin scale/spacing. B needs analysis and boundary tests. C adds complexity. | Wrong fee, dust or limit values can reject valid Fairbit transactions, allow uneconomical relay or denial-of-service, or misestimate fees. Consensus monetary range must remain chain-specific and integer; fee-estimation code uses floating point. | S2D-020, S2D-003, S2D-022, S2D-026. | **A** with a documented audit and boundary tests at the 210M range, unless owner chooses B; review fee-estimation floating point and rounding explicitly. | Yes | OPEN |
| S2D-034 | Explicit acceptance of base cross-chain separation or requirement for additional replay mitigation? | A) Accept base separation only: unique magic, prefixes, HRP, distinct keys/derivation and no extra consensus replay rule; B) add explicit replay protection or a chain-ID rule; C) other operational policy. | A needs no consensus format change and matches the Bitcoin model. B may reduce raw transaction replay. C is flexible. | A raw transactions can be replayed if the same keys and UTXO conditions exist on another chain. B requires consensus/wallet changes and testing. C depends on user behavior. | Cross-chain replay can move funds on another chain when transaction format and key conditions match; unique identity reduces user confusion but does not stop raw transaction replay. | S2D-013, S2D-016, S2D-017, S2D-026. | **A** with explicit risk acceptance, distinct derivation paths/coin type and user documentation; **B** only if the owner requires it. | Yes | OPEN |
| S2D-035 | Proof-of-work security assumptions, including launch hashrate, rental-attack exposure, 51% attack economics and selfish-mining considerations? | A) Document accepted assumptions for launch hashrate, rental market, 51% attack cost and selfish mining; B) launch without defined assumptions (not recommended); C) different consensus security mechanism. | A makes risk explicit and supports monitoring, confirmation policy and incident planning. B requires no work. C can change the security model. | A estimates may be uncertain and need revision; B hides risk; C requires major design. | Defines expected attack cost, reorg tolerance, confirmation guidance and whether ASIC/rental or selfish-mining exposure is acceptable. | S2D-031, S2D-003, S2D-005, S2D-006, S2D-021. | **A** before launch; no hashrate or cost values are invented here; the owner must state the accepted assumptions. | Yes | OPEN |

**Register count: 35 decisions.** S2D-020 records already-approved policy and still requires explicit implementation authorization. No decision above is granted by this report.

---

## 15. Recommended Implementation Phases

Each phase requires separate explicit owner authorization. No phase below is authorized now. These phases are independent of the D4H Stage 2 label used for consensus test verification; they cover the production program.

### Phase P0 — Owner decisions and input design freeze (documentation only)

- Resolve S2D-001 to S2D-035 as needed for each dependent phase, including S2D-031 (PoW algorithm), S2D-032 (genesis version fields), S2D-033 (fee/relay/mempool policy), S2D-034 (replay-mitigation acceptance) and S2D-035 (PoW security assumptions).
- Freeze design inputs only: chain architecture, network identity policy, genesis input design (timestamp policy, scriptSig/output, version fields, initial `nBits`, nonce rule), difficulty algorithm and proposed parameters, PoW algorithm and security assumptions, activation schedule, wallet/tool policy and fee/replay policies.
- Do not generate final genesis constants, final ASERT vectors/constants or production chain parameters in P0.
- Deliverable: approved decision record and updated specification.
- Exit gate: explicit written approvals with no ambiguity; no code changes.

### Phase P1 — Production chain-type scaffolding

- Add the production chain type and strings, base params, and CLI/GUI/kernel switch cases as approved, preserving Bitcoin and provisional Fairbit chains.
- Keep production consensus chain params, genesis constants and difficulty behavior inactive: do not register a production chain-params factory that can start a production node until P4.
- Add unit tests for chain strings, parsing, base params and identity isolation.
- Exit gate: clean build; scaffolding tests and existing regressions pass; no production consensus chain is startable.

### Phase P2 — Genesis generation, independent review and freeze

- Under explicit authorization, build a deterministic generator and a second independent implementation from the frozen P0 genesis inputs.
- Cross-verify serialization, merkle root, txid, hash, target and nonce.
- Independent technical review gate E3 must review the inputs, generator and cross-verification results before the owner freezes final genesis constants.
- Owner approves and freezes the final constants; only then may they be recorded for P4 integration with assertions.
- No production node activation or mainnet launch. This report performs no generation.
- Exit gate: E3 pass, reproducible cross-verification record, owner freeze approval, tests that fail on drift.

### Phase P3 — Difficulty implementation and independent review

- Implement the approved difficulty rule (for example ASERT) in chain-specific dispatch using the frozen genesis anchor inputs from P2, including header-sync transition logic.
- Verify official and independent vectors, clamps, overflow, division semantics and timestamp boundaries.
- Independent technical review gate E2 must review the implementation and vector results before difficulty constants are frozen or the code is merged.
- Exit gate: E2 pass; vectors pass; Bitcoin difficulty unchanged; no production network launch.

### Phase P4 — Final production chain parameter integration

- Add or complete the production `CChainParams` class, factory registration and consensus fields using the frozen genesis constants from P2 and the approved difficulty implementation from P3.
- Wire approved production monetary values (100 FBT, 1,050,000 interval, 210,000,000 FBT maximum, Interpretation A, 60 s spacing), approved network identity and approved activation rules.
- Add unit tests for chain identity, genesis assertions, params, isolation and monetary boundaries. Independent monetary verification E1 must pass before acceptance.
- Exit gate: clean build; unit tests and Bitcoin/provisional regressions pass; E1/E2/E3 gates cleared; no network launch.

### Phase P5 — Mining, wallet, RPC and kernel integration

- Harden miner fee accumulation; verify template subsidy and difficulty.
- Audit and verify chain context in wallet/signing/RPC; resolve legacy defaults policy without global Bitcoin breakage; apply approved fee policy S2D-033.
- Add production functional tests: node start, mining, subsidy, send/receive, RPC boundaries, wrong-network rejection and reorg.
- Enable GUI/IPC/fuzz verification only if separately authorized and in scope.
- Exit gate: production-chain functional tests pass; Bitcoin/provisional regressions pass; no undocumented assumptions.

### Phase P6 — Independent security review, disclosure and rehearsal

- Broad independent review of consensus, wallet, RPC, P2P, fee policy, replay assumptions, identity, reproducible build and operational setup; this builds on, and does not replace, gates E2 and E3.
- Establish the verified disclosure channel and incident-response plan.
- Run private multi-node/testnet rehearsal; a public testnet requires separate owner authorization after review findings are dispositioned.
- Exit gate: findings resolved or explicitly accepted by the owner; no critical unresolved issue; disclosure and incident-response process exist; multi-node sync/reorg/mining/wallet tests pass.

### Phase P7 — Release candidate and public launch (separately authorized only)

- Reproducible release build, signed artifacts/checksums, release notes, license/attribution.
- Final owner launch authorization (S2D-030). Mainnet launch is **NOT AUTHORIZED** by this package.

---

## 16. Stage 2 Authorization Boundaries

**This document is a feasibility and authorization package. It grants no authorization.**

### 16.1 Explicitly not authorized by this phase

- No production source code changes.
- No test changes.
- No CMake or build configuration changes.
- No new `ChainType::FAIRBIT` implementation.
- No production `CChainParams` class or parameter wiring.
- No production monetary parameter activation.
- No genesis mining, generation, installation or activation.
- No consensus rule change or consensus activation.
- No difficulty/ASERT implementation.
- No network identity assignment.
- No network deployment, public testnet or mainnet launch.
- No commit, staging, reset, cleanup, deletion or branch/HEAD change.
- No modification of historical reports, Stage 1 completion report, or `.save` file.

### 16.2 What the owner must authorize separately before implementation

1. Explicit acceptance or modification of the architecture and decisions in Section 14.
2. Exact phase authorization naming files, functions, tests and acceptance gates (following the D4H pattern of explicit, bounded scopes).
3. Separate authorization for any genesis generation step.
4. Separate authorization for build configuration changes (GUI/IPC/fuzz) if needed.
5. Separate authorization for test execution and clean rebuilds with preservation method.
6. Final separate authorization for release and launch.

### 16.3 Authorization boundary table

| Activity | Current status |
|---|---|
| Read-only inspection and documentation (this package) | Completed under owner authorization for documentation only. |
| Production implementation (any source change) | **NOT AUTHORIZED** |
| Test changes | **NOT AUTHORIZED** |
| Build configuration changes | **NOT AUTHORIZED** |
| Genesis generation/mining | **NOT AUTHORIZED** |
| Production parameters or network identity | **NOT AUTHORIZED** |
| Consensus activation | **NOT AUTHORIZED** |
| Stage 2 implementation | **NOT AUTHORIZED** |
| Security certification | Not claimed |
| Production readiness | **NOT ESTABLISHED** |

---

## 17. Final Feasibility Recommendation

**Overall feasibility assessment: FEASIBLE WITH CONDITIONS.**

**Architecture readiness:**

| Area | Readiness | Reason |
|---|---|---|
| Monetary rules engine | Conditionally ready | Chain-specific `Consensus::MonetaryRules` exists; approved schedule implemented; Stage 1 production-value tests passed for synthetic rules. |
| Consensus validation plumbing | Conditionally ready | Transaction/input/output/coinbase/fee checks use chain monetary rules; need production chain context tests. |
| Chain type and params | Not ready | No production `ChainType::FAIRBIT` or params class. |
| Difficulty for 60 s | Not ready | No ASERT code; periodic retarget conflicts with production spacing assumptions; parameters unapproved. |
| Genesis | Not ready | No production genesis; design inputs unapproved; coupled to difficulty anchor. |
| Network identity | Not ready | No approved production identity values. |
| Wallet/RPC | Partially ready | Chain-aware paths exist; legacy defaults, BIP44, hardware wallet, backup and tooling policies unresolved. |
| Mining | Partially ready | Uses chain subsidy and difficulty functions; fee accumulation hardening and ASERT wiring missing. |
| GUI/IPC/fuzz | Not verified | Disabled in current build; GUI labels and IPC constant need work if in scope. |
| Security/disclosure/release | Not ready | No independent audit, disclosure channel, reproducible release or incident-response process. |

**Production blockers (must clear before any production implementation or launch):**

1. Owner approval of chain architecture, production chain identity, cross-chain replay-mitigation acceptance (S2D-034), proof-of-work algorithm (S2D-031), proof-of-work security assumptions (S2D-035), difficulty algorithm and 60-second spacing parameters (S2D-001..006, S2D-012..019).
2. Owner approval of genesis design and version fields, reproducible generation and freeze (S2D-007..011, S2D-032). Genesis inputs must be frozen before final ASERT parameters and final production chain parameters.
3. Owner approval of fee, relay and mempool policy (S2D-033).
4. Production chain-type scaffolding (Phase P1) and final production chain parameters integration (Phase P4), with independent review gates E2/E3 cleared before freeze or merge.
5. Production-chain functional, mining, wallet, RPC, reorg and multi-node tests (Phase P5).
6. Independent security review, disclosure channel, incident response and release integrity process (S2D-027, S2D-028, Phase P6).
7. Final owner launch authorization (S2D-030).

**Recommended implementation sequence:** P0 decisions and input design freeze → P1 chain-type scaffolding → P2 genesis generation, E3 review and freeze → P3 difficulty implementation, E2 review and merge/freeze → P4 final production chain parameters integration → P5 mining/wallet/RPC/kernel integration and functional tests → P6 independent security review, disclosure and private/public rehearsal → P7 release/launch. Do not combine phases. Stop on any need to edit outside an authorized scope.

**Deliverable status:**

| Item | Value |
|---|---|
| New document path | `fairbit-docs/PHASE_STAGE2_PRODUCTION_FEASIBILITY_AND_AUTHORIZATION_PACKAGE.md` |
| New files created | Exactly one (this report); no existing repository file modified |
| No production source/test/CMake changes | Confirmed |
| No commits/staging/branch/HEAD changes | Confirmed |
| Stage 2 implementation | **NOT AUTHORIZED** |
| Production implementation / production readiness | **NOT AUTHORIZED / NOT ESTABLISHED** |

**STOP — wait for explicit owner review and approval before any production implementation.**
