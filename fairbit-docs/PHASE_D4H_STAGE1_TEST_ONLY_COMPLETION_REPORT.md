# FAIRBIT — PHASE D.4H STAGE 1 TEST-ONLY COMPLETION REPORT

Date: 2026-12-22
Phase: D.4H — Stage 1 (test-only implementation)
Mode: Authorized test-only implementation, build, test execution and documentation
Authorization basis: Owner authorization for Phase D.4H Stage 1, D.4H.3 clarification report, D.4H.2 authorization package, and owner decision for the D.4H Stage 1 preflight discrepancy
Authorized source/test file: `src/test/monetary_tests.cpp` (untracked)
Completion report path: `fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md`
Repository: `/home/fairbitdev/projects/fairbit`
Branch: `fairbit`
HEAD: `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
Status: **STAGE 1 TEST-ONLY IMPLEMENTATION COMPLETE — GATE G1 PASSED FOR STAGE 1 SCOPE — STAGE 2 NOT AUTHORIZED — PRODUCTION IMPLEMENTATION NOT AUTHORIZED**

---

## 1. Executive Summary

Stage 1 test-only implementation is complete for the authorized scope. Only the
existing untracked file `src/test/monetary_tests.cpp` was modified. The eight
authorized test cases were added to the existing `monetary_tests` suite.

Main results:

1. The preflight discrepancy was reviewed by the owner. The unexpected
   pre-existing untracked file
   `fairbit-docs/PHASE_D4H3_STAGE1_AUTHORIZATION_CLARIFICATION_REPORT.md.save`
   was preserved byte-for-byte and included in the new Stage 1 baseline.
2. A complete baseline was captured outside the repository at
   `/tmp/fairbit_stage1_baseline_20261222_01` before any source edit. It
   contains:
   - 3,021 tracked file SHA-256 hashes;
   - 71 untracked file SHA-256 hashes, including the `.save` file;
   - branch, HEAD, remotes, status, staged and unstaged diffs;
   - target file hash, root file `5`, build binary state and CMake settings.
3. Only `src/test/monetary_tests.cpp` was changed:
   - before: 624 lines, 29,169 bytes, sha256
     `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37`;
   - after: 1,085 lines, 55,264 bytes, sha256
     `38f3a47c72d011ce13bea720e4d7f02a3f1165d51814cc43cfb65e12aeef32e6`.
4. Production-prefixed constants and helpers were added, and exactly these
   eight test cases were added:
   - `production_fairbit_rules_and_range`
   - `production_fairbit_subsidy_vectors`
   - `production_fairbit_transaction_boundaries`
   - `production_fairbit_get_value_out_boundaries`
   - `production_fairbit_input_and_fee_boundaries`
   - `production_fairbit_parsing_and_signing_limits`
   - `bitcoin_monetary_regression_preserved`
   - `fairbit_provisional_profile_preserved`
5. The ten existing monetary test cases were not changed. Reconstructing the
   pre-edit file from the final file by removing only the inserted helpers and
   eight new tests yields the exact baseline hash
   `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37`
   (624 lines, 29,169 bytes).
6. The existing build configuration was used without reconfiguration:
   `cmake --build build --target test_bitcoin -j12`.
   - Build attempt 1: exit 0; compiled and linked.
   - Build attempt 2: exit 0; after changing the new signing test to the
     `BasicTestingSetup` fixture.
   - Build attempt 3: exit 0; after removing an invalid negative-coin
     `SignTransaction` assertion from the new test. Final binary:
     `build/bin/test_bitcoin`, 650,424,848 bytes, sha256
     `5ea6133e1a9426c16669942d7d203ae18d0c659fcde8d4e6c4976c639e5f6cca`.
7. Test results on the final binary:
   - `monetary_tests`: 18 discovered, 18 passed, 0 failed, 0 selected skipped.
     Direct Boost.Test selected-suite result 18/18 passed; CTest 1/1 passed,
     exit 0.
   - `fairbit_tests`: 5 discovered, 5 passed, 0 failed. Direct Boost.Test
     5/5 passed; CTest 1/1 passed, exit 0.
   - `amount_tests`: 4/4 passed, CTest 1/1 passed, exit 0.
   - `compress_tests`: 6/6 passed, CTest 1/1 passed, exit 0.
   - `transaction_tests`: 16/16 passed, CTest 1/1 passed, exit 0.
   - `validation_tests`: 5/5 passed, CTest 1/1 passed, exit 0.
8. Two intermediate test bugs were found in the new parsing/signing test and
   corrected inside the authorized test file. They were test-setup issues, not
   production defects:
   - First failure: memory access violation at `key.Set(...)` because the new
     test needed the ECC test fixture. Fixed with
     `BOOST_FIXTURE_TEST_CASE(production_fairbit_parsing_and_signing_limits, BasicTestingSetup)`.
   - Second failure: a `Coin` with value `-1` is treated as a null/spent coin
     before `SignTransaction` reaches its monetary-range check. The invalid
     negative-coin `SignTransaction` sub-check was removed; negative signing
     remains covered by `MutableTransactionSignatureCreator`.
   - Final rerun passed.
9. Repository preservation:
   - all 3,021 pre-existing tracked file hashes match the baseline;
   - all pre-existing untracked file hashes except the authorized target match
     the baseline, including the `.save` file;
   - branch, HEAD, remotes, staged state, tracked diffstat, `git diff --check`,
     root file `5`, and target untracked status are preserved;
   - build artifacts under `build/` were inventoried separately;
   - the only new repository file is this completion report.
10. Gate G1 is **PASSED** for Stage 1 test-only acceptance on the evidence in
    this report. Honest limitation: the production tests use synthetic
    `Consensus::MonetaryRules` and synthetic `Consensus::Params`; they do **not**
    prove that a production Fairbit chain exists, that production chain wiring
    is complete, or that production consensus activation is ready.
11. Stage 2, production implementation, production chain identity, genesis,
    activation, difficulty, production readiness and launch remain **NOT
    AUTHORIZED**.

No production source, chain parameters, chain type, consensus rules, CMake
configuration, build configuration, historical report or other existing file
was modified. Nothing was staged, committed, pushed, reset, cleaned, stashed,
restored, checked out or switched.

---

## 2. Authorization and Scope

### 2.1 Authorization sources

| Source | Role |
|---|---|
| `fairbit-docs/PHASE_D4H3_STAGE1_AUTHORIZATION_CLARIFICATION_REPORT.md` | Controlling Stage 1 authorization clarification, preservation method, acceptance criteria and reporting requirements |
| `fairbit-docs/PHASE_D4H2_STAGE1_TEST_ONLY_AUTHORIZATION_PACKAGE.md` | Stage 1 test inventory, helper scope, Gate G1 and validation procedure |
| Owner message `OWNER AUTHORIZATION — PHASE D.4H STAGE 1` | Explicit Stage 1 test-only authorization and prohibitions |
| Owner message `OWNER DECISION — D.4H STAGE 1 PREFLIGHT DISCREPANCY` | Explicit decision to preserve and include the `.save` file in the new Stage 1 baseline and proceed |
| `fairbit-docs/PHASE_D4F_CONSOLIDATED_OWNER_MONETARY_APPROVAL_AND_IMPLEMENTATION_READINESS_AUDIT.md` | Controlling approved production monetary specification (supporting history: D.4B, D.4D, D.4E) |

### 2.2 Authorized scope

- Modify only `src/test/monetary_tests.cpp`, which must remain untracked (`??`).
- Add exactly the eight listed test cases to the existing `monetary_tests` suite.
- Add only local constants and helpers strictly required by those tests, with
  production-prefixed names for production expectations.
- Do not alter the ten existing monetary test cases.
- Build only the existing `test_bitcoin` target with the existing build
  configuration.
- Run the eight new tests, ten existing monetary tests, complete monetary suite
  (18 cases), `fairbit_tests` (5 cases), and the mandatory regression suites
  `amount_tests`, `compress_tests`, `transaction_tests`, `validation_tests`.
- Create exactly one completion report at
  `fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md`.
- Capture a complete baseline outside the repository before edits and prove
  preservation with before/after SHA-256 hashes.

### 2.3 Approved monetary expectations used

| Item | Approved production value | Provisional test-network value (separate, preserved) |
|---|---:|---:|
| Initial subsidy | 100 FBT = 10,000,000,000 satoshis | 500 FBT = 50,000,000,000 satoshis |
| Halving interval | 1,050,000 blocks | 210,000 blocks |
| Target block spacing | 60 seconds (specification only; no production chain parameter exists) | 600 seconds (`nPowTargetSpacing = 600`) |
| Maximum supply | 210,000,000 FBT = 21,000,000,000,000,000 satoshis | 210,000,000 FBT = 21,000,000,000,000,000 satoshis |
| Height convention | Interpretation A: `height <= 0` gives 0; `height >= 1` gives `era = (height - 1) / 1,050,000`; subsidy = `10,000,000,000 >> era` | Same Interpretation A path with 210,000 interval |
| Nonzero eras | 34 (eras 0 through 33) | 36 (eras 0 through 35) |
| Last nonzero height | 35,700,000 | 7,560,000 |
| First zero height | 35,700,001 | 7,560,001 |
| Total scheduled issuance | 20,999,999,988,450,000 satoshis | 20,999,999,996,850,000 satoshis |
| Residual below maximum | 11,550,000 satoshis | 3,150,000 satoshis |

Global Bitcoin `MAX_MONEY` = 2,100,000,000,000,000 satoshis and global
`MoneyRange` remain unchanged. Fairbit's larger maximum is carried only by
chain-specific `Consensus::MonetaryRules` / `Consensus::Params` values.

### 2.4 Prohibited actions (not performed)

- No production source changes: no changes to `src/kernel/chainparams.cpp`,
  `src/consensus/monetary.h`, `src/consensus/amount.h`,
  `src/util/chaintype.h`, `src/consensus/params.h`, transaction/validation
  production code, or any other production file.
- No changes to global `MAX_MONEY` or global `MoneyRange`.
- No changes to `src/test/fairbit_tests.cpp`, the ten existing monetary tests,
  CMake files, build configuration, provisional network parameters, historical
  reports, or unrelated documentation.
- No production `ChainType::FAIRBIT` or production network identity added.
- No `git add`, `commit`, `push`, `reset`, `clean`, `restore`, `stash`,
  checkout, branch switch, deletion or rename of user files.
- No Stage 2 work.

### 2.5 Preflight discrepancy decision

The initial preflight found one unexpected untracked file relative to the
historical D.4H.3 post-report count of 67/70 (porcelain/`-uall`):

- `fairbit-docs/PHASE_D4H3_STAGE1_AUTHORIZATION_CLARIFICATION_REPORT.md.save`
- size: 60,879 bytes;
- mtime: `2026-12-21 05:03:04.343431423 +0100`;
- sha256: `e27ba5ac56d5fa06f22b9dbe88905679c775674956c5f8749325c1d2509ce74c`;
- content differs from the D.4H.3 report only by a leading `x` on line 1.

Work was stopped before any modification and the discrepancy was reported. The
owner then explicitly authorized proceeding with the file preserved unchanged
and included in the new baseline. The file was not deleted, renamed, moved,
overwritten, staged, or modified.

---

## 3. Pre-implementation Repository Baseline

The baseline was captured in WSL Ubuntu-24.04 from
`/home/fairbitdev/projects/fairbit` into the directory outside the repository:

`/tmp/fairbit_stage1_baseline_20261222_01`

### 3.1 Repository identity and Git state before edits

| Item | Observed pre-implementation value |
|---|---|
| Repository root | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| `origin` fetch/push | `https://github.com/mindweaverraw/fairbit.git` |
| `upstream` fetch/push | `https://github.com/bitcoin/bitcoin.git` |
| Modified tracked files | 82 |
| Staged files | 0 (`git diff --cached --stat` empty) |
| Tracked diff stat | `82 files changed, 678 insertions(+), 189 deletions(-)` |
| `git diff --check` | exit 0, no output |
| Untracked porcelain entries (`git status --short`) | 68 |
| Untracked paths with `-uall` | 71 |
| Tracked files hashed | 3,021 |
| Untracked files hashed | 71 |
| Root-level file `5` | 0 bytes, mtime 1797513982, sha256 `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` |
| Completion report path before creation | absent |
| D.4H.1 report | present, untracked, 84,058 bytes |
| D.4H.2 report | present, untracked, 82,650 bytes |
| D.4H.3 report | present, untracked, 60,878 bytes, mtime 2026-12-19 14:56:57 |
| `.save` file | present, untracked, 60,879 bytes, mtime 2026-12-21 05:03:04, sha256 `e27ba5ac56d5fa06f22b9dbe88905679c775674956c5f8749325c1d2509ce74c` |

