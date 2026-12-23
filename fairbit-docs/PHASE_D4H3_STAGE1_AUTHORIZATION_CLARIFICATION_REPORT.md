# FAIRBIT — PHASE D.4H.3 STAGE 1 AUTHORIZATION CLARIFICATION AND BASELINE PRESERVATION READINESS AUDIT

Date: 2026-12-19
Phase: D.4H.3
Mode: Read-only repository inspection, authorization clarification and documentation
Implementation authorization: **NOT GRANTED**
Build authorization: **NOT GRANTED**
Test execution authorization: **NOT GRANTED**
Required output: Exactly one new Markdown report
Status: **OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED**

---

## 1. Executive Summary and Recommendation

This report resolves the remaining authorization and repository-preservation
ambiguities found in the Phase D.4H.1 and D.4H.2 reports. It does not implement
tests, modify source, build anything, run tests, or authorize Stage 1.

Main conclusions:

1. The repository is in the expected baseline state.
   - Branch: `fairbit`.
   - HEAD: `f0ab1465925dae3a0bac3953e0a67793571cd4d0`.
   - Modified tracked files: **82**.
   - Tracked diff stat: **82 files changed, 678 insertions(+), 189 deletions(-)**.
   - Staged changes: **0**.
   - Untracked porcelain entries: **66**.
   - Untracked paths with `-uall`: **69**.
   - `git diff --check`: exit **0**.
   - Root-level file `5`: present, **0 bytes**, mtime **1797513982**.
   - D.4H.1 and D.4H.2 reports: present and untracked.
   - D.4H.3 report before this phase: absent.
2. The current baseline matches the post-creation state of D.4H.2. The counts
   differ from historical references only by the reports created by D.4H.1 and
   D.4H.2.
3. `src/test/monetary_tests.cpp` **exists and is untracked**.
   - `git status --short -- src/test/monetary_tests.cpp` prints
     `?? src/test/monetary_tests.cpp`.
   - `git ls-files --error-unmatch src/test/monetary_tests.cpp` prints a
     pathspec error to stderr and no path to stdout.
   - In the tested Git version (2.43.0), this command was observed to return
     exit code 0 even with the pathspec error. The tracking determination is
     therefore based on stdout and on `git status --short`, not on the exit code
     alone.
   - The file is 624 lines, 29,169 bytes, sha256
     `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37`,
     mtime 2026-12-17 14:07:40. It must remain untracked.
   - The supplied owner terminal evidence agrees with the current tracking
     state.
4. **G1-01 is clarified.** Production-schedule tests must use production values
   (100 FBT, 1,050,000 blocks, 210,000,000 FBT maximum, Interpretation A).
   Proposed Test 8 is a provisional-profile preservation test and must use the
   existing provisional test-network values (500 FBT, 210,000 blocks, 600
   seconds, 210,000,000 FBT maximum). The two profiles must remain visibly
   distinct.
5. **G1-10 is made objective.** The current CTest inventory has 160 entries:
   155 registered in `build/src/test/CTestTestfile.cmake` and 5 auxiliary
   entries whose executables are missing. `test_bitcoin` exists and enumerates
   `monetary_tests` with 10 cases and `fairbit_tests` with 5 cases. Stage 1
   mandatory suites and conditional/optional suites are classified in Sections
   14–16.
6. The eight proposed tests have no blocking compile-time technical defect.
   The 500-input test genuinely exercises the pre-addition aggregate guard in
   `Consensus::CheckTxInputs`. One limitation must be stated clearly: the
   proposed production tests use synthetic `Consensus::MonetaryRules` and
   synthetic `Consensus::Params`; they do **not** prove production chain wiring,
   because no production `ChainType::FAIRBIT` exists.
7. The intended future Stage 1 completion report path
   `fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md` does not
   exist. It is designated for future Stage 1 work and is **not** created by
   this phase.
8. **Readiness verdict:** the Stage 1 package is **READY TO RECEIVE OWNER
   AUTHORIZATION** after the clarifications in this report. Stage 1 remains
   **NOT AUTHORIZED**. Stage 2 and production implementation remain separately
   unauthorized. Production readiness is **NOT ESTABLISHED**.

No approval is granted by this report. No file other than this report was
created or changed. No build or test case was run.

---

## 2. Phase Identity and Authorization Boundary

### 2.1 Phase identity

| Item | Value |
|---|---|
| Phase | D.4H.3 |
| Report path | `fairbit-docs/PHASE_D4H3_STAGE1_AUTHORIZATION_CLARIFICATION_REPORT.md` |
| Repository | `/home/fairbitdev/projects/fairbit` |
| Branch expected | `fairbit` |
| Mode | Read-only inspection and documentation |
| Implementation authorization | NOT GRANTED |
| Build authorization | NOT GRANTED |
| Test execution authorization | NOT GRANTED |

### 2.2 What this phase may do

- Inspect repository state, source, tests, build metadata and historical
  reports read-only.
- Verify the tracking status of `src/test/monetary_tests.cpp`.
- Capture and compare the current baseline with the D.4H.2 baseline.
- Clarify G1-01 and G1-10.
- Design the baseline-relative preservation method for future Stage 1.
- Designate the future Stage 1 completion report path.
- Prepare an exact proposed owner authorization statement.
- Create exactly one new report: this D.4H.3 report.

### 2.3 What this phase must not do

- Modify source code, tests, build configuration or historical reports.
- Run builds or execute test cases.
- Stage, commit, push, reset, clean, stash, checkout, switch or restore.
- Modify existing tracked or untracked files.
- Delete or assume disposable any existing untracked file.
- Approve Stage 1, Stage 2 or production implementation.
- Claim production readiness.

### 2.4 Technical readiness versus authorization

| Concept | Meaning | Current state |
|---|---|---|
| Technical readiness | Proposed Stage 1 work is defined, scoped, and supported by existing APIs and build metadata | READY |
| Readiness to receive authorization | The owner can authorize a precise, limited, safe scope | READY |
| Actual owner authorization | Explicit owner approval of Stage 1 | **NOT GRANTED** |
| Production implementation authorization | Permission to implement production monetary behavior | **NOT GRANTED** |
| Stage 2 authorization | Permission for later consensus/block-level tests | **NOT GRANTED** |

The existence of this report is not authorization. A later explicit owner
statement is required before any Stage 1 edit, build or test run.

---

## 3. Repository Identity Verification

Commands were run in WSL Ubuntu-24.04 from
`/home/fairbitdev/projects/fairbit`:

```text
pwd
git rev-parse --show-toplevel
git branch --show-current
git rev-parse HEAD
git remote -v
```

Observed results:

| Check | Observed result |
|---|---|
| `pwd` | `/home/fairbitdev/projects/fairbit` |
| `git rev-parse --show-toplevel` | `/home/fairbitdev/projects/fairbit` |
| `git branch --show-current` | `fairbit` |
| `git rev-parse HEAD` | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| `origin` fetch | `https://github.com/mindweaverraw/fairbit.git` |
| `origin` push | `https://github.com/mindweaverraw/fairbit.git` |
| `upstream` fetch | `https://github.com/bitcoin/bitcoin.git` |
| `upstream` push | `https://github.com/bitcoin/bitcoin.git` |

Expected identity is preserved: branch `fairbit`, expected HEAD, origin
configuration unchanged. An additional `upstream` remote exists and was
observed; it was not present in the summarized D.4H.2 origin line, but it is
part of the current repository configuration and was not changed by this phase.

---

## 4. Current Git Baseline

Measured at the start of Phase D.4H.3:

| Item | Measured value |
|---|---|
| Modified tracked files | **82** |
| Staged files | **0** |
| Tracked diff stat | **82 files changed, 678 insertions(+), 189 deletions(-)** |
| `git diff --cached --stat` | empty |
| `git diff --check` | exit **0**, no output |
| Untracked porcelain entries | **66** |
| Untracked paths with `-uall` | **69** |
| Root-level file `5` | present, **0 bytes**, mtime **1797513982** |
| D.4H.1 report | present, untracked, 84,058 bytes |
| D.4H.2 report | present, untracked, 82,650 bytes |
| D.4H.3 target report before this phase | absent |
| Stage 1 completion report path | absent |
| `src/test/monetary_tests.cpp` | untracked (`??`), 624 lines, 29,169 bytes, mtime 2026-12-17 14:07:40 |
| `src/test/fairbit_tests.cpp` | untracked (`??`), 382 lines, 19,979 bytes, mtime 2026-12-17 09:26:01 |
| `build/bin/test_bitcoin` | present, 649,193,288 bytes, mtime 2026-12-18 09:11:50 |
| Build generator | Unix Makefiles (`build/CMakeCache.txt`) |
| `BUILD_TESTS` | ON |
| `BUILD_GUI` | OFF |
| `ENABLE_IPC` | OFF |
| `BUILD_FUZZ_BINARY` | OFF |
| `BUILD_BENCH` | OFF |

No unexpected repository state was found. No operation changed branches, HEAD,
staged state or tracked files. The only new repository file after this phase is
this report (verified in Section 23).

### 4.1 Current untracked entries

`git status --short` reports 82 modified tracked files and 66 untracked entries.
The untracked entries include:

- root file `5`;
- the `fairbit-docs/` reports, including D.4H.1 and D.4H.2;
- `fairbit-docs/research/*`;
- `src/consensus/monetary.h`;
- `src/test/fairbit_tests.cpp`;
- `src/test/monetary_tests.cpp`;
- `test/functional/feature_fairbit_regtest.py`;
- `test/functional/feature_fairbit_testnet.py`.

`git status --short -uall` reports 69 untracked paths. The difference of 3
between 66 entries and 69 paths comes from expanded untracked directories or
untracked directory entries, consistent with the D.4H.2 baseline ratio of
65/68. No untracked file was changed.

### 4.2 Historical comparison summary

| State | Modified tracked | Staged | Untracked porcelain | Untracked `-uall` |
|---|---:|---:|---:|---:|
| D.4H.1 start | 82 | 0 | 64 | 67 |
| D.4H.2 start (after D.4H.1 report) | 82 | 0 | 65 | 68 |
| D.4H.2 baseline recorded in report | 82 | 0 | 65 | 68 |
| D.4H.2 post-report state | 82 | 0 | 66 | 69 |
| D.4H.3 start (current) | 82 | 0 | 66 | 69 |

The current 66/69 equals the D.4H.2 post-report state. The +1 difference from
D.4H.2's recorded 65/68 is the D.4H.2 report itself, which was created after
the D.4H.2 baseline measurement. The +1 from D.4H.1's 64/67 to D.4H.2's 65/68
is the D.4H.1 report. No other count difference is present.

---

## 5. Historical D.4H.2 Baseline Reconciliation

D.4H.2 recorded:

- branch `fairbit`;
- HEAD `f0ab1465925dae3a0bac3953e0a67793571cd4d0`;
- origin `https://github.com/mindweaverraw/fairbit.git`;
- 82 modified tracked files;
- 678 insertions and 189 deletions;
- 0 staged;
- 65 untracked porcelain entries and 68 with `-uall`;
- `git diff --check` exit 0;
- root file `5` size 0, mtime 1797513982;
- D.4H.1 report untracked.

Current state matches every item. The only count difference is fully explained
by the creation of the D.4H.2 report in that phase. No source, test, build
configuration or existing report was changed after D.4H.2. The file
`src/test/monetary_tests.cpp` keeps the same size (29,169 bytes), line count
(624), mtime and content hash recorded in D.4H.2. `build/bin/test_bitcoin`
keeps the same size and mtime. Root file `5` keeps the same size and mtime.

Historical documentation discrepancies already recorded in D.4H.2 remain
unchanged historical records:

- D.4E still shows pending rows for D4D-002A, D4D-002B and D4D-003, while D.4F
  records all four as owner approved. D.4F is the controlling consolidated
  record.
- D.4F lines 156–157 contain an incorrect residual derivation. The approved
  total (20,999,999,988,450,000 satoshis) and residual (11,550,000 satoshis)
  remain correct.
- D.4H.1 says the test file was inspected at lines 1–662; the file has 624
  lines. The test names and line locations are otherwise correct.

These are documentation issues only. They do not change the approved monetary
specification and do not block Stage 1. No historical report was edited.

---

## 6. `src/test/monetary_tests.cpp` Tracking Status

### 6.1 Commands and exact observed output

Run from `/home/fairbitdev/projects/fairbit`:

```bash
git ls-files --error-unmatch src/test/monetary_tests.cpp
git status --short -- src/test/monetary_tests.cpp
```

Observed result:

```text
$ git ls-files --error-unmatch src/test/monetary_tests.cpp
error: pathspec 'src/test/monetary_tests.cpp' did not match any file(s) known to git
Did you forget to 'git add'?

$ git status --short -- src/test/monetary_tests.cpp
?? src/test/monetary_tests.cpp
```

Additional isolated check:

- stdout of `git ls-files --error-unmatch` was empty;
- stderr contained the pathspec error shown above;
- observed exit code was `0` in this environment with Git 2.43.0;
- the same behavior was observed for a deliberately missing path, while a
  known tracked path returned stdout and exit 0.

Therefore the exit code alone is not a reliable indicator in this environment.
The reliable evidence is:

1. `src/test/monetary_tests.cpp` is **not present in the Git index / tracked
   file list** (no stdout from `git ls-files`);
2. `git status --short -- src/test/monetary_tests.cpp` returns
   `?? src/test/monetary_tests.cpp`, which means **untracked**.

### 6.2 File inspection

| Property | Value |
|---|---|
| Path | `src/test/monetary_tests.cpp` |
| Exists | Yes |
| Tracked | **No** |
| Git status | `??` (untracked) |
| Lines | 624 |
| Size | 29,169 bytes |
| mtime | 2026-12-17 14:07:40.436172133 +0100 |
| sha256 | `f324e01fce6f6ea70a6174aff6b7ce1c1e39e56e96bbb5bd5f15c1fd27d1af37` |
| Suite | `BOOST_AUTO_TEST_SUITE(monetary_tests)` at line 88; ends line 624 |
| Registered cases | 10 (8 `BOOST_AUTO_TEST_CASE` + 2 `BOOST_FIXTURE_TEST_CASE`) |

The file exists and contains the existing 10 monetary tests. It is the only
file proposed for Stage 1 test additions.

---

## 7. Owner-Supplied Terminal Evidence

The owner supplied this output:

```text
fairbitdev@DESKTOP-2FIHG8G:~/projects/fairbit$ git ls-files --error-unmatch src/test/monetary_tests.cpp
git status --short -- src/test/monetary_tests.cpp
error: pathspec 'src/test/monetary_tests.cpp' did not match any file(s) known to git
Did you forget to 'git add'?
?? src/test/monetary_tests.cpp
fairbitdev@DESKTOP-2FIHG8G:~/projects/fairbit$
```

This establishes that, at the time of the supplied output:

- `src/test/monetary_tests.cpp` exists;
- it is not tracked by Git;
- it is already an untracked file;
- it must not be staged;
- its untracked status must be preserved.