The untracked count difference from the historical 67/70 baseline is exactly
the `.save` file now authorized as pre-existing user work. All other counts and
identities match the D.4H.3 baseline.

### 3.2 Target file baseline

| Property | Value |
|---|---|
| Path | `src/test/monetary_tests.cpp` |
| Git status | `?? src/test/monetary_tests.cpp` (untracked) |
| Index membership (`git ls-files -- src/test/monetary_tests.cpp`) | empty (0 lines) |
| Lines | 624 |
| Size | 29,169 bytes |
| mtime | 2026-12-17 14:07:40.436172133 +0100 |
| sha256 | `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37` |
| Existing suite | `BOOST_AUTO_TEST_SUITE(monetary_tests)` |
| Existing cases | 10 (8 `BOOST_AUTO_TEST_CASE` + 2 `BOOST_FIXTURE_TEST_CASE`) |

### 3.3 Build configuration and binary baseline

| Property | Observed value |
|---|---|
| Build directory | `/home/fairbitdev/projects/fairbit/build` |
| CMake generator | `Unix Makefiles` |
| `CMAKE_BUILD_TYPE` | `RelWithDebInfo` |
| `CMAKE_CXX_COMPILER` | `/usr/bin/c++` |
| `BUILD_TESTS` | `ON` |
| `BUILD_GUI` | `OFF` |
| `ENABLE_IPC` | `OFF` |
| `BUILD_FUZZ_BINARY` | `OFF` |
| `BUILD_BENCH` | `OFF` |
| Baseline `build/bin/test_bitcoin` | 649,193,288 bytes, mtime 2026-12-18 09:11:50.739658629 +0100, sha256 `39b90e9e569926fe862e81c894d856cfc588f18921bed020ebd14cf25f3c2dc7` |
| CTest total entries (`ctest --test-dir build -N`) | 160 |
| Baseline `--list_content` `monetary_tests` cases | 10 |
| Baseline `--list_content` `fairbit_tests` cases | 5 |

### 3.4 Baseline artifacts captured

The following files were written under
`/tmp/fairbit_stage1_baseline_20261222_01` before implementation:

- `status_short.txt`, `status_porcelain_uall.txt`
- `branch.txt`, `head.txt`, `remotes.txt`
- `staged_stat.txt`, `staged.diff`, `diff_stat.txt`, `diff.diff`, `diff_check.txt`
- `tracked_hashes.txt` (3,021 lines)
- `untracked_hashes.txt` (71 lines)
- `target_status.txt`, `target_index.txt`, `target_hash.txt`
- `file5_stat.txt`, `file5_hash.txt`
- `save_hash.txt`, `save_stat.txt`
- `test_bitcoin_hash.txt`, `test_bitcoin_stat.txt`, `cmake_settings.txt`
- `completion_report_state.txt` (`ABSENT`)
- `list_content_stdout.txt`, `list_content_stderr.txt` (baseline enumeration)

---

## 4. Preservation Procedure

1. Before any edit, the repository identity, working tree, staged state, diffs,
   tracked file hashes, untracked file hashes, target hash, root file `5`,
   `.save` hash, build configuration and build binary state were captured outside
   the repository under `/tmp/fairbit_stage1_baseline_20261222_01`.
2. The `.save` file was explicitly included in the untracked hash inventory.
3. Only `src/test/monetary_tests.cpp` was edited. Edits were limited to:
   - production constants and helpers inserted after the existing
     `ValueFromString` helper;
   - eight test cases inserted before `BOOST_AUTO_TEST_SUITE_END()`;
   - a fixture declaration change on the new parsing/signing test;
   - removal of one invalid negative-coin `SignTransaction` assertion from that
     new test.
4. No existing test case body, include, helper, or suite declaration was changed.
5. After implementation and test execution, before creating this report:
   - recomputed all tracked file hashes and compared against baseline
     `tracked_hashes.txt`;
   - recomputed all untracked file hashes, removed the authorized target line,
     and compared against baseline `untracked_hashes.txt` with the target line
     removed;
   - verified `.save` hash, size and mtime;
   - verified root file `5`, branch, HEAD, remotes, staged state and diffstat;
   - verified the target remains untracked (`??`);
   - inventoried build files changed under `build/` separately from source
     changes.
6. Reconstructed the pre-edit source by deleting only the inserted helper block
   and eight test cases from the final file. The reconstructed file matches the
   baseline size, line count and SHA-256 exactly.
7. No cleanup, reset, restore, stash, staging, commit or push was performed. No
   pre-existing file was deleted or overwritten. No discrepancy was repaired
   automatically.

---

## 5. Exact Source Changes

### 5.1 Only modified source/test file

| Property | Before | After |
|---|---|---|
| Path | `src/test/monetary_tests.cpp` | `src/test/monetary_tests.cpp` |
| Git status | `??` untracked | `??` untracked |
| Lines | 624 | 1,085 |
| Size | 29,169 bytes | 55,264 bytes |
| sha256 | `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37` | `38f3a47c72d011ce13bea720e4d7f02a3f1165d51814cc43cfb65e12aeef32e6` |
| Added lines | — | 461 lines inserted; existing content preserved |
| Existing ten test cases | present | unchanged |

### 5.2 Added local constants and helpers

Inserted in the existing anonymous namespace after `ValueFromString`:

- `PRODUCTION_FAIRBIT_MAX_MONEY = 210'000'000 * COIN = 21'000'000'000'000'000`
- `PRODUCTION_FAIRBIT_INITIAL_SUBSIDY = 100 * COIN = 10'000'000'000`
- `PRODUCTION_FAIRBIT_HALVING_INTERVAL = 1'050'000`
- `PRODUCTION_FAIRBIT_TOTAL_ISSUANCE = 20'999'999'988'450'000`
- `PRODUCTION_FAIRBIT_ROUNDING_RESIDUAL = 11'550'000`
- Compile-time `static_assert` checks for the four key production values and
  residual relationship.
- `ProductionFairbitRules()` returning a synthetic `Consensus::MonetaryRules`
  with the production values and `SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS`.
- `ProductionFairbitParams()` returning a synthetic `Consensus::Params` with
  `nSubsidyHalvingInterval`, `nMaxMoney`, `nInitialSubsidy` and
  `subsidy_schedule` set to the production values.

These helpers are local to the test file and do not create or select a
production chain.

### 5.3 Added test cases

Exactly eight test cases were added before `BOOST_AUTO_TEST_SUITE_END()`:

1. `production_fairbit_rules_and_range` (`BOOST_AUTO_TEST_CASE`)
2. `production_fairbit_subsidy_vectors` (`BOOST_AUTO_TEST_CASE`)
3. `production_fairbit_transaction_boundaries` (`BOOST_AUTO_TEST_CASE`)
4. `production_fairbit_get_value_out_boundaries` (`BOOST_AUTO_TEST_CASE`)
5. `production_fairbit_input_and_fee_boundaries` (`BOOST_AUTO_TEST_CASE`)
6. `production_fairbit_parsing_and_signing_limits`
   (`BOOST_FIXTURE_TEST_CASE`, fixture `BasicTestingSetup`)
7. `bitcoin_monetary_regression_preserved` (`BOOST_AUTO_TEST_CASE`)
8. `fairbit_provisional_profile_preserved` (`BOOST_AUTO_TEST_CASE`)

### 5.4 Test-code corrections during Stage 1

Two corrections were made to the newly added test 6 only, inside the authorized
file:

1. Changed the test declaration from `BOOST_AUTO_TEST_CASE` to
   `BOOST_FIXTURE_TEST_CASE(..., BasicTestingSetup)` because `CKey::Set` and
   signing need the ECC test fixture. Without the fixture, the test aborted with
   a memory access violation at `key.Set(...)`.
2. Removed the `SignTransaction` negative-coin sub-check because a `Coin` whose
   output value is `-1` is represented as null and `Coin::IsSpent()` returns
   true, so `SignTransaction` reports `Input not found or already spent` before
   the monetary-range check. Negative signing remains covered by
   `MutableTransactionSignatureCreator` in the same test; parsing negative
   checks and over-limit `SignTransaction` checks remain present.

Both corrections were test-only and inside the authorized target. No production
file was changed. Final test 6 passes.

### 5.5 Existing ten test cases unchanged

The eight new tests were inserted after the existing test
`signing_chain_monetary_limits` and before `BOOST_AUTO_TEST_SUITE_END()`. The
production helpers were inserted after the existing `ValueFromString` helper.
No existing test body was edited.

Evidence: a Python reconstruction that removes only the inserted production
helper block and the eight new test cases produces:

- lines: 624
- bytes: 29,169
- sha256: `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37`
- baseline sha256:
  `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37`

This matches the baseline byte-for-byte.

### 5.6 Protected and prohibited files

No changes were made to any protected production file or to any of:

- `src/kernel/chainparams.cpp`
- `src/consensus/monetary.h`
- `src/consensus/amount.h`
- `src/consensus/params.h`
- `src/consensus/tx_check.*`, `src/consensus/tx_verify.*`
- `src/primitives/transaction.*`, `src/validation.*`
- `src/util/chaintype.h`, `src/util/chaintype.cpp`
- `src/test/fairbit_tests.cpp`
- `src/test/CMakeLists.txt`
- CMake files / `build/CMakeCache.txt`
- Historical reports in `fairbit-docs/` (including D.4H.1, D.4H.2, D.4H.3 and
  the `.save` file)
- Root file `5`

---

## 6. All Eight New Test Descriptions

All production-rule tests (1–7) use synthetic production expectations and
explicitly state that they do not create or select a production chain. Test 8
uses the real existing provisional chain parameters and keeps them separate
from production expectations.

### 6.1 `production_fairbit_rules_and_range`

Tests the synthetic production `Consensus::MonetaryRules` object:

- `max_money == 21,000,000,000,000,000` satoshis;
- `initial_subsidy == 10,000,000,000` satoshis (100 FBT);
- `halving_interval == 1,050,000`;
- schedule is `SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS`;
- `IsValid()` is true;
- `MoneyRange` accepts `0`, `1`, Bitcoin `MAX_MONEY`, `MAX_MONEY + 1`, and
  `PRODUCTION_FAIRBIT_MAX_MONEY`; rejects `PRODUCTION_FAIRBIT_MAX_MONEY + 1`
  and `-1`;
- synthetic `Consensus::Params::GetMonetaryRules()` agrees with the production
  rules;
- global Bitcoin `MAX_MONEY` equals `21,000,000 * COIN` and
  `2,100,000,000,000,000`; global `MoneyRange` accepts `MAX_MONEY` and rejects
  `MAX_MONEY + 1` and `-1`.

Result: PASS.

### 6.2 `production_fairbit_subsidy_vectors`

Tests the approved production schedule with `Consensus::MonetaryRules::GetSubsidy`
and `GetBlockSubsidy` using synthetic production params:

- heights `-1`, `INT_MIN`, `0` give 0;
- heights `1`, `1,049,999`, `1,050,000` give 10,000,000,000 satoshis (100 FBT);
- heights `1,050,001`, `2,100,000` give 5,000,000,000 satoshis (50 FBT);
- height `2,100,001` gives 2,500,000,000 satoshis (25 FBT);
- heights `34,650,001` and `35,700,000` give 1 satoshi;
- heights `35,700,001` and `INT_MAX` give 0;
- independent precomputed 34-entry era vector matches every era endpoint;
- `GetBlockSubsidy` agrees with `GetSubsidy` at boundaries and all era
  endpoints;