Independent verification in this phase gives the same result: the pathspec
error appears, no tracked path is returned, and `git status --short` shows
`?? src/test/monetary_tests.cpp`. There is **no discrepancy** between the
supplied evidence and the current state.

---

## 8. Existing Untracked File Preservation Requirements

`src/test/monetary_tests.cpp` is an existing untracked file with existing user
work. It is not disposable. Future Stage 1 authorization must distinguish four
separate concepts:

1. **The existing untracked file.** It already exists in the working tree, is
   not tracked by Git, and belongs to the user's pre-existing work. It must not
   be deleted, replaced, recreated from scratch, renamed, staged, or overwritten
   as an unrelated file.
2. **The narrowly authorized future modification.** If the owner explicitly
   authorizes Stage 1, OpenCode may modify that existing file only by adding the
   eight proposed test cases and only the local constants/helpers strictly
   required by those tests. The existing 10 test cases must remain intact.
3. **The requirement that the file remain untracked.** After Stage 1, the file
   must still be untracked and must still appear as `??` in
   `git status --short -- src/test/monetary_tests.cpp`.
4. **The prohibition on staging or committing.** No `git add`, `git rm`,
   `git commit`, `git push` or equivalent operation is permitted. The file must
   not enter the index.

Stage 1 authorization must not imply permission to create a replacement file,
stage the file, commit it, change its path, or alter unrelated files. If the
file is missing or changed unexpectedly before Stage 1 starts, Stage 1 must
stop and report the discrepancy.

Existing untracked files other than `src/test/monetary_tests.cpp` must remain
byte-for-byte unchanged and must not be deleted or staged.

---

## 9. Baseline-Relative Preservation Method

### 9.1 Why comparison only against HEAD is insufficient

The repository already has 82 modified tracked files and 66 untracked entries
(69 paths with `-uall`) before Stage 1. Comparing the post-Stage-1 repository
only with HEAD would show all pre-existing changes and would not prove that
Stage 1 changed only its authorized file. The correct comparison is
**current state versus a captured pre-Stage-1 baseline**, not only versus HEAD.

### 9.2 Required baseline capture before future Stage 1

Immediately before any future Stage 1 edit, capture the baseline outside the
repository in a uniquely named temporary directory, for example under the
system temporary directory. Do not place baseline files in the repository.

The baseline must include:

1. Full Git status using porcelain v1 with all untracked files:
   `git status --porcelain=v1 -uall`.
2. Current branch and HEAD:
   `git branch --show-current`, `git rev-parse HEAD`, and remote configuration.
3. Existing staged diff: `git diff --cached --binary` and
   `git diff --cached --stat`.
4. Existing unstaged tracked diff: `git diff --binary` and
   `git diff --stat` (or per-file hashes and diff).
5. Complete inventory of all tracked file paths and their content hashes.
6. Complete inventory of all existing untracked file paths and their content
   hashes, including root file `5` and all existing reports.
7. Initial content hash of `src/test/monetary_tests.cpp`.
8. Initial Git tracking status of `src/test/monetary_tests.cpp`
   (`git status --short -- src/test/monetary_tests.cpp` and index membership).
9. Current build-directory state relevant to later build-artifact reporting:
   size, mtime and hash of `build/bin/test_bitcoin`, key object files if
   practical, and build configuration (`build/CMakeCache.txt` settings and
   generator). This permits separating authorized build outputs from source
   changes.

The baseline must also record root file `5` size/mtime/hash and confirm that D.4H
reports remain untracked. This D.4H.3 phase does not create that temporary
baseline; it is a specification for future Stage 1.

### 9.3 Required post-Stage-1 comparison

After future Stage 1 work, compare the repository with the captured baseline:

- Every pre-existing tracked file hash must remain identical to the baseline.
  This must include all 82 pre-existing modified tracked files; their content
  must match the pre-Stage-1 content hashes, not merely match HEAD.
- Every pre-existing untracked file hash must remain identical, except the one
  explicitly authorized target `src/test/monetary_tests.cpp`.
- No new unrelated untracked files may exist. The only new repository file
  allowed after Stage 1 is the single designated Stage 1 completion report if
  authorized.
- No unexpected staged changes may exist. Existing staged state (currently 0)
  must be preserved exactly.
- `src/test/monetary_tests.cpp` must remain untracked (`??`) and unchanged in
  path.
- Changes to `src/test/monetary_tests.cpp`, relative to its captured baseline
  hash, must be limited to the eight authorized test additions and explicitly
  authorized local constants/helpers. The existing 10 test cases must remain
  intact.
- No production source, test configuration, build configuration, documentation
  other than the one Stage 1 report, or unrelated file may be modified.
- Build-generated or ignored files under the existing build directory must be
  inventoried separately and reported as build artifacts. They must not be
  silently treated as source changes.
- Branch, HEAD, remotes and user work must match the baseline.

If any pre-existing file changes unexpectedly, Stage 1 must stop immediately
and report the discrepancy. It must not automatically restore or delete
anything.

This baseline-relative comparison distinguishes authorized Stage 1 changes from
the repository's 82 pre-existing modified tracked files because all 82 files
must match their captured pre-existing hashes. A file is considered changed by
Stage 1 only if its hash or status differs from the captured baseline.

---

## 10. Approved Production Monetary Specification

Controlling record:
`fairbit-docs/PHASE_D4F_CONSOLIDATED_OWNER_MONETARY_APPROVAL_AND_IMPLEMENTATION_READINESS_AUDIT.md`,
with the earlier decision records as supporting history. All decisions remain
**OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED**.

| Decision | Subject | Approved value |
|---|---|---|
| D4D-001 | Subsidy height convention | Interpretation A: `height <= 0` gives subsidy 0; for `height >= 1`, `era = (height - 1) / 1,050,000`; subsidy = `10,000,000,000 >> era` satoshis |
| D4D-002A | Maximum supply | 210,000,000 FBT = 21,000,000,000,000,000 satoshis; 1 FBT = 100,000,000 satoshis; 8 decimals |
| D4D-002B | Validation architecture | Option 2: preserve global Bitcoin `MAX_MONEY` and global Bitcoin behavior; enforce Fairbit's approved maximum through chain-specific `Consensus::MonetaryRules`; keep chain context |
| D4D-003 | Test-network disposition | Option A: preserve the existing provisional test-network profile separately (500 FBT, 210,000 blocks, 600 seconds); it is not production policy |
| Phase C / D4B | Production parameters | 100 FBT initial subsidy; 1,050,000-block halving interval; 60-second target spacing; 210,000,000 FBT maximum; zero genesis reward; no premine; integer-only right shift; downward rounding; residual unissued |

The production arithmetic is verified as:

- First production subsidy (height 1): 100 FBT = 10,000,000,000 satoshis.
- First halving block: 1,050,001 (era 1).
- First halved subsidy: 50 FBT = 5,000,000,000 satoshis.
- Era 33 subsidy: 1 satoshi.
- Last nonzero subsidy block: 35,700,000.
- First zero subsidy block: 35,700,001.
- Total scheduled issuance: 20,999,999,988,450,000 satoshis
  (= 209,999,999.8845 FBT).
- Residual below 210,000,000 FBT: 11,550,000 satoshis (= 0.1155 FBT).
- Nonzero eras: 34 (eras 0 through 33).

The formula uses integer right shift only. No floating point is allowed.

**Stage 1 tests are not authorization to implement production monetary
behavior.** Adding tests that assert these values does not implement a
production chain, production consensus wiring, genesis, activation, difficulty
or production release. No production source file is modified by Stage 1.

---

## 11. Separate Provisional Test-Network Profile

The existing Fairbit test chains are provisional and are preserved separately.
This profile is not production policy.

| Parameter | Provisional test profile | Source |
|---|---:|---|
| Initial subsidy | 500 FBT = 50,000,000,000 satoshis | `src/kernel/chainparams.cpp` (FairbitTestNetParams, FairbitRegTestParams) |
| Halving interval | 210,000 blocks | same |
| Target spacing | 600 seconds (`nPowTargetSpacing = 10 * 60`) | same |
| Maximum supply | 210,000,000 FBT = 21,000,000,000,000,000 satoshis | same |
| Schedule | `FAIRBIT_ELIGIBLE_BLOCKS` (Interpretation A code path) | same |
| Nonzero eras | 36 (eras 0–35) | existing provisional tests |
| Last nonzero height | 7,560,000 | existing tests |
| First zero height | 7,560,001 | existing tests |
| Total provisional issuance | 20,999,999,996,850,000 satoshis | existing tests |
| Provisional residual | 3,150,000 satoshis | existing tests |

Comparison:

| Parameter | Approved production | Provisional test profile |
|---|---:|---:|
| Initial subsidy | 100 FBT | 500 FBT |
| Halving interval | 1,050,000 blocks | 210,000 blocks |
| Target spacing | 60 seconds | 600 seconds |
| Maximum supply | 210,000,000 FBT | 210,000,000 FBT |
| Schedule | Interpretation A | Interpretation A |
| Nonzero eras | 34 | 36 |

`src/util/chaintype.h` contains `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`,
`TESTNET4`, `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST`. There is **no production
`ChainType::FAIRBIT`**. `src/kernel/chainparams.cpp` has no production Fairbit
chain class. The production 60-second spacing is not implemented in the
current chain parameters. Stage 1 must not add it or change provisional values.

---

## 12. G1-01 Clarified Acceptance Wording

D.4H.2 contains wording that can be read as requiring every new test to use
production monetary values. That reading is incorrect because proposed Test 8
is specifically a provisional-profile preservation test. The clarified
requirement is:

**Production-schedule tests (Tests 1–6 and Bitcoin regression Test 7 where
production rules are used):**

- Use only the owner-approved production monetary specification.
- Initial subsidy: 100 FBT = 10,000,000,000 satoshis.
- Halving interval: 1,050,000 blocks.
- Target block spacing: 60 seconds, where relevant to the test; note that no
  production chain parameter exists, so spacing is not asserted as production
  chain state in Stage 1.
- Maximum supply: 210,000,000 FBT = 21,000,000,000,000,000 satoshis.
- Interpretation A: `era = (height - 1) / 1,050,000` for `height >= 1`;
  `height <= 0` gives 0.
- Subsidy: `10,000,000,000 >> era` satoshis.
- Expected total: 20,999,999,988,450,000 satoshis.
- Expected residual: 11,550,000 satoshis.

**Provisional-profile preservation test (Test 8):**

- Explicitly asserts the existing provisional test-network configuration.
- Initial subsidy: 500 FBT = 50,000,000,000 satoshis.
- Halving interval: 210,000 blocks.
- Target block spacing: 600 seconds.
- Maximum supply: 210,000,000 FBT.
- Schedule: `FAIRBIT_ELIGIBLE_BLOCKS`.
- The provisional schedule remains separate from production policy.

**Clarified G1-01 acceptance rule:**

1. Production tests must use production expectations.
2. The provisional-preservation test must use provisional expectations.
3. No test may substitute provisional values for production values or
   production values for provisional values.
4. The suite must demonstrate that the two profiles remain distinct.
5. The labels and constants must make the distinction clear in the source diff.

---

## 13. Eight Proposed Test Cases and Their Dependencies

All eight proposed tests are additions to the existing untracked file
`src/test/monetary_tests.cpp`, inside the existing `monetary_tests` suite.
Proposed local constants and helpers:

- `PRODUCTION_FAIRBIT_MAX_MONEY = 210'000'000 * COIN = 21'000'000'000'000'000`
- `PRODUCTION_FAIRBIT_INITIAL_SUBSIDY = 100 * COIN = 10'000'000'000`
- `PRODUCTION_FAIRBIT_HALVING_INTERVAL = 1'050'000`
- `PRODUCTION_FAIRBIT_TOTAL_ISSUANCE = 20'999'999'988'450'000`
- `PRODUCTION_FAIRBIT_ROUNDING_RESIDUAL = 11'550'000`
- `ProductionFairbitRules()` returning a synthetic `Consensus::MonetaryRules`
  with the production values and `Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS`.
- `ProductionFairbitParams()` returning a synthetic `Consensus::Params` with the
  production fields and Bitcoin defaults otherwise.

No other file is needed. No existing test case is removed, renamed or weakened.

| # | Test name | Intended coverage | Unresolved technical dependency |
|---:|---|---|---|
| 1 | `production_fairbit_rules_and_range` | Production rules object validity; `MoneyRange` at 0, 1, Bitcoin max, Bitcoin max+1, Fairbit max, Fairbit max+1, negative; `Params::GetMonetaryRules` agreement; global Bitcoin `MAX_MONEY` and global `MoneyRange` unchanged | None for compilation. Uses synthetic `Consensus::MonetaryRules` and synthetic `Consensus::Params`; does not test production chain wiring. |
| 2 | `production_fairbit_subsidy_vectors` | Heights <= 0 and INT_MIN -> 0; height 1 and 1,050,000 -> 100 FBT; 1,050,001 and 2,100,000 -> 50 FBT; 2,100,001 -> 25 FBT; 34,650,001 and 35,700,000 -> 1 satoshi; 35,700,001 and INT_MAX -> 0; all 34 era endpoints; total; residual; `GetBlockSubsidy` agreement with `GetSubsidy` | None. Calls real `MonetaryRules::GetSubsidy` and `GetBlockSubsidy` with synthetic production params. Does not prove a production chain exists. |
| 3 | `production_fairbit_transaction_boundaries` | Zero and 1-satoshi outputs; exact Fairbit max; Fairbit max+1 rejected as `bad-txns-vout-toolarge`; split outputs summing to max accepted; sum max+1 rejected as `bad-txns-txouttotal-toolarge`; three max outputs rejected; negative rejected as `bad-txns-vout-negative`; Bitcoin rules reject Fairbit-above-Bitcoin amounts | None. Calls real `CheckTransaction(tx, state, money)` with production rules and Bitcoin rules; not production chain wiring. |
| 4 | `production_fairbit_get_value_out_boundaries` | Exact totals within limit; max accepted; max-1 and max+1 boundaries; aggregate overflow; negative; exception message `GetValueOut: value out of range` | None. Calls real `CTransaction::GetValueOut(max_money)`. |
| 5 | `production_fairbit_input_and_fee_boundaries` | 1-satoshi and max inputs; fee equal to max accepted; max+1 input rejected as `bad-txns-inputvalues-outofrange`; inputs below outputs rejected as `bad-txns-in-belowout`; 500 max inputs rejected by aggregate overflow guard; Bitcoin rules reject Fairbit-only input | None. Calls real `Consensus::CheckTxInputs` with `CCoinsViewCache`. Note: `CheckTxInputs` assumes output checks ran first; tests must use outputs within range or document the contract. |
| 6 | `production_fairbit_parsing_and_signing_limits` | Chain-aware parsing and signing accept up to Fairbit max, reject above and negative; single-argument `ParseMoney`, default `AmountFromValue`/`ParseFeeRate`/signing retain Bitcoin `MAX_MONEY`; no global default change | None. Calls real chain-aware overloads and signing APIs with explicit production max. It does **not** exercise chain parameters or production chain wiring; the existing `chain_aware_fee_argument_parsing` test uses the provisional testnet chain. |
| 7 | `bitcoin_monetary_regression_preserved` | `MAX_MONEY == 2'100'000'000'000'000`; global `MoneyRange` at max and max+1; `BitcoinMonetaryRules` fields; Bitcoin subsidy at heights 0, 210,000, 6,930,000 = 50, 25, 0 COIN; Bitcoin rejects Fairbit-above-Bitcoin transaction | None. Calls real global constants, global `MoneyRange`, `BitcoinMonetaryRules`, `GetBlockSubsidy` and `CheckTransaction` with Bitcoin rules. |
| 8 | `fairbit_provisional_profile_preserved` | Both `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST`: max 210,000,000 FBT; initial subsidy 500 FBT; interval 210,000; schedule `FAIRBIT_ELIGIBLE_BLOCKS`; target spacing 600; no production chain type added | None. Calls real `CreateChainParams` for the existing provisional chains. It asserts provisional configuration, not production policy. |