- `34 * 1,050,000 == 35,700,000`;
- total scheduled issuance equals `20,999,999,988,450,000` satoshis;
- residual equals `11,550,000` satoshis;
- total is less than or equal to the production maximum.

Result: PASS.

### 6.3 `production_fairbit_transaction_boundaries`

Tests `CheckTransaction(tx, state, money)` with production and Bitcoin rules:

- zero-satoshi and 1-satoshi outputs accepted under production rules;
- exact production maximum accepted; production max + 1 rejected with
  `bad-txns-vout-toolarge`;
- split outputs summing to production max accepted;
- split outputs summing to production max + 1 rejected with
  `bad-txns-txouttotal-toolarge`;
- three production-max outputs rejected with `bad-txns-txouttotal-toolarge`
  (pre-add aggregate guard);
- negative output rejected with `bad-txns-vout-negative`;
- Bitcoin rules reject production-max and `MAX_MONEY + 1` amounts with
  `bad-txns-vout-toolarge`; production rules accept `MAX_MONEY + 1`.

Result: PASS.

### 6.4 `production_fairbit_get_value_out_boundaries`

Tests `CTransaction::GetValueOut(limit)` with explicit production and Bitcoin
limits:

- exact totals `0`, `1`, `MAX_MONEY + 1`, production max − 1, production max,
  and split outputs summing to production max return exact totals;
- production max with limit production max − 1 throws
  `std::runtime_error("GetValueOut: value out of range")`;
- production max + 1, split max + 1, three production-max outputs, and negative
  output throw the same exception;
- `MAX_MONEY + 1` throws with Bitcoin limit and returns `MAX_MONEY + 1` with
  production limit.

Result: PASS.

### 6.5 `production_fairbit_input_and_fee_boundaries`

Tests `Consensus::CheckTxInputs` with production and Bitcoin rules using fresh
`CCoinsViewCache` instances:

- 1-satoshi input with zero output accepted, fee 1;
- production-max input with zero output accepted, fee = production max;
- production-max input with production-max output accepted, fee 0;
- production max + 1 input rejected with `bad-txns-inputvalues-outofrange`;
- input below output rejected with `bad-txns-in-belowout`;
- `MAX_MONEY + 1` input accepted under production rules and rejected under
  Bitcoin rules with `bad-txns-inputvalues-outofrange`;
- production-max input rejected under Bitcoin rules with
  `bad-txns-inputvalues-outofrange`;
- 500 production-max inputs with zero output rejected with
  `bad-txns-inputvalues-outofrange` by the pre-addition aggregate guard.

Comment in the test records the contract that `CheckTxInputs` assumes output
checks already ran and that all outputs used are within range.

Result: PASS.

### 6.6 `production_fairbit_parsing_and_signing_limits`

Fixture: `BasicTestingSetup`.

Tests parsing and signing APIs with explicit production limits and unchanged
Bitcoin defaults:

- chain-aware `ParseMoney` accepts up to production max, accepts above-Bitcoin
  `22,000,000 FBT`, rejects production max + 1, negative, sub-satoshi, overflow
  and exponent forms;
- single-argument `ParseMoney` and explicit Bitcoin `ParseMoney` reject amounts
  above Bitcoin `MAX_MONEY` and accept Bitcoin max;
- chain-aware `AmountFromValue` accepts production max and above-Bitcoin
  amounts, rejects production max + 1 and negative;
- default one-argument `AmountFromValue` accepts Bitcoin max and rejects above
  Bitcoin max;
- chain-aware `ParseFeeRate` accepts a small valid rate and rejects negative,
  above production max and the 1 FBT/kvB fee-rate cap; default `ParseFeeRate`
  retains Bitcoin behavior;
- default `MutableTransactionSignatureCreator` accepts Bitcoin max and rejects
  Bitcoin max + 1;
- production-limit creator accepts `MAX_MONEY + 1` and production max, rejects
  production max + 1 and `-1`;
- default `SignTransaction` accepts Bitcoin max and rejects `MAX_MONEY + 1`
  with `Input amount out of range`;
- production-limit `SignTransaction` accepts `MAX_MONEY + 1` and rejects
  production max + 1 with `Input amount out of range`.

Result: PASS after the two test-only corrections described in Section 5.4.
Initial attempts: FAIL; final rerun: PASS.

### 6.7 `bitcoin_monetary_regression_preserved`

Tests unchanged Bitcoin monetary behavior:

- `MAX_MONEY == 2,100,000,000,000,000 == 21,000,000 * COIN`;
- global `MoneyRange` accepts `0` and `MAX_MONEY`, rejects `MAX_MONEY + 1` and
  `-1`;
- `BitcoinMonetaryRules` has `max_money == MAX_MONEY`, initial subsidy
  `50 * COIN`, interval `210,000`, schedule `BITCOIN_HALVING`, and is valid;
- default `Consensus::Params` `GetMonetaryRules()` agrees;
- `GetBlockSubsidy` at heights `0`, `210,000`, `6,930,000` gives `50 * COIN`,
  `25 * COIN`, `0`;
- Bitcoin rules reject `MAX_MONEY + 1` with `bad-txns-vout-toolarge` and accept
  exactly `MAX_MONEY`.

Result: PASS.

### 6.8 `fairbit_provisional_profile_preserved`

Tests the real existing provisional chains created by
`CreateChainParams` for `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST`:

- chain type is `FAIRBIT_TESTNET` / `FAIRBIT_REGTEST`;
- `nMaxMoney == 210,000,000 * COIN`;
- `nInitialSubsidy == 500 * COIN == 50,000,000,000`;
- `nSubsidyHalvingInterval == 210,000`;
- schedule is `FAIRBIT_ELIGIBLE_BLOCKS`;
- rules object is valid and matches provisional values;
- `nPowTargetSpacing == 600`;
- subsidy at heights `0`, `1`, `210,000`, `210,001`, `7,560,000`,
  `7,560,001` gives `0`, 500 FBT, 500 FBT, 250 FBT, 1 satoshi, 0;
- provisional initial subsidy, interval and spacing are checked as distinct
  from the production expectations;
- `ChainTypeToString` for both provisional types remains
  `fairbit-testnet` / `fairbit-regtest`;
- `ChainTypeFromString` returns no value for `fairbit`, `fairbit-main` and
  `fairbit-mainnet` (no production Fairbit chain type/name added).

Result: PASS.

---

## 7. Existing Test Preservation Evidence

The ten pre-existing `monetary_tests` cases were not edited:

1. `monetary_rules_defaults_and_validity`
2. `bitcoin_subsidy_preserved`
3. `fairbit_subsidy_vectors`
4. `fairbit_monetary_parsing_and_compression_boundaries`
5. `chain_aware_fee_argument_parsing`
6. `cross_chain_transaction_checks`
7. `get_value_out_explicit_limits`
8. `cross_chain_check_tx_inputs`
9. `connect_block_accumulated_fee_overflow`
10. `signing_chain_monetary_limits`

Preservation evidence:

- `src/test/monetary_tests.cpp` baseline: 624 lines, 29,169 bytes, sha256
  `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37`.
- Reconstructed original by removing only the inserted helper block and eight
  new tests: 624 lines, 29,169 bytes, sha256
  `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37`.
- Exact hash match proves existing test content is unchanged.
- All ten existing tests were run individually with
  `--log_level=test_suite`: all PASS, exit 0. Logs are under
  `/tmp/fairbit_stage1_baseline_20261222_01/ind_<case>.log`.
- All ten also passed in the final complete `monetary_tests` run on the final
  binary (18/18 selected cases passed).

No existing test was removed, renamed, skipped, weakened or changed.

---

## 8. Build Command and Result

### 8.1 Build command

Working directory: `/home/fairbitdev/projects/fairbit`

```bash
cmake --build build --target test_bitcoin -j12
```

Existing configuration was not reconfigured. Generator: `Unix Makefiles`.
Compiler: `/usr/bin/c++`. Build type: `RelWithDebInfo`.

### 8.2 Build attempts and results

| Attempt | Reason | Command | Exit code | Log |
|---|---|---|---:|---|
| 1 | Initial implementation of helpers and eight tests | `cmake --build build --target test_bitcoin -j12` | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/build.log` |
| 2 | After changing new parsing/signing test to `BasicTestingSetup` fixture | `cmake --build build --target test_bitcoin -j12` | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/build2.log` |
| 3 | After removing invalid negative-coin `SignTransaction` assertion from new test | `cmake --build build --target test_bitcoin -j12` | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/build3.log` |

Relevant build output from attempt 3:

```text
[ 47%] Built target bitcoin_common
[ 67%] Built target bitcoin_node
[ 67%] Building CXX object src/test/CMakeFiles/test_bitcoin.dir/monetary_tests.cpp.o
[ 67%] Linking CXX executable ../../bin/test_bitcoin
[100%] Built target test_bitcoin
```

No compiler or linker errors occurred. Build success is compilation/link
evidence only; it is not evidence that tests passed. Test outcomes are in
Sections 10–13.

### 8.3 Binary before and after build

| Property | Baseline | Final build |
|---|---|---|
| Path | `build/bin/test_bitcoin` | `build/bin/test_bitcoin` |
| Size | 649,193,288 bytes | 650,424,848 bytes |
| mtime | 2026-12-18 09:11:50.739658629 +0100 | 2026-12-22 05:52:23.834325465 +0100 |
| sha256 | `39b90e9e569926fe862e81c894d856cfc588f18921bed020ebd14cf25f3c2dc7` | `5ea6133e1a9426c16669942d7d203ae18d0c659fcde8d4e6c4976c639e5f6cca` |

---

## 9. Test Enumeration Evidence

### 9.1 Commands

Working directory: `/home/fairbitdev/projects/fairbit`

Before implementation using the baseline binary:

```bash
build/bin/test_bitcoin --list_content
```

After implementation using the final binary:

```bash
build/bin/test_bitcoin --list_content
```

Logs:

- baseline: `/tmp/fairbit_stage1_baseline_20261222_01/list_content_stderr.txt`
- after: `/tmp/fairbit_stage1_baseline_20261222_01/list_content_after_stderr.txt`

### 9.2 Enumeration result

| Suite | Before | After |
|---|---:|---:|
| `monetary_tests` cases | 10 | 18 |
| `fairbit_tests` cases | 5 | 5 |

Final `monetary_tests` enumeration:

```text
monetary_tests*
    monetary_rules_defaults_and_validity*
    bitcoin_subsidy_preserved*
    fairbit_subsidy_vectors*
    fairbit_monetary_parsing_and_compression_boundaries*
    chain_aware_fee_argument_parsing*
    cross_chain_transaction_checks*
    get_value_out_explicit_limits*
    cross_chain_check_tx_inputs*
    connect_block_accumulated_fee_overflow*
    signing_chain_monetary_limits*
    production_fairbit_rules_and_range*
    production_fairbit_subsidy_vectors*
    production_fairbit_transaction_boundaries*
    production_fairbit_get_value_out_boundaries*
    production_fairbit_input_and_fee_boundaries*
    production_fairbit_parsing_and_signing_limits*
    bitcoin_monetary_regression_preserved*
    fairbit_provisional_profile_preserved*
```

`fairbit_tests` enumeration remains 5 cases:

```text
fairbit_tests*
    fairbit_chain_selection_args*
    fairbit_network_identity*
    fairbit_monetary_schedule_and_supply*
    fairbit_transaction_and_input_limits*
    fairbit_address_and_wif_separation*
```

Registration is unchanged (`src/test/CMakeLists.txt` was not modified). CTest
inventory remains 160 entries (`ctest --test-dir build -N`). All 18 monetary
cases and 5 Fairbit cases are registered under the existing `monetary_tests` and
`fairbit_tests` CTest entries. Enumeration proves registration only, not test
pass.

---

## 10. Individual Test Results

Working directory: `/home/fairbitdev/projects/fairbit`

Individual command pattern:

```bash
build/bin/test_bitcoin --run_test=monetary_tests/<case> --log_level=test_suite
```

### 10.1 Eight new tests (final binary)

| Test case | Final result | Exit code | Final log |
|---|---|---:|---|
| `production_fairbit_rules_and_range` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/final_production_fairbit_rules_and_range.log` |
| `production_fairbit_subsidy_vectors` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/final_production_fairbit_subsidy_vectors.log` |
| `production_fairbit_transaction_boundaries` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/final_production_fairbit_transaction_boundaries.log` |
| `production_fairbit_get_value_out_boundaries` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/final_production_fairbit_get_value_out_boundaries.log` |
| `production_fairbit_input_and_fee_boundaries` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/final_production_fairbit_input_and_fee_boundaries.log` |
| `production_fairbit_parsing_and_signing_limits` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/final_production_fairbit_parsing_and_signing_limits.log` |
| `bitcoin_monetary_regression_preserved` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/final_bitcoin_monetary_regression_preserved.log` |
| `fairbit_provisional_profile_preserved` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/final_fairbit_provisional_profile_preserved.log` |

Each final log ends with `*** No errors detected`.

### 10.2 Ten existing monetary tests

| Test case | Result | Exit code | Log |
|---|---|---:|---|
| `monetary_rules_defaults_and_validity` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/ind_monetary_rules_defaults_and_validity.log` |
| `bitcoin_subsidy_preserved` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/ind_bitcoin_subsidy_preserved.log` |
| `fairbit_subsidy_vectors` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/ind_fairbit_subsidy_vectors.log` |
| `fairbit_monetary_parsing_and_compression_boundaries` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/ind_fairbit_monetary_parsing_and_compression_boundaries.log` |
| `chain_aware_fee_argument_parsing` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/ind_chain_aware_fee_argument_parsing.log` |
| `cross_chain_transaction_checks` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/ind_cross_chain_transaction_checks.log` |
| `get_value_out_explicit_limits` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/ind_get_value_out_explicit_limits.log` |
| `cross_chain_check_tx_inputs` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/ind_cross_chain_check_tx_inputs.log` |
| `connect_block_accumulated_fee_overflow` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/ind_connect_block_accumulated_fee_overflow.log` |
| `signing_chain_monetary_limits` | PASS | 0 | `/tmp/fairbit_stage1_baseline_20261222_01/ind_signing_chain_monetary_limits.log` |

The ten existing individual runs were executed on the build-attempt-1 binary;
they also all passed in the final complete `monetary_tests` run on the
build-attempt-3 binary. Existing test code was never changed.

### 10.3 Recorded intermediate failures and resolution for new test 6

Intermediate failures are recorded as FAIL, not hidden:

1. **Attempt 1 — FAIL.** Individual run of
   `production_fairbit_parsing_and_signing_limits` aborted with:

   ```text
   ./test/monetary_tests.cpp(947): unknown location(0): fatal error: ...
       memory access violation at address: 0x0: no mapping at fault address
   ```

   Cause: `key.Set(...)` needs the ECC test fixture. Fix: use
   `BasicTestingSetup` fixture for this new test. Rebuilt (attempt 2).

2. **Attempt 2 — FAIL.** Assertion failure:

   ```text
   ./test/monetary_tests.cpp(1009): error: ... check input_errors.at(0).original ==
       "Input amount out of range" has failed
       [Input not found or already spent != Input amount out of range]
   ```

   Cause: a negative-value `Coin` is null and treated as spent before the
   monetary range check. Fix: remove the invalid negative-coin `SignTransaction`
   sub-check; negative signing remains asserted with
   `MutableTransactionSignatureCreator`; default and production
   `SignTransaction` over-limit checks remain. Rebuilt (attempt 3).

3. **Attempt 3 — PASS.** Final individual run and full suite pass.

Both failures were in newly added test code only. No production code was
changed.

---

## 11. Full Monetary Suite Results

### 11.1 Direct Boost.Test run

Working directory: `/home/fairbitdev/projects/fairbit`

```bash
build/bin/test_bitcoin --run_test=monetary_tests --log_level=test_suite --report_level=detailed
```

- Exit code: 0
- Log: `/tmp/fairbit_stage1_baseline_20261222_01/monetary_direct.log`
- Discovery: 18 cases (confirmed by `--list_content`)
- Selected suite summary: `18 test cases out of 18 passed`
- Failed in selected suite: 0
- Skipped in selected suite: 0
- Module report also shows 834 of 852 tests skipped because they are outside
  the `--run_test=monetary_tests` filter; these are not skipped selected tests.
- Relevant output:

```text
Running 18 test cases...
...
Test module "Bitcoin Core Test Suite" has passed with:
  18 test cases out of 852 passed
  834 test cases out of 852 skipped
...
  18 test cases out of 18 passed
```

### 11.2 Required CTest command

Working directory: `/home/fairbitdev/projects/fairbit`

```bash
ctest --test-dir build -R "^monetary_tests$" --output-on-failure
```

- Exit code: 0
- Log: `/tmp/fairbit_stage1_baseline_20261222_01/ctest_monetary.log`
- Observed:

```text
Test project /home/fairbitdev/projects/fairbit/build
    Start 70: monetary_tests
1/1 Test #70: monetary_tests ...................   Passed    0.39 sec

100% tests passed, 0 tests failed out of 1
```

Result: **18 discovered, 18 passed, 0 failed, 0 selected skipped, exit 0**.

---

## 12. Fairbit Suite Results

Working directory: `/home/fairbitdev/projects/fairbit`

### 12.1 Direct Boost.Test run

```bash
build/bin/test_bitcoin --run_test=fairbit_tests --log_level=test_suite --report_level=detailed
```

- Exit code: 0
- Log: `/tmp/fairbit_stage1_baseline_20261222_01/fairbit_direct.log`
- Discovery: 5 cases
- Selected summary: `5 test cases out of 5 passed`
- Failed: 0; skipped selected cases: 0
- Module report skips 847 of 852 tests outside the filter.

### 12.2 Required CTest command

```bash
ctest --test-dir build -R "^fairbit_tests$" --output-on-failure
```

- Exit code: 0
- Log: `/tmp/fairbit_stage1_baseline_20261222_01/ctest_fairbit.log`
- Observed:

```text
Start 71: fairbit_tests
1/1 Test #71: fairbit_tests ....................   Passed    0.14 sec

100% tests passed, 0 tests failed out of 1
```

Result: **5 discovered, 5 passed, 0 failed, exit 0**.

---

## 13. Mandatory Regression Results

All commands were run from `/home/fairbitdev/projects/fairbit`. For each suite,
both the required CTest entry and a direct detailed Boost.Test run were
recorded so suite-level and case-level counts are visible. Detailed logs count
unselected cases in the 852-test module as skipped; the selected suite itself
had 0 failures and 0 skipped cases.

| Suite | CTest command | CTest result | Direct Boost discovered | Direct passed | Direct failed | Exit code | Logs |
|---|---|---|---:|---:|---:|---:|---|
| `amount_tests` | `ctest --test-dir build -R "^amount_tests$" --output-on-failure` | 1/1 passed (`Test #8`) | 4 | 4 | 0 | 0 | `ctest_amount.log`, `direct_amount.log` |
| `compress_tests` | `ctest --test-dir build -R "^compress_tests$" --output-on-failure` | 1/1 passed (`Test #41`) | 6 | 6 | 0 | 0 | `ctest_compress.log`, `direct_compress.log` |
| `transaction_tests` | `ctest --test-dir build -R "^transaction_tests$" --output-on-failure` | 1/1 passed (`Test #120`) | 16 | 16 | 0 | 0 | `ctest_transaction.log`, `direct_transaction.log` |
| `validation_tests` | `ctest --test-dir build -R "^validation_tests$" --output-on-failure` | 1/1 passed (`Test #142`) | 5 | 5 | 0 | 0 | `ctest_validation.log`, `direct_validation.log` |

Log directory: `/tmp/fairbit_stage1_baseline_20261222_01`.

Direct output summaries observed:

```text
amount_tests:      4 test cases out of 4 passed
compress_tests:    6 test cases out of 6 passed
transaction_tests: 16 test cases out of 16 passed
validation_tests:  5 test cases out of 5 passed
```

CTest summaries observed:

```text
100% tests passed, 0 tests failed out of 1
```

All four mandatory regression suites passed with exit code 0. No mandatory
regression suite was skipped or blocked.

---

## 14. Conditional and Unavailable Test Results

These suites/checks were not run in Stage 1 and are recorded as **NOT RUN** or
**NOT AVAILABLE**, never as PASS. D.4H.3 Section 15 classified these as
conditional or optional/unavailable. Stage 1 authorization required only the
suites in Sections 10–13.

### 14.1 Conditional suites (NOT RUN)

| Suite | Status | Reason |
|---|---|---|
| `feerounder_tests` | NOT RUN | Conditional fee-path assurance; Stage 1 changed no fee calculation or production code |
| `pow_tests` | NOT RUN | Conditional adjacent consensus suite; not changed by Stage 1 |
| `sighash_tests` | NOT RUN | Conditional adjacent signing suite; not changed by Stage 1 |
| `txvalidation_tests` | NOT RUN | Conditional broader consensus integration suite |
| `validation_block_tests` | NOT RUN | Conditional broader block validation suite |
| `miner_tests` | NOT RUN | Conditional broader mining integration suite |
| `script_tests` | NOT RUN | Conditional broad script suite |
| `rpc_tests` | NOT RUN | Conditional broad RPC suite |
| wallet suites (`wallet_tests`, `wallet_*_tests`, etc.) | NOT RUN | Wallet behavior not changed by Stage 1 |
| Other non-monetary `test_bitcoin` suites | NOT RUN | Optional broader regression; outside Stage 1 mandatory gate |

### 14.2 Unavailable or optional checks (NOT RUN / NOT AVAILABLE)

| Check | Status | Evidence / reason |
|---|---|---|
| Full CTest run of all 160 entries | NOT RUN | Optional broader check; 5 auxiliary entries have missing executables |
| Historical D3.1 full CTest baseline (154 passed, 1 skipped, 5 not run) | NOT RERUN | Historical context only; not Stage 1 evidence |
| Functional tests under `test/functional/` | NOT RUN | Out of Stage 1 mandatory scope; existing Fairbit functional files preserved untouched |
| GUI tests | NOT AVAILABLE | `BUILD_GUI=OFF` |
| IPC tests | NOT AVAILABLE | `ENABLE_IPC=OFF` |
| Fuzz targets | NOT AVAILABLE | `BUILD_FUZZ_BINARY=OFF` |
| Benchmark targets | NOT AVAILABLE | `BUILD_BENCH=OFF` |
| `build/src/univalue/unitester` | NOT AVAILABLE | Executable verified missing |
| `build/src/univalue/object` | NOT AVAILABLE | Executable verified missing |
| `build/src/secp256k1/bin/exhaustive_tests` | NOT AVAILABLE | Executable verified missing |
| `build/src/secp256k1/bin/noverify_tests` | NOT AVAILABLE | Executable verified missing |
| `build/src/secp256k1/bin/tests` | NOT AVAILABLE | Executable verified missing |

CTest still reports `Total Tests: 160`; the 5 auxiliary entries cannot run
because their executables are missing. They are not claimed as passed.

---

## 15. Exact Commands and Working Directories

Unless noted, all commands were executed in WSL Ubuntu-24.04 from
`/home/fairbitdev/projects/fairbit`.

### 15.1 Pre-implementation baseline/inspection

```bash
git status --porcelain=v1 -uall
git status --short
git branch --show-current
git rev-parse HEAD
git remote -v
git diff --cached --stat
git diff --cached --binary
git diff --stat
git diff --binary
git diff --check
git ls-files -z | xargs -0 sha256sum
git ls-files --others --exclude-standard -z | xargs -0 sha256sum
git status --short -- src/test/monetary_tests.cpp
git ls-files -- src/test/monetary_tests.cpp
sha256sum src/test/monetary_tests.cpp
stat -c "%s %Y" 5
sha256sum 5
sha256sum fairbit-docs/PHASE_D4H3_STAGE1_AUTHORIZATION_CLARIFICATION_REPORT.md.save
stat -c "%n | %s | %y" fairbit-docs/PHASE_D4H3_STAGE1_AUTHORIZATION_CLARIFICATION_REPORT.md.save
sha256sum build/bin/test_bitcoin
stat -c "%n | %s | %y" build/bin/test_bitcoin
grep -E "^(CMAKE_GENERATOR|BUILD_TESTS|BUILD_GUI|ENABLE_IPC|BUILD_FUZZ_BINARY|BUILD_BENCH|CMAKE_BUILD_TYPE|CMAKE_CXX_COMPILER):" build/CMakeCache.txt
build/bin/test_bitcoin --list_content
```