### 13.1 Specific technical dependency review

1. **Does the 500-input test genuinely exercise the intended aggregate overflow
   guard?**
   Yes. `Consensus::CheckTxInputs` in `src/consensus/tx_verify.cpp` checks
   before addition:

   ```cpp
   if (!money.MoneyRange(coin.out.nValue) || nValueIn > money.max_money - coin.out.nValue) {
       return state.Invalid(..., "bad-txns-inputvalues-outofrange");
   }
   nValueIn += coin.out.nValue;
   ```

   With 500 inputs each at `max_money` = 21,000,000,000,000,000 satoshis, naive
   accumulation would exceed signed 64-bit range (500 × 21 quadrillion >
   `INT64_MAX`). The guard rejects the accumulation as soon as the next input
   would exceed `max_money`, which is at the second input because
   `max_money + max_money > max_money`. The test therefore genuinely exercises
   the pre-addition aggregate guard and the rejection reason. It does not
   require reaching input 500 to prove the guard; input 500 ensures that an
   unguarded post-add check would overflow. The test must pass an output value
   within range (for example 0) and must respect the documented precondition
   that `CheckTransaction` output checks run before `CheckTxInputs`.

2. **Do parsing/signing tests exercise real chain-aware APIs rather than helper
   logic?**
   Yes, for the proposed Test 6. Existing tests already call
   `ParseMoney(string, max_money)`, `AmountFromValue(value, max_money)`,
   `ParseFeeRate(value, max_money)`, `MutableTransactionSignatureCreator(...,
   max_money)` and `SignTransaction(..., max_money)`. These are real
   application helper/signing APIs with explicit monetary limits. However, they
   take a supplied limit argument; they do not by themselves prove that every
   production chain caller passes the correct limit. Test 6 should assert both
   explicit-chain-aware behavior and unchanged default Bitcoin limits.
   `chain_aware_fee_argument_parsing` exercises `CreateChainParams` and mining /
   mempool argument parsing, but it uses the provisional Fairbit testnet chain,
   not a production chain.

3. **Do Bitcoin regression tests exercise real global Bitcoin monetary
   behavior?**
   Yes. Test 7 uses the real global `MAX_MONEY` constant and global
   `MoneyRange`, real `BitcoinMonetaryRules`, real `GetBlockSubsidy`, and real
   `CheckTransaction` with Bitcoin rules. It strengthens the existing
   `bitcoin_subsidy_preserved` coverage by asserting the global constant,
   global range and isolation together.

4. **Are synthetic production `Consensus::MonetaryRules` tests clearly
   distinguished from actual production chain wiring?**
   They must be, and the report and test names must state it. Tests 1–6 create
   synthetic `Consensus::MonetaryRules` and/or synthetic `Consensus::Params`
   objects. They pass through the same production functions (`MonetaryRules`,
   `GetBlockSubsidy`, `CheckTransaction`, `CheckTxInputs`, `GetValueOut`,
   parsing/signing helpers) that a production chain would use, but they do not
   create or test a production chain type, production `CChainParams` instance,
   genesis block, network identity, activation rules, or difficulty. Passing
   these tests does not prove production chain integration. Stage 2 and later
   production chain work remain separate.

5. **Does the provisional-profile test assert existing provisional
   configuration without treating it as production policy?**
   Yes, if implemented as proposed. Test 8 calls `CreateChainParams` for
   `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST` and asserts the provisional values
   (500 FBT, 210,000, 600 seconds, 210M max, `FAIRBIT_ELIGIBLE_BLOCKS`). It
   must use provisional labels/expectations and must not assert 100 FBT,
   1,050,000 or 60 seconds as provisional chain values. It must also assert the
   absence of a production `ChainType::FAIRBIT` or equivalent production chain
   name.

No genuine technical defect in the eight-test inventory was found. No test
inventory change is proposed.

---

## 14. G1-10 Regression Suite Inventory

This section is based on read-only inspection of existing build metadata.
No test case was executed and no build was run.

### 14.1 Build and registration metadata

| Item | Observed value |
|---|---|
| Build directory | `/home/fairbitdev/projects/fairbit/build` |
| CMake generator | Unix Makefiles |
| Test binary | `build/bin/test_bitcoin` (exists, 649,193,288 bytes) |
| `BUILD_TESTS` | ON |
| `BUILD_GUI` | OFF |
| `ENABLE_IPC` | OFF |
| `BUILD_FUZZ_BINARY` | OFF |
| `BUILD_BENCH` | OFF |
| CTest total reported by `ctest --test-dir build -N` | **160** |
| `add_test` entries in `build/src/test/CTestTestfile.cmake` | **155** |
| Auxiliary CTest entries with missing executables | **5** |

The five auxiliary CTest entries with missing executables are the univalue and
secp256k1 auxiliary targets (observed missing executable paths:
`build/src/univalue/unitester`, `build/src/univalue/object`,
`build/src/secp256k1/bin/exhaustive_tests`, and the missing
`noverify_tests`/`tests` executables, including discovery-failure entries).
These correspond to the historical five not-run auxiliary entries. They are not
available in the current build and must not be reported as PASS.

`src/test/CMakeLists.txt:70` registers `monetary_tests.cpp`;
`:71` registers `fairbit_tests.cpp`. The `add_boost_test` function extracts
suite names and adds one CTest entry per suite with
`--run_test=<suite> --catch_system_error=no --log_level=test_suite`.

### 14.2 Confirmed available suites

`build/bin/test_bitcoin --list_content` (read-only enumeration) confirms:

- `monetary_tests` contains **10** registered cases:
  `monetary_rules_defaults_and_validity`, `bitcoin_subsidy_preserved`,
  `fairbit_subsidy_vectors`,
  `fairbit_monetary_parsing_and_compression_boundaries`,
  `chain_aware_fee_argument_parsing`, `cross_chain_transaction_checks`,
  `get_value_out_explicit_limits`, `cross_chain_check_tx_inputs`,
  `connect_block_accumulated_fee_overflow`, `signing_chain_monetary_limits`.
- `fairbit_tests` contains **5** registered cases:
  `fairbit_chain_selection_args`, `fairbit_network_identity`,
  `fairbit_monetary_schedule_and_supply`, `fairbit_transaction_and_input_limits`,
  `fairbit_address_and_wif_separation`.

Exact CTest registrations observed in
`build/src/test/CTestTestfile.cmake`:

| Suite | CTest line | Command pattern | Currently registered | Available in build |
|---|---:|---|---|---|
| `monetary_tests` | 135 | `test_bitcoin --run_test=monetary_tests ...` | Yes | Yes |
| `fairbit_tests` | 137 | `test_bitcoin --run_test=fairbit_tests ...` | Yes | Yes |
| `amount_tests` | 11 | `test_bitcoin --run_test=amount_tests ...` | Yes | Yes |
| `compress_tests` | 77 | `test_bitcoin --run_test=compress_tests ...` | Yes | Yes |
| `feerounder_tests` | 95 | `test_bitcoin --run_test=feerounder_tests ...` | Yes | Yes |
| `pow_tests` | 165 | `test_bitcoin --run_test=pow_tests ...` | Yes | Yes |
| `rpc_tests` | 183 | `test_bitcoin --run_test=rpc_tests ...` | Yes | Yes |
| `script_tests` | 199 | `test_bitcoin --run_test=script_tests ...` | Yes | Yes |
| `sighash_tests` | 209 | `test_bitcoin --run_test=sighash_tests ...` | Yes | Yes |
| `transaction_tests` | 235 | `test_bitcoin --run_test=transaction_tests ...` | Yes | Yes |
| `validation_tests` | 279 | `test_bitcoin --run_test=validation_tests ...` | Yes | Yes |
| `miner_tests` | — (registered in same file list) | `test_bitcoin --run_test=miner_tests ...` | Yes | Yes |
| `txvalidation_tests` | — (registered in same file list) | `test_bitcoin --run_test=txvalidation_tests ...` | Yes | Yes |
| `validation_block_tests` | — (registered in same file list) | `test_bitcoin --run_test=validation_block_tests ...` | Yes | Yes |

Suites listed as registered and available are confirmed by CTest registration
metadata and by the corresponding names in `--list_content`. Exact line numbers
were not collected for every broader suite; their presence and availability
were confirmed by the same registration file and enumerator.

Suites not available or not part of this build:

- `univalue_test`, `univalue_object_test`: registered auxiliary CTest entries
  but executables missing.
- secp256k1 auxiliary tests: executables missing; discovery-failure entries
  present.
- GUI tests: GUI is OFF.
- IPC tests: `ENABLE_IPC=OFF`; IPC test subdirectory is not active.
- Fuzz targets: `BUILD_FUZZ_BINARY=OFF`.
- Functional tests under `test/functional/`: not registered as CTest entries in
  the inspected metadata; they require separate script execution and are out of
  scope for Stage 1 mandatory checks. Existing Fairbit functional test files
  are pre-existing user work and must not be modified.

---

## 15. Mandatory, Conditional, and Optional Regression Checks

### 15.1 Mandatory Stage 1 checks

| Check | Exact name(s) / command scope | Registered / available | Classification reason |
|---|---|---|---|
| New production/provisional tests | 8 cases in `monetary_tests`: `production_fairbit_rules_and_range`, `production_fairbit_subsidy_vectors`, `production_fairbit_transaction_boundaries`, `production_fairbit_get_value_out_boundaries`, `production_fairbit_input_and_fee_boundaries`, `production_fairbit_parsing_and_signing_limits`, `bitcoin_monetary_regression_preserved`, `fairbit_provisional_profile_preserved` | Must be registered after Stage 1 build; target is `monetary_tests` | Direct subject of Stage 1 acceptance |
| Pre-existing monetary tests | 10 existing `monetary_tests` cases listed in Section 14.2 | Registered (`monetary_tests`, line 135) and available | Must prove no regression to existing tests |
| Full monetary suite | `ctest --test-dir build -R '^monetary_tests$' --output-on-failure` or `test_bitcoin --run_test=monetary_tests` | Yes | Expected total 18 cases: 10 existing + 8 new; 18 passed, 0 failed, exit 0 |
| Fairbit-specific suite | `fairbit_tests` (5 cases) | Yes (line 137; 5 cases listed) | Confirms provisional chain profile and Fairbit chain tests remain intact |
| Bitcoin monetary regression | `bitcoin_subsidy_preserved` (existing) and `bitcoin_monetary_regression_preserved` (new) inside `monetary_tests` | Yes within monetary suite | Confirms global Bitcoin monetary behavior is preserved |
| Amount regression | `amount_tests` | Yes (line 11) | Narrowly relevant monetary parsing/formatting regression |
| Amount compression regression | `compress_tests` | Yes (line 77) | Narrowly relevant monetary amount encoding regression |
| Transaction checks regression | `transaction_tests` | Yes (line 235) | Narrowly relevant consensus transaction validation regression |
| Validation regression | `validation_tests` | Yes (line 279) | Narrowly relevant consensus validation regression |

A mandatory suite that cannot run must be recorded as **NOT RUN / BLOCKED**,
not PASS. A failed mandatory suite must not be described as a successful
regression result. The phrase "regression passed" alone is not acceptable
evidence.

### 15.2 Conditional checks

| Check | Reason for conditional classification |
|---|---|
| `feerounder_tests` | Fee rounding is money-related, but Stage 1 does not change fee calculation; run if the Stage 1 executor wants extra fee-path assurance or if runtime is acceptable. |
| `pow_tests`, `sighash_tests` | Adjacent consensus/signing regression suites; relevant to signing and block validation but not changed by Stage 1. Run if practical or if the Stage 1 executor wants broader protection. |
| `txvalidation_tests`, `validation_block_tests`, `miner_tests` | Broader consensus/mining integration suites; useful context but heavier and beyond the narrow monetary boundary. Run only if available, reasonably fast, and explicitly recorded. |
| `script_tests`, `rpc_tests` | Broad suites; D.4H.2 listed them as broader checks. They are relevant but expensive; run conditionally or as additional evidence, not as the primary Stage 1 gate. |
| `wallet_tests` and other wallet suites | Wallet behavior is not changed by Stage 1; optional broader regression. |
| Other `test_bitcoin` suites | Not monetary-specific; optional only. |

### 15.3 Optional or unavailable checks

| Check | Status |
|---|---|
| Full CTest run of all 160 entries | Optional broader check; 5 auxiliary entries have missing executables and cannot run. Not required for Stage 1. |
| Full historical CTest baseline (154 passed, 1 skipped, 5 not run) | Historical context only; not re-run in this phase and not a substitute for current Stage 1 evidence. |
| Functional tests under `test/functional/` | Optional/out of scope for Stage 1; require separate runner and may be slow. Not changed or executed in Stage 1. |
| GUI tests | Unavailable (`BUILD_GUI=OFF`); out of scope. |
| IPC tests | Unavailable (`ENABLE_IPC=OFF`); out of scope. |
| Fuzz and benchmark targets | Unavailable (`BUILD_FUZZ_BINARY=OFF`, `BUILD_BENCH=OFF`); out of scope. |
| Univalue and secp256k1 auxiliary tests | Unavailable (missing executables); record as NOT RUN / BLOCKED if mentioned, never PASS. |
| Kernel test target | Not present in current build; out of Stage 1 scope. |

If build metadata does not permit a reliable determination for any suite, the
Stage 1 report must state that explicitly. It must not invent suite names or
claim that a suite passed without observed execution output.

---

## 16. Objective Test Evidence Requirements

Future Stage 1 execution must record the following for every command:

1. Exact command line.
2. Working directory (`/home/fairbitdev/projects/fairbit` or `build`-relative
   path as executed).
3. Exit code.
4. Number of tests discovered.
5. Number of tests passed.
6. Number of tests failed.
7. Skipped tests, if any.
8. Unavailable suites, with the reason.
9. Relevant stdout/stderr or log excerpt.
10. Any environmental limitation (missing executables, disabled build options,
    missing data directories, timeout, etc.).
11. Timestamp of execution and before/after binary/source state.

Required evidence matrix for Stage 1:

| Command category | Required recorded result |
|---|---|
| Build of `test_bitcoin` | Exact build command, exit code, compiler/linker errors if any; build success is compilation evidence only |
| Test enumeration | Exact `build/bin/test_bitcoin --list_content` output showing `monetary_tests` with 18 cases and `fairbit_tests` with 5 cases |
| Each of the 8 new cases | Individual run command and exit code, or documented full-suite output that identifies each case |
| Full monetary suite | Expected 18 discovered, 18 passed, 0 failed, 0 skipped, exit 0; actual counts recorded |
| `fairbit_tests` | Expected 5 discovered, 5 passed, 0 failed, exit 0; actual counts recorded |
| Each mandatory regression suite in Section 15.1 | Discovered/passed/failed/skipped counts, exit code, and log excerpt |
| Unavailable or conditional suites | Explicit status: RUN with counts, NOT RUN with reason, or BLOCKED |

A mandatory suite not run is **NOT RUN / BLOCKED**, not PASS. A failed suite
is **FAIL**. Build success, registration success, individual test success and
full-suite success are separate evidence levels and must not be conflated.
Synthetic production-rule tests passing does not prove production chain
integration.

---

## 17. Stage 1 Scope and Explicit Exclusions

### 17.1 Proposed Stage 1 scope (subject to future explicit owner authorization)

Stage 1 may:

- Modify only the existing untracked `src/test/monetary_tests.cpp`.
- Add the eight proposed test cases listed in Section 13 inside the existing
  `monetary_tests` suite.
- Add only local constants or helper functions strictly required by those
  tests, with production-prefixed names to avoid confusion with provisional
  constants.
- Build the existing `test_bitcoin` target using the existing build
  configuration and generator.
- Run the specifically authorized monetary and regression tests listed as
  mandatory in Section 15.1.
- Produce exactly one Stage 1 completion report at the path designated in
  Section 18.
- Capture and use the baseline-relative preservation evidence described in
  Section 9.

### 17.2 Stage 1 must NOT

- Modify production monetary implementation.
- Modify `src/kernel/chainparams.cpp`.
- Modify `src/consensus/` production code, including `monetary.h` and
  `amount.h`.
- Modify global `MAX_MONEY` or global `MoneyRange`.
- Modify `src/test/fairbit_tests.cpp`.
- Modify CMake files or build configuration.
- Modify provisional network parameters.
- Add a production Fairbit chain type or production network identity.
- Modify unrelated tests or existing 10 monetary tests.
- Modify documentation other than the designated Stage 1 completion report.
- Stage or commit any files.
- Push anything.
- Change branches or HEAD.
- Perform cleanup, reset, restore or deletion of existing user work.
- Delete, rename, overwrite or stage `src/test/monetary_tests.cpp`.

Build artifacts under the existing build directory may change only as an
expected consequence of an explicitly authorized future build. They must be
separately recorded and must not be confused with source changes.

If implementation reveals that a change outside the authorized file is
necessary, Stage 1 must **STOP**, report the dependency, and request new owner
authorization. Scope must not be expanded independently.

---

## 18. Stage 1 Completion Report Path

Inspected path:

`fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md`

Result: the path **does not exist** at the start of D.4H.3.

Therefore, this path is designated as the intended future Stage 1 completion
report path. It is a future deliverable only. It is **not** created by this
D.4H.3 phase, and this D.4H.3 report is not the Stage 1 completion report.

If the path exists when Stage 1 is about to start, Stage 1 must stop and report
the conflict rather than overwrite or modify it. In that case a different
unused filename must be proposed and approved before Stage 1 execution.

The future completion report must contain at least the evidence required in
Sections 15–16, baseline-relative preservation results, scope compliance,
Gate G1 results, and a clear statement that Stage 1 passing does not authorize
Stage 2 or production implementation.

---

## 19. Stage 1 Acceptance Criteria

Stage 1 acceptance (future Gate G1) requires all of the following, subject to
explicit owner authorization:

| Criterion | Pass condition |
|---|---|
| Authorized scope | Only additions to `src/test/monetary_tests.cpp` attributable to Stage 1, plus the single completion report |
| Existing tests preserved | All 10 existing `monetary_tests` cases unchanged and passing |
| New tests present | All 8 proposed test cases registered under `monetary_tests`; total 18 cases discovered |
| Monetary suite | 18/18 passed, 0 failed, 0 skipped, exit 0 |
| Fairbit suite | `fairbit_tests` 5/5 passed, exit 0 |
| Mandatory regression suites | Each mandatory suite from Section 15.1 has recorded exact command, exit code and counts; any unable-to-run mandatory suite is NOT RUN / BLOCKED, not PASS |
| Production values | Tests use 100 FBT, 1,050,000, 210,000,000 FBT, Interpretation A, total 20,999,999,988,450,000, residual 11,550,000 |
| Provisional values | Provisional-preservation test asserts 500 FBT, 210,000, 600 seconds, 210,000,000 FBT and schedule, clearly separate from production expectations |
| Bitcoin behavior | Global Bitcoin tests and new regression guard pass; global `MAX_MONEY` and global `MoneyRange` unchanged |
| Production protection | No production source, chainparams, chaintype, amount/monetary/params, validation, transaction, test configuration, build configuration or unrelated file changed |
| Baseline-relative preservation | Every pre-existing tracked file hash matches baseline; every pre-existing untracked file except the authorized target matches baseline; no unrelated new untracked files; no unexpected staged changes |
| Target tracking status | `src/test/monetary_tests.cpp` remains untracked (`??`) before and after Stage 1 |
| Repository identity | Branch `fairbit`, HEAD unchanged, remotes unchanged, root file `5` preserved |
| Report completeness | Stage 1 completion report records exact commands, working directory, exit codes, discovered/passed/failed/skipped counts, unavailable suites, logs and limitations |
| Honest limitation statement | Report states synthetic production-rule tests do not prove a production chain exists or that production consensus wiring is complete; Stage 2 remains unauthorized |

Passing Gate G1 does not itself authorize Stage 2 or production implementation.
The owner must separately review the Stage 1 report and explicitly authorize any
next step.

---

## 20. Remaining Risks and Unresolved Dependencies

| Risk or dependency | Severity | Evidence | Required handling |
|---|---|---|---|
| Accidental staging or modification of untracked target | High | `src/test/monetary_tests.cpp` is untracked; user work present | Baseline hash capture; no staging; verify `??` after Stage 1 |
| Accidental modification of pre-existing work | High | 82 modified tracked files, 66 untracked entries, root file `5` | Baseline-relative comparison; stop on unexpected change; no cleanup |
| Confusion between production and provisional values | High | Production 100 FBT / 1,050,000 / 60 s vs provisional 500 FBT / 210,000 / 600 s | Clarified G1-01; separate helpers/constants; dedicated provisional test |
| Synthetic tests mistaken for production chain integration | High | No production `ChainType::FAIRBIT`; tests use synthetic rules/params | Explicit report and test naming statements; no production readiness claim |
| Stale `test_bitcoin` binary after source addition | Medium | Existing binary mtime 2026-12-18; source mtime 2026-12-17 | Rebuild authorized target and record binary state; verify 18 cases listed |
| Build-artifact noise treated as source change | Medium | Build directory exists and will change on rebuild | Inventory build artifacts separately; baseline hashes for source files |
| Mandatory suite unavailable or skipped | Medium | 5 auxiliary CTest executables missing; GUI/IPC/fuzz off | Mandatory suites in Section 15.1 are `test_bitcoin` suites confirmed available; unavailable auxiliary suites excluded/conditional; record NOT RUN / BLOCKED |
| Existing parsing test has duplicated comments/assertions | Low | `fairbit_monetary_parsing_and_compression_boundaries` lines 280–324 | Do not edit existing test in Stage 1; optional future cleanup separately authorized |
| Historical documentation inconsistencies | Low | D.4E stale pending rows; D.4F residual derivation error; D.4H.1 line count | Recorded; controlling record D.4F; do not edit historical reports in Stage 1 |
| Stage 2 fixture design unresolved | Medium for Stage 2 only | No production chain; `ConnectBlock` requires chain state | Does not block Stage 1; resolve before Stage 2 authorization |
| Production chain identity/genesis/activation/difficulty | High for production only | No production chain type; separate owner decisions pending | Out of Stage 1 and Stage 2 baseline; separate owner decisions required |
| Owner may not authorize Stage 1 | — | No explicit Stage 1 authorization exists | Stop; do not implement |