Outputs redirected to `/tmp/fairbit_stage1_baseline_20261222_01/*`.

### 15.2 Edit, build and enumeration

- Edited only `src/test/monetary_tests.cpp`.
- Build (three successful compile/link runs):

```bash
cmake --build build --target test_bitcoin -j12
```

- Enumeration after build:

```bash
build/bin/test_bitcoin --list_content
```

### 15.3 Individual test runs

```bash
build/bin/test_bitcoin --run_test=monetary_tests/<case> --log_level=test_suite
```

Used for all eight new cases and all ten existing cases; final binary rerun for
all eight new cases after the last correction.

### 15.4 Suites and mandatory regressions

```bash
build/bin/test_bitcoin --run_test=monetary_tests --log_level=test_suite --report_level=detailed
ctest --test-dir build -R "^monetary_tests$" --output-on-failure
build/bin/test_bitcoin --run_test=fairbit_tests --log_level=test_suite --report_level=detailed
ctest --test-dir build -R "^fairbit_tests$" --output-on-failure
ctest --test-dir build -R "^amount_tests$" --output-on-failure
build/bin/test_bitcoin --run_test=amount_tests --report_level=detailed
ctest --test-dir build -R "^compress_tests$" --output-on-failure
build/bin/test_bitcoin --run_test=compress_tests --report_level=detailed
ctest --test-dir build -R "^transaction_tests$" --output-on-failure
build/bin/test_bitcoin --run_test=transaction_tests --report_level=detailed
ctest --test-dir build -R "^validation_tests$" --output-on-failure
build/bin/test_bitcoin --run_test=validation_tests --report_level=detailed
```

### 15.5 Post-implementation preservation checks

```bash
git ls-files -z | xargs -0 sha256sum
git ls-files --others --exclude-standard -z | xargs -0 sha256sum
sha256sum fairbit-docs/PHASE_D4H3_STAGE1_AUTHORIZATION_CLARIFICATION_REPORT.md.save
stat -c "%n | %s | %y" fairbit-docs/PHASE_D4H3_STAGE1_AUTHORIZATION_CLARIFICATION_REPORT.md.save
stat -c "%s %Y" 5
sha256sum 5
git status --short
git status --short -uall
git status --short -- src/test/monetary_tests.cpp
git branch --show-current
git rev-parse HEAD
git remote -v
git diff --cached --name-only
git diff --stat
git diff --check
find build -type f -newermt "2026-12-22 05:41:00" -printf "%TY-%Tm-%Td %TH:%TM:%TS %s %p\n" | sort
ctest --test-dir build -N
```

Before creating this report, all comparisons passed (tracked hashes, other
untracked hashes, `.save`, target status, branch, HEAD, remotes, staged state,
diffstat, file `5`). After creating this report, the final status check is
recorded in Section 19.

---

## 16. Exit Codes and Test Counts

| Check / suite | Command type | Exit code | Discovered / selected | Passed | Failed | Skipped in selected | Notes |
|---|---|---:|---:|---:|---:|---:|---|
| Build attempt 1 | `cmake --build` | 0 | — | — | — | — | Compile/link only |
| Build attempt 2 | `cmake --build` | 0 | — | — | — | — | Fixture correction |
| Build attempt 3 (final) | `cmake --build` | 0 | — | — | — | — | Final binary |
| 8 new tests individually (final) | Boost.Test | 0 each | 1 each | 8 total | 0 | 0 | Section 10.1 |
| 10 existing tests individually | Boost.Test | 0 each | 1 each | 10 total | 0 | 0 | Section 10.2 |
| `monetary_tests` direct | Boost.Test | 0 | 18 | 18 | 0 | 0 | 834 non-selected module tests filtered |
| `monetary_tests` CTest | CTest | 0 | 1 CTest entry / 18 cases | 18 cases | 0 | 0 | `Test #70` 1/1 |
| `fairbit_tests` direct | Boost.Test | 0 | 5 | 5 | 0 | 0 | 847 non-selected filtered |
| `fairbit_tests` CTest | CTest | 0 | 1 CTest entry / 5 cases | 5 cases | 0 | 0 | `Test #71` 1/1 |
| `amount_tests` direct | Boost.Test | 0 | 4 | 4 | 0 | 0 | — |
| `amount_tests` CTest | CTest | 0 | 1 CTest entry / 4 cases | 4 cases | 0 | 0 | `Test #8` 1/1 |
| `compress_tests` direct | Boost.Test | 0 | 6 | 6 | 0 | 0 | — |
| `compress_tests` CTest | CTest | 0 | 1 CTest entry / 6 cases | 6 cases | 0 | 0 | `Test #41` 1/1 |
| `transaction_tests` direct | Boost.Test | 0 | 16 | 16 | 0 | 0 | — |
| `transaction_tests` CTest | CTest | 0 | 1 CTest entry / 16 cases | 16 cases | 0 | 0 | `Test #120` 1/1 |
| `validation_tests` direct | Boost.Test | 0 | 5 | 5 | 0 | 0 | — |
| `validation_tests` CTest | CTest | 0 | 1 CTest entry / 5 cases | 5 cases | 0 | 0 | `Test #142` 1/1 |
| Conditional suites | — | — | — | — | — | — | NOT RUN, Section 14 |
| Unavailable suites | — | — | — | — | — | — | NOT AVAILABLE, Section 14 |
| `git diff --check` | Git | 0 | — | — | — | — | No whitespace errors |
| Tracked hash comparison | SHA-256 | — | 3,021 | 3,021 match | 0 | — | PASS |
| Other untracked hash comparison | SHA-256 | — | 70 (excluding target) | 70 match | 0 | — | PASS |

No successful result was invented. Intermediate failures for new test 6 are
recorded honestly in Section 10.3.

---

## 17. Relevant Logs

All logs are outside the repository under:

`/tmp/fairbit_stage1_baseline_20261222_01/`

Key logs:

- Builds: `build.log`, `build2.log`, `build3.log`
- Baseline/final enumeration: `list_content_stderr.txt`,
  `list_content_after_stderr.txt`
- New tests: `final_<new_test_name>.log`
- Existing tests: `ind_<existing_test_name>.log`
- Monetary suite: `monetary_direct.log`, `ctest_monetary.log`
- Fairbit suite: `fairbit_direct.log`, `ctest_fairbit.log`
- Regressions: `direct_<suite>.log`, `ctest_<suite>.log` for `amount`,
  `compress`, `transaction`, `validation`
- Preservation: `tracked_hashes.txt`, `tracked_hashes_after_impl.txt`,
  `untracked_hashes.txt`, `untracked_hashes_after_impl.txt`,
  `untracked_before_no_target.txt`, `untracked_after_no_target.txt`
- Build artifacts: `build_changed_files.txt`
- Outside-repo reconstruction proof: `reconstructed_original.cpp`

Note on exit codes: the exit-code markers shown in Sections 17.2-17.4
(`DIRECT_MONETARY=0`, `CTEST_MONETARY=0`, and `CTEST_FAIRBIT=0`) were terminal
execution observations reported when the commands ran. They are not literal
contents of the saved raw log files. The raw logs contain the pass summaries
shown in the same sections, but they do not independently record numeric exit
codes.

### 17.1 Build attempt 3 excerpt

```text
[ 47%] Built target bitcoin_common
[ 67%] Built target bitcoin_node
[ 67%] Building CXX object src/test/CMakeFiles/test_bitcoin.dir/monetary_tests.cpp.o
[ 67%] Linking CXX executable ../../bin/test_bitcoin
[100%] Built target test_bitcoin
```

### 17.2 Final monetary suite excerpt

```text
DIRECT_MONETARY=0
...
Test module "Bitcoin Core Test Suite" has passed with:
  18 test cases out of 852 passed
  834 test cases out of 852 skipped
...
  18 test cases out of 18 passed
```

### 17.3 Monetary CTest excerpt

```text
CTEST_MONETARY=0
Test project /home/fairbitdev/projects/fairbit/build
    Start 70: monetary_tests
1/1 Test #70: monetary_tests ...................   Passed    0.39 sec

100% tests passed, 0 tests failed out of 1
```

### 17.4 Fairbit CTest excerpt

```text
CTEST_FAIRBIT=0
Test project /home/fairbitdev/projects/fairbit/build
    Start 71: fairbit_tests
1/1 Test #71: fairbit_tests ....................   Passed    0.14 sec

100% tests passed, 0 tests failed out of 1
```

### 17.5 Regression excerpts

```text
amount_tests:      Test #8   Passed 0.12 sec;  4/4 test cases passed
compress_tests:    Test #41  Passed 0.30 sec;  6/6 test cases passed
transaction_tests: Test #120 Passed 5.64 sec;  16/16 test cases passed
validation_tests:  Test #142 Passed 0.13 sec;  5/5 test cases passed
```

### 17.6 Intermediate failure excerpts (new test 6)

```text
Attempt 1:
./test/monetary_tests.cpp(947): unknown location(0): fatal error: ...
    memory access violation at address: 0x0: no mapping at fault address

Attempt 2:
./test/monetary_tests.cpp(1009): error: ... check input_errors.at(0).original ==
    "Input amount out of range" has failed
    [Input not found or already spent != Input amount out of range]

Attempt 3:
PASS production_fairbit_parsing_and_signing_limits
*** No errors detected
```

---

## 18. Before/After Source and Binary State

### 18.1 Source file

| Property | Before | After |
|---|---:|---:|
| Lines | 624 | 1,085 |
| Size | 29,169 bytes | 55,264 bytes |
| sha256 | `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37` | `38f3a47c72d011ce13bea720e4d7f02a3f1165d51814cc43cfb65e12aeef32e6` |
| Tracking | `??` untracked | `??` untracked |
| Reconstruction of pre-edit content | — | 624 lines, 29,169 bytes, sha256 `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37` |

### 18.2 Binary and object state

| Artifact | Before | After |
|---|---|---|
| `build/bin/test_bitcoin` | 649,193,288 bytes, mtime 2026-12-18 09:11:50, sha256 `39b90e9e569926fe862e81c894d856cfc588f18921bed020ebd14cf25f3c2dc7` | 650,424,848 bytes, mtime 2026-12-22 05:52:23, sha256 `5ea6133e1a9426c16669942d7d203ae18d0c659fcde8d4e6c4976c639e5f6cca` |
| `build/src/test/CMakeFiles/test_bitcoin.dir/monetary_tests.cpp.o` | existing baseline object | 15,488,536 bytes, mtime 2026-12-22 05:52:11, rebuilt |
| `build/src/test/CMakeFiles/test_bitcoin.dir/monetary_tests.cpp.o.d` | existing baseline dependency file | 63,404 bytes, mtime 2026-12-22 05:52:10, rebuilt |

### 18.3 Build artifacts changed separately (ignored under `build/`)

Seven files under `build/` were newer than the baseline start time (2026-12-22
05:41:00) after test execution:

1. `build/src/test/CMakeFiles/test_bitcoin.dir/compiler_depend.make`
   (7,673,961 bytes)
2. `build/src/test/CMakeFiles/test_bitcoin.dir/compiler_depend.internal`
   (7,127,195 bytes)
3. `build/src/test/CMakeFiles/test_bitcoin.dir/monetary_tests.cpp.o.d`
   (63,404 bytes)
4. `build/src/test/CMakeFiles/test_bitcoin.dir/monetary_tests.cpp.o`
   (15,488,536 bytes)
5. `build/bin/test_bitcoin` (650,424,848 bytes)
6. `build/Testing/Temporary/LastTest.log` (24,296 bytes)
7. `build/Testing/Temporary/CTestCostData.txt` (4,378 bytes)

These are expected build/test artifacts under the existing build directory,
reported separately and not treated as source changes. Build configuration
(`build/CMakeCache.txt`) was not modified and CMake was not reconfigured.

---

## 19. Git Preservation Verification

### 19.1 Before report creation (after implementation and tests)

Observed:

| Check | Result |
|---|---|
| Branch | `fairbit` (unchanged) |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` (unchanged) |
| Remotes | `origin` and `upstream` unchanged |
| Modified tracked files | 82 |
| Staged files | 0 |
| Tracked diff stat | `82 files changed, 678 insertions(+), 189 deletions(-)` (unchanged) |
| `git diff --check` | exit 0 |
| Tracked SHA-256 hashes | all 3,021 match baseline (`TRACKED_HASHES=PASS`) |
| Untracked files excluding authorized target | all 70 match baseline (`OTHER_UNTRACKED=PASS`) |
| `.save` file | unchanged: sha256 `e27ba5ac56d5fa06f22b9dbe88905679c775674956c5f8749325c1d2509ce74c`, 60,879 bytes, mtime 2026-12-21 05:03:04 |
| Root file `5` | 0 bytes, mtime 1797513982, sha256 `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` (unchanged) |
| Target status | `?? src/test/monetary_tests.cpp` (untracked) |
| Untracked porcelain entries | 68 (same as baseline; target content changed only) |
| Untracked `-uall` paths | 71 (same as baseline) |
| Completion report before creation | absent |
| Only changed pre-existing untracked file | `src/test/monetary_tests.cpp` (authorized) |

### 19.2 After report creation

Read-only verification was run after creating this report. Observed result:

| Check | Observed result |
|---|---|
| Untracked porcelain entries | 69 (baseline 68 plus this report) |
| Untracked `-uall` paths | 72 (baseline 71 plus this report) |
| Path-set difference versus baseline | only `fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md` added |
| Completion report status | `?? fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md` (untracked) |
| Tracked SHA-256 hashes | all 3,021 match baseline (`TRACKED_HASHES=PASS`) |
| Other untracked SHA-256 hashes (excluding target and report) | all 70 match baseline (`OTHER_UNTRACKED_HASHES=PASS`) |
| `.save` file | unchanged: sha256 `e27ba5ac56d5fa06f22b9dbe88905679c775674956c5f8749325c1d2509ce74c`, 60,879 bytes, mtime 2026-12-21 05:03:04 |
| Root file `5` | unchanged: 0 bytes, mtime 1797513982, sha256 `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` |
| Branch / HEAD | `fairbit` / `f0ab1465925dae3a0bac3953e0a67793571cd4d0` (unchanged) |
| Remotes | `origin` and `upstream` unchanged |
| Staged files | 0 |
| Tracked diffstat | `82 files changed, 678 insertions(+), 189 deletions(-)` (unchanged) |
| `git diff --check` | PASS (exit 0) |
| Target status | `?? src/test/monetary_tests.cpp` (untracked) |

No unexpected new file or state change was found. The only new repository
file is this completion report.

---

## 20. Gate G1 Acceptance Assessment

D.4H.3 Section 19 and D.4H.2 Gate G1 criteria are assessed against observed
evidence only:

| Gate | Criterion | Result | Evidence |
|---|---|---|---|
| Authorized scope | Only additions to `src/test/monetary_tests.cpp` attributable to Stage 1, plus this single completion report | PASS | File hash change limited to target; reconstructed original matches baseline hash; all other files match baseline |
| G1-01 | Approved production spec integrity; production and provisional values separated; no substitution | PASS | Section 2.3, 6.1–6.8; production constants/helpers distinct from `FAIRBIT_*` provisional constants; Test 8 uses provisional values and asserts differences |
| G1-02 | First production subsidy = 100 FBT at heights 1 and 1,050,000 | PASS | `production_fairbit_subsidy_vectors` passed |
| G1-03 | First halving boundary 1,049,999/1,050,000 = 100 FBT, 1,050,001 = 50 FBT | PASS | `production_fairbit_subsidy_vectors` passed |
| G1-04 | Subsequent 34-era integer schedule, no floating point, last nonzero/first zero | PASS | 34-entry vector, endpoints, total/residual assertions passed |
| G1-05 | Maximum supply, total issuance and residual values with real functions | PASS | `production_fairbit_rules_and_range`, `production_fairbit_subsidy_vectors` passed; total 20,999,999,988,450,000; residual 11,550,000 |
| G1-06 | Boundary safety: zero, 1 sat, max, max+1, aggregate, negative, 500-input overflow, int extreme heights | PASS | Tests 2–6 passed |
| G1-07 | Existing ten monetary tests unchanged and passing | PASS | Reconstruction hash matches baseline; all ten pass individually and in final suite |
| G1-08 | No production source, chainparams, chaintype, amount/monetary/params, validation/transaction, config changes | PASS | Tracked SHA-256 comparison all 3,021 match; CMake settings unchanged |
| G1-09 | Build, enumeration, all 8 new + 10 existing cases pass; 18/18 monetary | PASS | Build exit 0; 18 cases enumerated; direct 18/18; CTest 1/1; exit 0 |
| G1-10 | Fairbit suite 5/5 and mandatory regressions actual results | PASS | `fairbit_tests` 5/5; `amount_tests` 4/4; `compress_tests` 6/6; `transaction_tests` 16/16; `validation_tests` 5/5; all CTest 1/1 and exit 0 |
| G1-11 | Repository preservation before/after, no staging/commit, file `5`, untracked target, `.save` preserved | PASS | Section 19 observations; final post-report check recorded in Section 19.2 |
| Honest limitation | Report states synthetic tests do not prove production chain/wiring; Stage 2 unauthorized | PASS | Sections 1, 6, 20, 21, 22 |

**Gate G1 verdict: PASSED for Stage 1 test-only acceptance**, based on the
recorded build, enumeration, test, preservation and report evidence above.

Important limitation: Gate G1 passing here covers Stage 1 test-only unit tests
against synthetic production `Consensus::MonetaryRules` and synthetic
`Consensus::Params`. It does not prove that a production Fairbit chain type,
network identity, genesis block, consensus activation, difficulty schedule,
chain wiring or production launch readiness exists. No such production
implementation was authorized or performed.

---

## 21. Remaining Limitations and Unresolved Risks

1. **Synthetic production rules only.** Tests 1–7 use synthetic
   `Consensus::MonetaryRules` / `Consensus::Params`; no production
   `ChainType::FAIRBIT` exists. Passing tests does not prove production chain
   wiring or that `CreateChainParams` exposes production values.
2. **Production target spacing 60 seconds not implemented.** No production chain
   parameters exist; provisional chains still use 600 seconds. Stage 1 does not
   assert production spacing as chain state.
3. **Stage 2 fixture design unresolved.** Consensus block-level tests
   (`CheckBlock`, `ConnectBlock`, coinbase/accumulated fees) for production
   rules still need a separately authorized design and fixture decision.
4. **Conditional suites not run.** Fee-rounding, PoW, sighash, block validation,
   txvalidation, miner, script, RPC and wallet suites were not run in Stage 1;
   their status is NOT RUN, not PASS.
5. **Unavailable checks.** Full 160-entry CTest was not run; 5 auxiliary CTest
   entries have missing executables; GUI, IPC, fuzz and benchmark targets are
   disabled in the existing build; functional tests were not run.
6. **Intermediate Stage 1 test failures.** New test 6 failed twice during
   development due to missing `BasicTestingSetup` fixture and an invalid
   negative-coin `SignTransaction` assertion. Both were corrected in the
   authorized test file and final results pass; they are recorded as FAIL in
   Section 10.3 for audit honesty.
7. **Historical documentation issues remain untouched.** D.4E stale pending
   rows, D.4F residual derivation text error, and D.4H.1 line-count typo were
   not edited; controlling values from D.4F/D4D-001/002A/002B/003 were used.
8. **Pre-existing `.save` file remains.** It is preserved as user work in the
   baseline and still untracked; it was not deleted, renamed or modified.
9. **Build artifacts changed.** Seven files under ignored `build/` changed due
   to the authorized build/test run; source and tracked/untracked repository
   work remain preserved.
10. **Production decisions remain open.** Production chain identity, genesis,
    activation, difficulty/network parameters, production readiness and launch
    require separate technical review and explicit owner authorization.
11. **No production readiness claim.** Stage 1 completion and Gate G1 do not
    establish production readiness.

---

## 22. Explicit Statement: Stage 2 Remains Unauthorized

Stage 1 completion and Gate G1 passing do **not** authorize Stage 2.

Stage 2 is **NOT AUTHORIZED**. Production implementation is **NOT AUTHORIZED**.
Production chain identity or genesis configuration is **NOT AUTHORIZED**.
Production consensus activation is **NOT AUTHORIZED**. Production readiness is
**NOT ESTABLISHED**. Production launch is **NOT AUTHORIZED**.

Any Stage 2 work, production chain/consensus implementation, production
parameters, or production launch requires separate technical review and a new
explicit owner authorization. The owner must review this Stage 1 report and
Gate G1 evidence before deciding any next step.

---

End of Phase D.4H Stage 1 completion report.

---

## AUTONOMOUS VERIFICATION AND REPRODUCIBILITY RESULTS

Verification date: 2026-12-22 (UTC)
Mode: Later independent read-only verification, repeated builds, test executions and preservation checks
Authorized source under re-verification: `src/test/monetary_tests.cpp`
Source SHA-256 during the entire exercise (unchanged): `38f3a47c72d011ce13bea720e4d7f02a3f1165d51814cc43cfb65e12aeef32e6`
Completion report SHA-256 before this append: `af7f1863bc944aefe4f28792d1524cacf950dda173efaef84c344c9e54ce86f2` (1,412 lines, 64,586 bytes)
External evidence logs: `/tmp/fairbit_autonomous_verification_20261222`
Preservation baseline: `/tmp/fairbit_stage1_baseline_20261222_01`
Verdict: **PASS — three consecutive complete verification cycles passed within the authorized Stage 1 test-only scope. No unresolved in-scope defect was found. Stage 2 and production implementation remain NOT AUTHORIZED.**

### A.1 Relationship to the original Stage 1 evidence

This section records a later independent verification exercise. It does not
replace, rewrite or retroactively change the original Stage 1 report in
Sections 1–22. Original Stage 1 execution evidence remains as recorded there,
including the original intermediate failures for the new parsing/signing test
in Section 10.3 and their resolution. All timestamps in this section are later
verification timestamps (2026-12-22 UTC, after the original Stage 1 report was
written); they are not presented as original Stage 1 execution times.

No new report file was created. Only this existing completion report was
updated with this section. No source, test, build configuration or production
file was changed during this exercise. The target source hash and the
completion report hash shown above were checked before and after each cycle.

### A.2 Environment and build verification

Working directory for all commands: `/home/fairbitdev/projects/fairbit`.

Toolchain observed: `c++ (Ubuntu 13.3.0) 13.3.0`, CMake 3.28.3, GNU Make 4.3,
GNU ld 2.42, Git 2.43.0. Existing CMake configuration was inspected and left
unchanged: generator `Unix Makefiles`, `BUILD_TESTS=ON`, `BUILD_GUI=OFF`,
`ENABLE_IPC=OFF`, `BUILD_FUZZ_BINARY=OFF`, `BUILD_BENCH=OFF`,
`CMAKE_BUILD_TYPE=RelWithDebInfo`, `CMAKE_CXX_COMPILER=/usr/bin/c++`. CMake was
not reconfigured.

Authorized build command used in every cycle:

`cmake --build build --target test_bitcoin -j12`

Observed binary before, during and after all cycles:
`build/bin/test_bitcoin`, 650,424,848 bytes, mtime
`2026-12-22 05:52:23.834325465 +0100`, SHA-256
`5ea6133e1a9426c16669942d7d203ae18d0c659fcde8d4e6c4976c639e5f6cca`
(identical to the final binary recorded in the original report).

| Cycle | Command | Exit code | Warnings / linker errors | Binary after build |
|---|---|---|---|---|
| 1 | `cmake --build build --target test_bitcoin -j12` | 0 | none | unchanged size, mtime and SHA-256 |
| 2 | `cmake --build build --target test_bitcoin -j12` | 0 | none | unchanged size, mtime and SHA-256 |
| 3 | `cmake --build build --target test_bitcoin -j12` | 0 | none | unchanged size, mtime and SHA-256 |

Build logs: `/tmp/fairbit_autonomous_verification_20261222/cycle{1,2,3}_build.log`.
All three logs show intended incremental target checks ending with
`[100%] Built target test_bitcoin`; no compiler or linker invocation was
required because the source was unchanged from the final Stage 1 state. These
three exit-0 builds are therefore successful incremental build checks, not
from-scratch rebuilds. A clean rebuild was not performed because cleanup,
reconfiguration and destructive operations were prohibited; this limitation
is recorded in Section A.8. The original Stage 1 report remains the compile and
link evidence for the final binary.

### A.3 Three consecutive verification cycles

Each cycle performed repository/source integrity inspection, the authorized
build, test enumeration, all eight individual new tests, the full monetary
suite, the Fairbit suite, all four mandatory regression suites, exit-code and
log inspection, binary inspection and repository preservation inspection.

| Cycle | UTC start | UTC end | Build | Enumeration | 8 individual tests | Monetary | Fairbit | 4 regressions | Preservation |
|---|---|---|---|---|---|---|---|---|---|
| 1 | 2026-12-22T05:07:50Z | 2026-12-22T05:09:49Z | PASS (exit 0) | PASS | PASS (8/8) | PASS (18/18) | PASS (5/5) | PASS (4/4 suites) | PASS |
| 2 | 2026-12-22T05:10:05Z | 2026-12-22T05:11:28Z | PASS (exit 0) | PASS | PASS (8/8) | PASS (18/18) | PASS (5/5) | PASS (4/4 suites) | PASS |
| 3 | 2026-12-22T05:11:46Z | 2026-12-22T05:14:05Z | PASS (exit 0) | PASS | PASS (8/8) | PASS (18/18) | PASS (5/5) | PASS (4/4 suites) | PASS |

#### A.3.1 Test enumeration

Command: `build/bin/test_bitcoin --list_content > /tmp/fairbit_autonomous_verification_20261222/cycleN_list.txt 2>&1`.
Observed in each cycle:

- `monetary_tests`: 18 cases.
- `fairbit_tests`: 5 cases.
- All eight new test names appeared exactly once, with no duplicate registration:
  `production_fairbit_rules_and_range`,
  `production_fairbit_subsidy_vectors`,
  `production_fairbit_transaction_boundaries`,
  `production_fairbit_get_value_out_boundaries`,
  `production_fairbit_input_and_fee_boundaries`,
  `production_fairbit_parsing_and_signing_limits`,
  `bitcoin_monetary_regression_preserved`,
  `fairbit_provisional_profile_preserved`.
- The ten pre-existing monetary cases remained registered:
  `monetary_rules_defaults_and_validity`, `bitcoin_subsidy_preserved`,
  `fairbit_subsidy_vectors`, `fairbit_monetary_parsing_and_compression_boundaries`,
  `chain_aware_fee_argument_parsing`, `cross_chain_transaction_checks`,
  `get_value_out_explicit_limits`, `cross_chain_check_tx_inputs`,
  `connect_block_accumulated_fee_overflow`, `signing_chain_monetary_limits`.
- The five existing Fairbit cases remained registered:
  `fairbit_chain_selection_args`, `fairbit_network_identity`,
  `fairbit_monetary_schedule_and_supply`, `fairbit_transaction_and_input_limits`,
  `fairbit_address_and_wif_separation`.

#### A.3.2 Eight individual new tests

Command template for every execution (working directory
`/home/fairbitdev/projects/fairbit`):

`build/bin/test_bitcoin --run_test=monetary_tests/<test_name> --log_level=test_suite`

For every individual execution in all three cycles: exit code 0; selected and
discovered 1 test case; passed 1; failed 0; selected-test skipped 0; log
contains `Running 1 test case...` and `No errors detected`. Each cycle produced
8/8 such logs with 0 failure logs (24 individual executions total, 24 PASS).
Logs are stored as
`/tmp/fairbit_autonomous_verification_20261222/cycle<N>_ind_<test_name>.log`.

UTC start/end times recorded by the execution cycle (all dates 2026-12-22):

| New test case | Cycle 1 | Cycle 2 | Cycle 3 | Result each cycle |
|---|---|---|---|---|
| `production_fairbit_rules_and_range` | 05:08:15–05:08:15 | 05:10:29–05:10:29 | 05:12:12–05:12:12 | PASS 1/1, exit 0 |
| `production_fairbit_subsidy_vectors` | 05:08:15–05:08:15 | 05:10:29–05:10:30 | 05:12:12–05:12:12 | PASS 1/1, exit 0 |
| `production_fairbit_transaction_boundaries` | 05:08:15–05:08:16 | 05:10:30–05:10:30 | 05:12:12–05:12:12 | PASS 1/1, exit 0 |
| `production_fairbit_get_value_out_boundaries` | 05:08:16–05:08:16 | 05:10:30–05:10:30 | 05:12:12–05:12:12 | PASS 1/1, exit 0 |
| `production_fairbit_input_and_fee_boundaries` | 05:08:16–05:08:16 | 05:10:30–05:10:30 | 05:12:12–05:12:12 | PASS 1/1, exit 0 |
| `production_fairbit_parsing_and_signing_limits` | 05:08:16–05:08:16 | 05:10:30–05:10:30 | 05:12:12–05:12:12 | PASS 1/1, exit 0 |
| `bitcoin_monetary_regression_preserved` | 05:08:16–05:08:16 | 05:10:30–05:10:30 | 05:12:12–05:12:13 | PASS 1/1, exit 0 |
| `fairbit_provisional_profile_preserved` | 05:08:16–05:08:16 | 05:10:30–05:10:30 | 05:12:13–05:12:13 | PASS 1/1, exit 0 |

#### A.3.3 Full monetary and Fairbit suites

Direct Boost.Test commands and results (each cycle, all exit codes 0):

- `build/bin/test_bitcoin --run_test=monetary_tests --log_level=test_suite --report_level=detailed`:
  output `Running 18 test cases...`, `18 test cases out of 18 passed`,
  0 failed case lines. CTest
  `ctest --test-dir build -R "^monetary_tests$" --output-on-failure`:
  test `#70`, `1/1` passed, `100% tests passed, 0 tests failed out of 1`
  (cycle times 0.39 s, 0.41 s, 0.39 s; exit 0).