No unresolved blocker prevents the owner from receiving a precise Stage 1
authorization request. The Stage 1 work itself remains blocked until explicit
owner authorization.

---

## 21. Exact Owner Authorization Required Before Stage 1

Stage 1 is **NOT AUTHORIZED** by this report. The following is a proposed
owner-approval statement for a later explicit authorization step. It is not
effective unless the owner independently and explicitly adopts it.

> **PROPOSED OWNER APPROVAL — STAGE 1 TEST-ONLY WORK (NOT YET APPROVED)**
>
> I authorize Stage 1 test-only work under the D.4H.3 clarification report and
> the D.4H.2 authorization package.
>
> The only repository source/test file I authorize for modification is the
> existing untracked file `src/test/monetary_tests.cpp`. I authorize adding
> only these eight test cases to the existing `monetary_tests` suite:
> `production_fairbit_rules_and_range`, `production_fairbit_subsidy_vectors`,
> `production_fairbit_transaction_boundaries`,
> `production_fairbit_get_value_out_boundaries`,
> `production_fairbit_input_and_fee_boundaries`,
> `production_fairbit_parsing_and_signing_limits`,
> `bitcoin_monetary_regression_preserved`, and
> `fairbit_provisional_profile_preserved`.
>
> I authorize only the local constants and helper functions strictly required by
> those tests, with clearly production-prefixed names for production values.
>
> I authorize building the existing `test_bitcoin` target using the existing
> build configuration, and running the eight new tests, the ten pre-existing
> monetary tests, the complete `monetary_tests` suite (expected 18 cases), the
> five `fairbit_tests` cases, and the mandatory regression suites identified in
> D.4H.3 Section 15.1 (`amount_tests`, `compress_tests`, `transaction_tests`,
> `validation_tests`), with exact commands, exit codes and test counts recorded.
>
> I require the baseline-relative preservation procedure in D.4H.3 Section 9:
> capture the pre-Stage-1 baseline outside the repository, then prove after
> Stage 1 that all pre-existing tracked and untracked file hashes are unchanged
> except the authorized additions to `src/test/monetary_tests.cpp`, that no
> unrelated new untracked files exist, that no unexpected staged changes exist,
> and that branch, HEAD, remotes and root file `5` are unchanged.
>
> I authorize producing exactly one Stage 1 completion report at
> `fairbit-docs/PHASE_D4H_STAGE1_TEST_ONLY_COMPLETION_REPORT.md`.
>
> `src/test/monetary_tests.cpp` must remain untracked before and after Stage 1.
> No files may be staged, committed, pushed, reset, cleaned, stashed, checked
> out, switched or restored.
>
> I do not authorize any modification to production source code, consensus
> rules, `src/kernel/chainparams.cpp`, `src/util/chaintype.h`, global
> `MAX_MONEY`, global `MoneyRange`, provisional network parameters, CMake or
> build configuration, `src/test/fairbit_tests.cpp`, existing ten monetary test
> cases, unrelated tests, historical reports, or any other documentation.
> I do not authorize adding a production chain type or network identity.
>
> Stage 2, production implementation, production readiness and production
> launch remain separately unauthorized. If a change outside this scope is
> needed, Stage 1 must stop and request new owner authorization.

The owner must distinguish between:

- technical readiness (assessed in this report as ready);
- readiness to receive authorization (ready);
- actual owner authorization (not granted).

---

## 22. Final Readiness Verdict

| Area | Verdict | Basis |
|---|---|---|
| Repository identity and baseline | **PASS** | Branch, HEAD, remotes, 82 modified tracked files, 0 staged, 66/69 untracked, diff check exit 0, file `5` preserved |
| Baseline reconciliation | **PASS** | Current state matches D.4H.2 post-report state; differences fully explained by created reports |
| Target file tracking status | **PASS** | `src/test/monetary_tests.cpp` exists, untracked (`??`), hash/size/mtime recorded |
| Owner terminal evidence reconciliation | **PASS** | Current output matches supplied evidence; no discrepancy |
| Approved monetary specification | **PASS** | D4D-001, D4D-002A, D4D-002B, D4D-003 confirmed; arithmetic confirmed |
| G1-01 clarification | **PASS** | Production versus provisional test expectations clearly separated |
| G1-10 objective regression inventory | **PASS** | Registered and available suites identified; mandatory/conditional/optional classified; limitations recorded |
| Eight proposed tests technical dependency review | **PASS** | No blocking technical defect; synthetic-versus-chain limitation documented |
| Baseline-relative preservation design | **PASS** | Baseline capture and post-Stage-1 comparison defined |
| Stage 1 completion report path | **PASS** | Path absent; designated as future path |
| Stage 1 authorization | **NOT GRANTED** | Requires explicit separate owner approval |
| Stage 1 implementation | **NOT AUTHORIZED / NOT RUN** | No source or test modification and no test execution in D.4H.3 |
| Stage 2 | **NOT AUTHORIZED** | Conditional on Gate G1 and separate owner decision |
| Production implementation / production readiness | **NOT AUTHORIZED / NOT ESTABLISHED** | No production chain type, no production implementation, no production authorization |
| D.4H.3 repository preservation | **PASS** | See Section 23; only this report was created |

**Final readiness verdict:** Phase D.4H.3 is **READY TO RECEIVE OWNER
AUTHORIZATION — STAGE 1 NOT AUTHORIZED — PRODUCTION IMPLEMENTATION NOT
AUTHORIZED — STATUS: OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED**.

Stage 1 should not begin until the owner explicitly approves the exact scope in
Section 21 (or an approved modified scope that remains test-only).

---

## 23. Repository Preservation Verification After Report Creation

After creating this report, the following commands must be run read-only:

```bash
git status --short
git status --short -uall
git diff --stat
git diff --cached --stat
git diff --check
git branch --show-current
git rev-parse HEAD
git status --short -- src/test/monetary_tests.cpp
```

Required verification results:

- Exactly one new file created: this D.4H.3 report
  `fairbit-docs/PHASE_D4H3_STAGE1_AUTHORIZATION_CLARIFICATION_REPORT.md`.
- No existing file modified.
- No existing untracked file deleted, renamed, overwritten or staged.
- `src/test/monetary_tests.cpp` remains untracked (`??`).
- No files staged.
- Branch `fairbit` and HEAD unchanged.
- Root-level zero-byte file `5` preserved.
- All pre-existing work intact.
- Untracked counts increase by exactly 1 relative to the start baseline:
  from 66 to 67 porcelain entries and from 69 to 70 `-uall` paths, because the
  new report is untracked.
- The new report appears as untracked (`??`) in `git status --short`.

If anything else changed unexpectedly, stop and document it; do not restore or
delete anything.

No source code was changed. No build was run. No test case was executed.

---

End of Phase D.4H.3 report.