- `build/bin/test_bitcoin --run_test=fairbit_tests --log_level=test_suite --report_level=detailed`:
  output `Running 5 test cases...`, `5 test cases out of 5 passed`.
  CTest `ctest --test-dir build -R "^fairbit_tests$" --output-on-failure`:
  test `#71`, `1/1` passed (cycle times 0.12 s, 0.13 s, 0.12 s; exit 0).

Logs: `/tmp/fairbit_autonomous_verification_20261222/cycle<N>_monetary_direct.log`,
`cycle<N>_ctest_monetary.log`, `cycle<N>_fairbit_direct.log`,
`cycle<N>_ctest_fairbit.log`.

#### A.3.4 Mandatory regression suites

All four suites were executed through CTest and through the direct Boost.Test
binary in every cycle. All CTest runs exited 0 and reported `1/1` passed; all
direct runs exited 0. Direct commands used
`build/bin/test_bitcoin --run_test=<suite> --report_level=detailed`; CTest
commands used `ctest --test-dir build -R "^<suite>$" --output-on-failure`.

| Suite | CTest test | CTest result each cycle | Direct selected result each cycle | Observed path |
|---|---|---|---|---|
| `amount_tests` | `#8` | 1/1 passed, exit 0 | 4/4 passed, exit 0 | PASS |
| `compress_tests` | `#41` | 1/1 passed, exit 0 | 6/6 passed, exit 0 | PASS |
| `transaction_tests` | `#120` | 1/1 passed, exit 0 | 16/16 passed, exit 0 | PASS |
| `validation_tests` | `#142` | 1/1 passed, exit 0 | 5/5 passed, exit 0 | PASS |

The detailed reports also print an overall count of 852 registered tests,
including unselected tests counted as skipped; the selected-suite counts above
are the observed pass counts for each mandatory suite. Logs:
`/tmp/fairbit_autonomous_verification_20261222/cycle<N>_ctest_<suite>.log`
and `cycle<N>_direct_<suite>.log`.

### A.4 Repository and binary preservation

Before and after each cycle, the following were observed and matched the
baseline:

- Branch `fairbit`; HEAD `f0ab1465925dae3a0bac3953e0a67793571cd4d0`; remotes
  `origin` (`https://github.com/mindweaverraw/fairbit.git`) and `upstream`
  (`https://github.com/bitcoin/bitcoin.git`) unchanged.
- Staged changes: 0. Modified tracked files: 82. Tracked diffstat:
  `82 files changed, 678 insertions(+), 189 deletions(-)`.
- `git diff --check`: exit 0 (PASS).
- `src/test/monetary_tests.cpp`: SHA-256
  `38f3a47c72d011ce13bea720e4d7f02a3f1165d51814cc43cfb65e12aeef32e6`,
  status `??` (untracked), unchanged in every cycle.
- `fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md`: SHA-256
  `af7f1863bc944aefe4f28792d1524cacf950dda173efaef84c344c9e54ce86f2`,
  status `??` (untracked), unchanged during all three cycles before this append.
- Protected `.save` file: SHA-256
  `e27ba5ac56d5fa06f22b9dbe88905679c775674956c5f8749325c1d2509ce74c`,
  60,879 bytes, mtime 2026-12-21 05:03:04, byte-for-byte unchanged and still
  untracked; it was not deleted, moved, renamed or modified.
- Root file `5`: 0 bytes, mtime 1797513982, SHA-256
  `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855`
  (unchanged).
- All 3,021 pre-existing tracked file hashes matched the baseline in each
  cycle (`TRACKED_HASHES=PASS`).
- All 70 pre-existing untracked files other than the authorized target and
  this completion report matched the baseline in each cycle
  (`OTHER_UNTRACKED=PASS`).
- Untracked status: 69 porcelain entries and 72 `-uall` paths; path-set
  difference versus baseline was only the added completion report
  `fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md`.
- Binary after every cycle: 650,424,848 bytes, mtime
  `2026-12-22 05:52:23.834325465 +0100`, SHA-256
  `5ea6133e1a9426c16669942d7d203ae18d0c659fcde8d4e6c4976c639e5f6cca`
  (unchanged).

Build-generated files under ignored `build/` are separate from source
repository state; they were not counted as source modifications. The final
read-only check after appending this section confirmed that this report remains
untracked, branch/HEAD/remotes/staged state are unchanged, all 3,021 tracked
hashes and all 70 other untracked hashes still match the baseline, and the
`.save`, root file `5`, and `src/test/monetary_tests.cpp` hashes are unchanged.
The completion report hash necessarily changed from the pre-append value as a
result of this authorized append; no other pre-existing repository file changed.

### A.5 Independent integer arithmetic verification

Method: an independent Python 3 calculation used exact integers only
(`COIN = 100,000,000`, integer multiplication, right shift `>>`, and integer
sum). It did not read expected constants from the test file as inputs. The
only source-dependent comparison was performed afterward by checking the
calculated values against the constants and vector in
`src/test/monetary_tests.cpp`. A source search for `double` or `float` in the
authorized file returned 0 matches; all monetary expectations use `CAmount` and
integer literals.

1. `COIN = 100,000,000` base units.
2. Initial subsidy: `100 * 100,000,000 = 10,000,000,000` base units
   (100 FBT). Maximum supply: `210,000,000 * 100,000,000 =
   21,000,000,000,000,000` base units (210,000,000 FBT). This equals
   `10 * 2,100,000,000,000,000` and is 10 times Bitcoin's `MAX_MONEY`.
3. Subsidy interval: `1,050,000` blocks. For positive height `h`, era index
   is `(h - 1) // 1,050,000` (integer division); era `e` covers heights
   `e * 1,050,000 + 1` through `(e + 1) * 1,050,000`. Subsidy for era `e` is
   `10,000,000,000 >> e`, i.e. `floor(10,000,000,000 / 2^e)`, with integer
   truncation at each halving. Heights `0` and negative heights give 0.
4. Calculated 34-era schedule:
   `10,000,000,000, 5,000,000,000, 2,500,000,000, 1,250,000,000,
   625,000,000, 312,500,000, 156,250,000, 78,125,000, 39,062,500,
   19,531,250, 9,765,625, 4,882,812, 2,441,406, 1,220,703, 610,351,
   305,175, 152,587, 76,293, 38,146, 19,073, 9,536, 4,768, 2,384, 1,192,
   596, 298, 149, 74, 37, 18, 9, 4, 2, 1`.
   This matches the 34-entry `era_subsidies` array in
   `src/test/monetary_tests.cpp` element for element.
5. Nonzero era count: 34 (eras 0–33; shift 33 gives 1, shift 34 gives 0).
   Last nonzero height: `34 * 1,050,000 = 35,700,000`; first zero height:
   `35,700,001`. Boundary checks: heights 1, 1,049,999 and 1,050,000 give
   10,000,000,000; heights 1,050,001 and 2,100,000 give 5,000,000,000;
   height 2,100,001 gives 2,500,000,000; heights 34,650,001 and 35,700,000
   give 1; height 35,700,001 gives 0; heights 0, -1 and `INT_MIN` give 0.
6. Integer sum of the 34 era subsidies is `19,999,999,989`. Total issued
   supply: `19,999,999,989 * 1,050,000 = 20,999,999,988,450,000` base units.
   Integer division by `COIN` gives `209,999,999` FBT plus `88,450,000` base
   units, i.e. `209,999,999.88450000` FBT.
7. Residual: `21,000,000,000,000,000 - 20,999,999,988,450,000 =
   11,550,000` base units (`0.11550000` FBT). This residual is caused by
   integer truncation at each halving; total supply is nonnegative and less
   than maximum supply.
8. The calculated values match the source constants
   `PRODUCTION_FAIRBIT_MAX_MONEY = 21'000'000'000'000'000`,
   `PRODUCTION_FAIRBIT_INITIAL_SUBSIDY = 10'000'000'000`,
   `PRODUCTION_FAIRBIT_HALVING_INTERVAL = 1'050'000`,
   `PRODUCTION_FAIRBIT_TOTAL_ISSUANCE = 20'999'999'988'450'000` and
   `PRODUCTION_FAIRBIT_ROUNDING_RESIDUAL = 11'550'000` (and the
   `static_assert`s that enforce the same relationships). The arithmetic
   verification passed.
9. Provisional cross-check (independent of production values): 500 FBT =
   `50,000,000,000` base units; interval `210,000`; 36 nonzero eras; total
   `20,999,999,996,850,000`; residual `3,150,000`; last nonzero height
   `7,560,000`; first zero height `7,560,001`. These match the provisional
   profile test and remain distinct from the production values (1,050,000
   versus 210,000 interval, 100 versus 500 FBT initial subsidy, 600 seconds
   provisional spacing, and no production chain name or 60-second production
   spacing).

### A.6 Source quality review

The source review found no unresolved in-scope defect.

- **Scope and preservation:** only the authorized production-prefixed
  constants/helpers and eight new tests were added to
  `src/test/monetary_tests.cpp`. The original ten tests remain unchanged:
  removing only the inserted helper block and eight new tests from the final
  file reconstructs the baseline file hash
  `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37`
  (624 lines, 29,169 bytes), as recorded in the original report, and the
  final file hash remained
  `38f3a47c72d011ce13bea720e4d7f02a3f1165d51814cc43cfb65e12aeef32e6`
  throughout this exercise.
- **Naming clarity and separation:** `PRODUCTION_FAIRBIT_*` constants,
  `ProductionFairbitRules()` and `ProductionFairbitParams()` are distinct
  from the pre-existing provisional `FAIRBIT_*` constants and `FairbitRules()`.
  Comments explicitly label the production rules as synthetic and do not
  create or select a production chain. The provisional preservation test
  asserts the existing 500 FBT/210,000-block/600-second profile and asserts
  inequality with production values; production tests do not silently depend
  on provisional network settings.
- **Helper reuse and duplicate logic:** `ProductionFairbitRules()` is reused
  across the production tests; `ProductionFairbitParams()` is reused for
  `GetMonetaryRules()` and `GetBlockSubsidy()` comparisons; `MakeTx()` is
  reused for boundary transactions. Local lambdas in the input/fee and
  `GetValueOut` tests are intentional independent boundary helpers and use no
  shared mutable state. No unrelated refactoring or production edits exist.
- **Integer types and overflow/underflow:** values use `CAmount` (`int64_t`)
  with literals within range; maximum supply `21,000,000,000,000,000` and total
  issuance `20,999,999,988,450,000` are far below `INT64_MAX`
  (`9,223,372,036,854,775,807`). Three maximum-value outputs (~6.3e16) fit in
  `int64_t`; 500 maximum-value inputs (~1.05e19) intentionally exceed the
  aggregate range and are rejected by the pre-addition guard. Height
  calculations `34 * 1,050,000 = 35,700,000` fit in `int`; `INT_MIN`/`INT_MAX`
  height checks do not rely on signed overflow. No underflow is used to create
  invalid values in the new test expectations.
- **Signed/unsigned comparisons:** the era loop uses `size_t` for the array and
  casts the era index to `int` for height arithmetic after the bounded loop;
  the input loop uses `uint32_t`; comparisons such as `era_subsidies.size()`
  versus `34U` are type-appropriate. No compiler warnings were observed.
- **Boundary coverage and assertion quality:** new tests cover zero and 1-satoshi
  outputs/inputs, exact maximum, maximum + 1, split outputs, multiple
  maximum-value outputs, negative values, extreme heights, 500-input aggregate
  rejection, fee parsing/`AmountFromValue`/`ParseFeeRate` boundaries, signing
  limits, Bitcoin regression preservation and provisional separation.
  `BOOST_REQUIRE` is used before dereferencing optionals/containers, reject
  reasons are checked, and exception messages are checked for `GetValueOut`.
  Tests assert independent literals and vectors rather than only comparing a
  helper with itself, and also compare `GetBlockSubsidy()` against the
  production rules.
- **Fixtures and test independence:** each test constructs fresh synthetic
  rules/params; only the parsing/signing test uses `BasicTestingSetup`, which
  is required for ECC key operations. The provisional profile test creates
  parameters with a local `ArgsManager` and does not mutate global chain
  selection. The tests do not depend on test execution order.
- **Comments and dependencies:** comments are accurate and do not claim
  production chain wiring. The change uses existing includes and test helpers; no
  new production dependency or configuration change was introduced.
- **Known scope limitation, not an in-scope defect:** the synthetic production
  helper does not set a 60-second production target spacing and no production
  Fairbit chain type exists; this is consistent with Stage 1 test-only scope
  and the documented limitations in Sections 21–22. Stage 2 remains required
  for production chain wiring.

### A.7 Failures, corrections and retest evidence

- During this autonomous verification exercise: **0 build failures, 0 test
  failures, 0 corrections and 0 retests required**. All three complete cycles
  passed against the unchanged final source state.
- Original Stage 1 intermediate failures (not later-cycle failures): new test 6
  failed twice during original development, as already recorded in the
  original report (Sections 1, 10.3 and 17.6):
  1. memory access violation at `key.Set(...)` because `BasicTestingSetup` was
     missing; corrected by using the fixture; rebuilt and retested;
  2. assertion expecting `Input amount out of range` for a negative `Coin`
     failed because `Coin{-1}` is treated as null/spent first; the invalid
     negative-coin `SignTransaction` sub-check was removed while negative
     signing remains covered by `MutableTransactionSignatureCreator`; rebuilt
     and retested.
  These original failures remain recorded as FAIL in the original evidence
  history; they were not hidden, duplicated into this section as new failures,
  or retroactively timestamped. The final Stage 1 rerun and all 24 individual
  autonomous executions passed.
- No production behavior was modified to make any test pass. No unauthorized
  correction was made. No discrepancy between the approved production
  specification and the tested synthetic rules was found.

### A.8 Remaining limitations

1. **Incremental builds only in this exercise.** All three autonomous build
   commands exited 0, but because the target was unchanged they reported the
   existing target as built and did not invoke compiler/linker or change the
   binary. A clean rebuild was not performed because cleanup, reconfiguration,
   cache deletion and destructive operations were prohibited. Compilation and
   linking evidence for the final binary remains the original Stage 1 build
   history and the unchanged verified binary hash.
2. **Synthetic production rules only.** Tests use synthetic
   `Consensus::MonetaryRules` / `Consensus::Params`; no production
   `ChainType::FAIRBIT`, genesis configuration, production chain wiring or
   production 60-second spacing exists. Passing these tests does not prove
   production chain integration or production readiness.
3. **Conditional/unavailable testing remains unchanged.** Fee-rounding, PoW,
   sighash, block validation, txvalidation, miner, script, RPC and wallet suites
   were NOT RUN; the full 160-entry CTest was NOT RUN; five auxiliary CTest
   entries have missing executables (NOT AVAILABLE); GUI, IPC, fuzz and
   benchmark targets are disabled in the existing configuration; functional
   tests were NOT RUN. No missing executable or unavailable suite is reported as
   PASS.
4. **Build-generated artifacts:** ignored files under `build/` may change due to
   authorized builds/tests and were distinguished from source preservation;
   CMake configuration was not modified or reconfigured.
5. **Stage boundary remains in force.** Stage 2, production monetary
   implementation, production chain identity, genesis configuration, consensus
   activation, production parameters, mainnet launch and production readiness
   claims remain NOT AUTHORIZED / NOT ESTABLISHED.

### A.9 Enhanced verification summary

| Item | Result |
|---|---|
| Overall verdict for this independent verification | PASS within authorized Stage 1 test-only scope |
| Consecutive complete successful verification cycles | 3 of 3 |
| Autonomous build attempts / exit-0 results | 3 / 3 (incremental up-to-date checks; no recompile required) |
| Individual new-test executions | 24 / 24 PASS (8 tests × 3 cycles; 1/1 selected each run) |
| Full monetary suite each cycle | Direct 18/18 PASS, exit 0; CTest #70 1/1 PASS, exit 0 |
| Fairbit suite each cycle | Direct 5/5 PASS, exit 0; CTest #71 1/1 PASS, exit 0 |
| `amount_tests` each cycle | CTest #8 1/1 PASS; direct 4/4 PASS; exit 0 |
| `compress_tests` each cycle | CTest #41 1/1 PASS; direct 6/6 PASS; exit 0 |
| `transaction_tests` each cycle | CTest #120 1/1 PASS; direct 16/16 PASS; exit 0 |
| `validation_tests` each cycle | CTest #142 1/1 PASS; direct 5/5 PASS; exit 0 |
| Independent integer arithmetic | PASS; 34 nonzero eras; total 20,999,999,988,450,000; residual 11,550,000; last nonzero 35,700,000; first zero 35,700,001 |
| Test enumeration | PASS; monetary 18, Fairbit 5, eight new names exactly once |
| Source integrity | PASS; target hash unchanged; original ten tests reconstructed baseline hash preserved |
| Repository preservation | PASS; 3,021 tracked hashes, 70 other untracked hashes, `.save`, root file `5`, branch/HEAD/remotes/staged state and untracked target/report status preserved |
| Failures during autonomous exercise / corrections | 0 / 0 |
| Updated report path | `fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md` |
| Stage 2 authorization | **NOT AUTHORIZED** |
| Production implementation / production readiness | **NOT AUTHORIZED / NOT ESTABLISHED** |
