# FAIRBIT — PHASE D.4H.2 STAGE 1 TEST-ONLY AUTHORIZATION PACKAGE AND OWNER DECISION READINESS REPORT

Date: 2026-12-19
Phase: D.4H.2
Mode: Read-only investigation, authorization preparation, evidence reconciliation and owner decision documentation
Implementation authorization: **NOT GRANTED**
Test execution authorization: **NOT GRANTED**
Production code modification: **PROHIBITED**
Test code modification: **PROHIBITED**
Database modification: **PROHIBITED**
Status: **OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED**

---

## 1. Executive Summary

This report prepares the owner decision for Stage 1: a narrowly scoped,
test-only phase that adds unit tests for the approved Fairbit production
monetary schedule. It does not implement or authorize anything.

**Main conclusions:**

1. The approved production monetary specification is confirmed from the
   repository decision records:
   - initial block subsidy: 100 FBT (10,000,000,000 satoshis);
   - halving interval: 1,050,000 eligible blocks;
   - first halving: height 1,050,001;
   - target spacing: 60 seconds;
   - maximum supply: 210,000,000 FBT (21,000,000,000,000,000 satoshis);
   - Interpretation A: height <= 0 has subsidy 0; for height >= 1,
     `era = (height - 1) / 1,050,000` and
     `subsidy = 10,000,000,000 >> era`.
2. Independent integer arithmetic in this phase confirms:
   - 34 nonzero eras;
   - era 33 subsidy = 1 satoshi;
   - last nonzero subsidy height = 35,700,000;
   - first zero-subsidy height = 35,700,001;
   - total scheduled issuance = 20,999,999,988,450,000 satoshis
     (209,999,999.8845 FBT);
   - residual below the approved maximum = 11,550,000 satoshis
     (0.1155 FBT).
3. The current implementation still uses the provisional test profile for
   `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST`: 500 FBT initial subsidy, 210,000-block
   interval, 600-second spacing. There is no production `ChainType::FAIRBIT`.
4. D.4H.1 is revalidated:
   - `src/test/monetary_tests.cpp` has 10 registered Boost.Test cases
     (8 `BOOST_AUTO_TEST_CASE` + 2 `BOOST_FIXTURE_TEST_CASE`), 624 lines total.
   - `build/bin/test_bitcoin --list_content` lists the same 10 cases.
   - `src/test/CMakeLists.txt:70` registers the source; a CTest entry and the
     built `test_bitcoin` binary exist.
   - No test was executed in this phase.
5. The existing 10 tests validate the provisional schedule and the production
   monetary maximum (210,000,000 FBT), but none asserts the production subsidy
   values, production halving boundaries, production total issuance, or
   production residual. The approved production schedule is therefore not
   covered by current tests.
6. A Stage 1 test-only scope is ready for owner authorization. It consists of
   8 new test cases in `src/test/monetary_tests.cpp` plus local test helpers and
   constants. No existing test correction is required. No production source,
   test registration, build configuration, or chain parameter change is needed.
7. Stage 1 can be tested without a production `ChainType::FAIRBIT` by using
   synthetic `Consensus::MonetaryRules` and synthetic `Consensus::Params`
   objects. Those objects pass through the same production functions as a
   production chain would use.
8. Recommendation: **request Stage 1 test-only authorization now**.
   Stage 2 remains separately unauthorized and conditional on Stage 1 passing
   Gate G1.

**Historical documentation discrepancies found and reported in Section 4.2:**

- The current D.4E file still shows D4D-002A, D4D-002B and D4D-003 as pending,
  while the later D.4F report records all four as owner approved. The later
  consolidated record is used; the D.4E file has not been edited.
- D.4F lines 156–157 contain an incorrect geometric-series residual derivation.
  The approved total and residual values are still correct. The correct
  derivation is recorded in this report.
- D.4H.1 says `src/test/monetary_tests.cpp` was inspected at lines 1–662. The
  file actually has 624 lines. The test inventory itself is not affected.

No approval is granted by this report. No file other than this report was
created or changed.

---

## 2. Phase Objective and Authorization Boundaries

### 2.1 Objective

Prepare an owner-facing authorization package that answers:

> Is the project technically ready for a narrowly scoped Stage 1 test-only
> implementation, and exactly what should the owner authorize?

The package must let the owner approve or reject Stage 1 without reconstructing
the preceding monetary review.

### 2.2 What this phase may do

- Inspect source, tests, build metadata and historical reports read-only.
- Verify the current baseline and test inventory.
- Reconcile conflicts in historical documentation.
- Define the proposed Stage 1 scope, verification procedure and Gate G1.
- Prepare a proposed owner authorization statement.
- Create exactly one new report:
  `fairbit-docs/PHASE_D4H2_STAGE1_TEST_ONLY_AUTHORIZATION_PACKAGE.md`.

### 2.3 What this phase must not do

- Modify production or test source, tests, build configuration or historical
  reports.
- Execute test cases, builds or database operations.
- Approve a decision on the owner's behalf.
- Implement any part of Stage 1 or Stage 2.
- Change the project status:
  **OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED**.

### 2.4 Evidence rule

The distinction below is preserved throughout this report:

| Layer | Meaning | Status |
|---|---|---|
| Owner-approved specification | Recorded owner policy decisions | Approved; implementation not authorized |
| Production implementation | Intended production chain/rules | Not implemented; no production chain type |
| Provisional implementation | Existing Fairbit test chains | Implemented and preserved separately |
| Existing test coverage | 10 registered cases in `monetary_tests` | Historical pass; not re-run in this phase |
| Proposed test-only changes | 8 new cases in `monetary_tests.cpp` | Proposed; not authorized; not implemented |
| Production-affecting changes | Chain parameters, consensus rules, identity | Out of scope; separate owner authorization needed |

Historical reports, AI recommendations and prior phase proposals are not owner
authorization.

---

## 3. Repository Identity and Baseline

Measured at the start of Phase D.4H.2:

| Item | Measured value |
|---|---|
| Repository root | `/home/fairbitdev/projects/fairbit` |
| Git root | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin | `https://github.com/mindweaverraw/fairbit.git` |
| Modified tracked files | 82 |
| Tracked diff stat | 82 files changed, 678 insertions(+), 189 deletions(-) |
| Staged files | 0 |
| Untracked porcelain entries | 65 |
| Untracked paths with `-uall` | 68 |
| `git diff --check` | exit 0 |
| Root-level file `5` | 0 bytes, mtime 1797513982 |
| D.4H.1 report present | Yes |
| D.4H.1 report size | 84,058 bytes |
| D.4H.1 report and Git state | Untracked (`?? fairbit-docs/PHASE_D4H1_...md`) |
| Target D.4H.2 report before this phase | Did not exist |

D.4H.1 reference values were 64 untracked porcelain entries and 67 untracked
paths with `-uall`. The current values are 65 and 68 because D.4H.1 created its
own untracked report. The difference is exactly the D.4H.1 report. No source,
test, build configuration or existing report was changed after D.4H.1.

D.4H.2 did not stage, stash, reset, checkout, clean, commit or amend anything.
Only read-only inspection and `build/bin/test_bitcoin --list_content` were run.
`--list_content` enumerates registered tests and does not execute test cases.

---

## 4. Historical Documentation Reviewed

### 4.1 Documents and owner decision provenance

| Document path | Date / phase | Section, heading and lines | Recorded decision or content | Status |
|---|---|---|---|---|
| `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md` | 2026-12-16, Phase C | Sections 1–2, lines 22–53 | Owner approved Schedule 1: initial subsidy 100 FBT (`100 * COIN = 10,000,000,000` satoshis); halving interval 1,050,000 eligible blocks; target block interval 60 seconds; theoretical maximum supply 210,000,000 FBT; genesis reward 0; no premine; integer-only right shift; downward rounding; residual dust unissued | Final for these parameters; source changes not authorized |
| same | same | Section 4, lines 108–176 | Interpretation A recommended; marked "REQUIRES FURTHER OWNER APPROVAL" at lines 174–176 | Provisional recommendation at that date; later superseded by D4D-001 owner approval |
| same | same | Section 5, lines 185–207 | Height convention and final `MAX_MONEY` shown as recommended/not approved | Later superseded by D4D-001 and D4D-002A |
| same | same | Section 6, lines 230–246 | Required gates: height convention, `MAX_MONEY`, implementation scope, other consensus decisions, test vector freeze | Historical gate plan |
| `fairbit-docs/PHASE_D4B_PRODUCTION_MONETARY_SPECIFICATION_OWNER_APPROVAL.md` | 2026-12-18, Phase D.4B | Section 1, lines 17–34; Section 3, lines 66–81; Section 4, lines 88–106 | Owner selected Option A — Phase C approved monetary specification: 210,000,000 FBT maximum, 100 FBT initial subsidy, 1,050,000-block interval, 60-second spacing, 8 decimals, zero genesis, no premine, integer right shift | Owner selected production specification; not implemented; implementation not authorized |
| same | same | Sections 6–11, especially Section 11 lines ~300–340 | Independent integer values under Interpretation A; height convention and final `MAX_MONEY` listed as still requiring explicit confirmation at that time | Historical; those two items later approved by D4D-001 and D4D-002A |
| `fairbit-docs/PHASE_D4C_FINAL_MONETARY_CONVENTION_AND_MAX_MONEY_DECISION_REVIEW.md` | 2026-12-18, Phase D.4C | Section 1, lines 13–40 | Interpretation A and `MAX_MONEY = 210,000,000 * COIN` recommended; both pending owner approval; independent totals for A and B | Recommendation only; later superseded by D4D-001 and D4D-002A |
| `fairbit-docs/PHASE_D4D_MONETARY_VALIDATION_ARCHITECTURE_AND_OWNER_DECISION_REVIEW.md` | 2026-12-19, Phase D.4D | Section 23, lines 786–850 | D4D-001: owner decision APPROVED BY OWNER — Interpretation A — 2026-12-19; formula `era = (height - 1) / 1,050,000`; height 1 = 100 FBT; first halving 1,050,001; last nonzero 35,700,000; first zero 35,700,001 | Owner approved |
| same | same | Section 24, lines 876–916; Section 25, lines 918–969; register lines 1025–1027 | D4D-002 (final `MAX_MONEY`) pending; D4D-003 pending; register shows only D4D-001 approved | Historical pending state; later split into D4D-002A/002B and approved per D.4F |
| `fairbit-docs/PHASE_D4E_OWNER_MONETARY_DECISIONS_AND_APPROVAL_RECORD.md` | 2026-12-19, Phase D.4E | Section 11, line 244; Sections 12–15, lines 300, 370, 455; Section 21, lines 558–563; final line 620 | D4D-001 approved; D4D-002A, D4D-002B and D4D-003 shown as pending in this file | Unresolved documentation conflict with D.4F; see Section 4.2 |
| `fairbit-docs/PHASE_D4F_CONSOLIDATED_OWNER_MONETARY_APPROVAL_AND_IMPLEMENTATION_READINESS_AUDIT.md` | 2026-12-19, Phase D.4F | Sections 5–6, lines 85–106; Section 31, lines 746–751 | All four decisions owner approved: D4D-001 Interpretation A; D4D-002A 210,000,000 FBT; D4D-002B Option 2 chain-specific; D4D-003 Option A preserve provisional profile separately; all implementation NOT AUTHORIZED | Latest consolidated owner-approved record; implementation not authorized |
| same | same | Section 8, lines 152–158 | Geometric-series explanation of residual contains an arithmetic error | Unresolved documentation error; approved totals unchanged; see Section 4.2 |
| `fairbit-docs/PHASE_D4H_OUTSTANDING_DECISIONS_AND_IMPLEMENTATION_AUTHORIZATION_READINESS.md` | 2026-12-19, Phase D.4H | Sections 11–14, 19, lines 288–459, 602–663 | Four owner approvals confirmed; Stage 1 proposed test-only, not approved; Stage 2 conditional on Gate G1; D4H-014/015/016 not granted | Planning baseline; no implementation authorization |
| `fairbit-docs/PHASE_D4H1_MONETARY_TEST_INVENTORY_AND_STAGE1_READINESS_AUDIT.md` | 2026-12-19, Phase D.4H.1 | Sections 3, 5, 7, 19; lines 94–143, 1043–1079 | 10 registered tests (8 auto + 2 fixture); production maximum covered; production schedule not covered; recommendation A: request Stage 1 test-only authorization | Prior audit; verified in this phase with the line-count correction in Section 4.2 |
| `fairbit-docs/PHASE_D3_1_FINAL_CLOSURE_REPORT.md` | 2026-12-18, Phase D.3.1 | Lines 19, 229–241, 269–272 | Historical `monetary_tests` 10/10; `fairbit_tests` 5/5; CTest 154 passed, 1 skipped, 5 not run | Historical evidence only; not re-run |
| `fairbit-docs/PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md` | 2026-12-18, Phase D.3.1A | Sections 4–6 | Confirms D.3.1 report matches repository; IPC disabled; five auxiliary CTest entries not run | Historical baseline preservation evidence |

### 4.2 Historical conflict resolution

#### Conflict 1 — D.4E pending rows versus D.4F consolidated approvals

- **Documents and dates:** D.4E (2026-12-19) and D.4F (2026-12-19).
- **D.4E content:** line 26 and lines 561–563 show D4D-002A, D4D-002B and
  D4D-003 as `PENDING OWNER DECISION`; line 620 repeats that they await
  approval. D4D-001 is approved at line 244 and line 560.
- **D.4F content:** lines 91–93 quote the owner approvals; lines 103–106 and
  748–751 record all four as `OWNER APPROVED`; line 95 claims D.4E was updated,
  but the current D.4E file still contains the pending rows.
- **Supersession:** D.4F is the later consolidated record and explicitly states
  that the owner approved all four decisions after D.4E was prepared. D.4H and
  D.4H.1 repeat the approved state.
- **Resolution used here:** Treat the four decisions as owner approved, with
  implementation and all stage work not authorized. The unedited D.4E pending
  rows are recorded as an unresolved documentation inconsistency, not as a
  policy conflict. Historical files were not modified. The owner may choose to
  have the stale D.4E record corrected in a separate documentation-only phase.

#### Conflict 2 — D.4F residual derivation arithmetic error

- **Document and lines:** D.4F Section 8, lines 154–157.
- **Error:** line 157 states
  `10,000,000,000 * 1,050,000 / 2^33 = 1,233,750,000.0 (approximately)`.
  The quotient is approximately 1,222,360, not 1,233,750,000. More importantly,
  the geometric formula with `2 - 1/2^33` is not the correct integer-truncation
  calculation for a right shift. The right-shift sequence loses one satoshi for
  every set bit that is eventually shifted out.
- **Correct derivation (independent integer check in this phase):**
  - `10,000,000,000` has popcount 11.
  - Sum of all right-shifted era subsidies:
    `sum(10,000,000,000 >> era) = 2 * 10,000,000,000 - 11 = 19,999,999,989`
    satoshis per era group.
  - Multiply by 1,050,000 blocks per era:
    `19,999,999,989 * 1,050,000 = 20,999,999,988,450,000` satoshis.
  - Residual below the approved maximum:
    `21,000,000,000,000,000 - 20,999,999,988,450,000 = 11,550,000`
    satoshis.
  - Equivalent short form: `popcount * interval = 11 * 1,050,000 =
    11,550,000` satoshis.
- **Resolution used here:** The approved values from Phase C, D.4B, D.4D,
  D.4F Section 9, D.4H and D.4H.1 agree with the independent check. The D.4F
  lines 156–157 explanation is a documentation arithmetic error only. It does
  not change the approved schedule, total or residual. The historical report
  was not edited. Stage 1 tests must use the correct total and residual above.

#### Conflict 3 — D.4D combined D4D-002 versus D.4E split D4D-002A/002B

- D.4D presents a single D4D-002 final `MAX_MONEY` decision and a separate
  D4D-002B architecture option in its earlier analysis. D.4E explicitly splits
  final maximum (D4D-002A) from validation architecture (D4D-002B). D.4F records
  both as owner approved. This is a naming split, not a policy conflict.
- Resolution: use D4D-002A for maximum supply and D4D-002B for chain-specific
  validation architecture.

#### Conflict 4 — D.4H.1 source line count

- D.4H.1 Section 5 says `src/test/monetary_tests.cpp` was inspected at
  "lines 1–662". The file measured in D.4H.2 is 624 lines, ending at
  `BOOST_AUTO_TEST_SUITE_END()` on line 624.
- The line numbers of all 10 test case definitions in D.4H.1 match the current
  source (lines 90, 186, 212, 280, 326, 370, 411, 435, 512, 569). The test
  inventory and count are correct. The "662" figure is a report line-count
  error only. No source change occurred: file mtime is still
  2026-12-17 14:07:40 and size is 29,169 bytes.

No conflict requires an owner policy decision. Conflict 1 and Conflict 2 are
documentation corrections for a future non-source documentation phase; they do
not block Stage 1.

---

## 5. Owner-Approved Monetary Specification

Status for every decision below: **OWNER APPROVED — IMPLEMENTATION NOT
AUTHORIZED**.

| Decision | Subject | Approved value | Controlling record |
|---|---|---|---|
| D4D-001 | Subsidy height convention | Interpretation A: `height <= 0` -> 0; for `height >= 1`, `era = (height - 1) / 1,050,000`; `subsidy = 10,000,000,000 >> era` satoshis | D4D Section 23 line 850; D4F Section 7; D4H/ D4H1 |
| D4D-002A | Maximum monetary supply | 210,000,000 FBT = 21,000,000,000,000,000 satoshis; 1 FBT = 100,000,000 satoshis; 8 decimal places | D4F Section 9 line 104; D4F Section 6; D4H1 Section 3 |
| D4D-002B | Monetary validation architecture | Option 2: preserve Bitcoin global `MAX_MONEY`; enforce Fairbit maximum through chain-specific `Consensus::MonetaryRules`; keep chain context | D4F Section 10 line 105; D4H1 Section 3 |
| D4D-003 | Test-network disposition | Option A: preserve provisional test profile separately (500 FBT, 210,000 blocks, 600 seconds); it is not production policy | D4F Section 11 line 106; D4H1 Section 3 |
| Phase C / D4B | Production parameters | 100 FBT initial subsidy; 1,050,000-block halving interval; 60-second target spacing; 210,000,000 FBT theoretical maximum; genesis reward 0; no premine; integer-only right shift; downward rounding; residual dust unissued | Phase C Sections 2, 4; D4B Sections 3–4; D4F Section 12 |

### 5.1 Approved production schedule (Interpretation A)

| Height | Era | Subsidy (satoshis) | Subsidy (FBT) |
|---:|---:|---:|---:|
| <= 0 | N/A | 0 | 0 |
| 1 | 0 | 10,000,000,000 | 100 |
| 1,050,000 | 0 | 10,000,000,000 | 100 |
| 1,050,001 | 1 | 5,000,000,000 | 50 |
| 2,100,000 | 1 | 5,000,000,000 | 50 |
| 2,100,001 | 2 | 2,500,000,000 | 25 |
| 34,650,001 | 33 | 1 | 0.00000001 |
| 35,700,000 | 33 | 1 | 0.00000001 |
| 35,700,001 | 34 | 0 | 0 |

Independent results:

| Property | Value |
|---|---:|
| Nonzero eras | 34 (eras 0–33) |
| Era 33 subsidy | 1 satoshi |
| Era 34 subsidy | 0 |
| Last nonzero subsidy block | 35,700,000 |
| First zero-subsidy block | 35,700,001 |
| Total scheduled issuance | 20,999,999,988,450,000 satoshis |
| Total in FBT | 209,999,999.8845 FBT |
| Residual below maximum | 11,550,000 satoshis |
| Residual in FBT | 0.1155 FBT |

The production maximum (210,000,000 FBT) intentionally exceeds the scheduled
issuance. The residual remains unissued. The monetary maximum is a validation
limit, not a promised issuance amount.

### 5.2 Formula note required by the phase

The approved halving relation is the integer right-shift operation:

```
S(n) = S(0) >> n = floor(S(0) / 2^n)
```

where `S(0) = 10,000,000,000` satoshis and `n` is the completed era index.
Floating-point calculations must not be used. The repository uses `CAmount`
(`int64_t`) satoshi units and `COIN = 100,000,000`. The existing implementation
in `src/consensus/monetary.h:57-94` implements this with `subsidy >>= era`.

---

## 6. Existing Provisional Monetary Implementation

The current implementation is provisional for the existing Fairbit test chains.
It is preserved and must not be changed in Stage 1.

| Parameter | Provisional value | Source |
|---|---:|---|
| Initial subsidy | 500 FBT = 50,000,000,000 satoshis | `src/kernel/chainparams.cpp:700` (testnet), `:793` (regtest) |
| Halving interval | 210,000 blocks | `src/kernel/chainparams.cpp:698` (testnet), `:791` (regtest) |
| Target spacing | 600 seconds | `src/kernel/chainparams.cpp:712` (testnet), `:805` (regtest) |
| Monetary maximum | 210,000,000 FBT = 21,000,000,000,000,000 satoshis | `src/kernel/chainparams.cpp:699` (testnet), `:792` (regtest) |
| Subsidy schedule | `FAIRBIT_ELIGIBLE_BLOCKS` (Interpretation A) | `src/kernel/chainparams.cpp:701`, `:794` |
| Nonzero eras | 36 (eras 0–35) | Existing tests, provisional schedule |
| Last nonzero height | 7,560,000 | Existing `fairbit_subsidy_vectors` |
| First zero height | 7,560,001 | Existing `fairbit_subsidy_vectors` |
| Total provisional issuance | 20,999,999,996,850,000 satoshis | Existing tests |
| Provisional residual | 3,150,000 satoshis | Existing tests |

Production vs provisional comparison:

| Parameter | Production (approved) | Provisional test profile |
|---|---:|---:|
| Initial subsidy | 100 FBT | 500 FBT |
| Halving interval | 1,050,000 blocks | 210,000 blocks |
| Target spacing | 60 seconds | 600 seconds |
| Maximum | 210,000,000 FBT | 210,000,000 FBT |
| Schedule | Interpretation A | Interpretation A |

The production 60-second target spacing is not implemented in
`src/kernel/chainparams.cpp`; the test chains use 600 seconds. There is no
production `ChainType::FAIRBIT` in `src/util/chaintype.h`, and no production
chain class in `src/kernel/chainparams.cpp`. The existing `MonetaryRules` type
carries `max_money`, `initial_subsidy`, `halving_interval` and `schedule`; it
does not carry target spacing.

---

## 7. D.4H.1 Findings Revalidation

| D.4H.1 finding | Measured state in D.4H.2 | Result |
|---|---|---|
| `src/test/monetary_tests.cpp` has 10 registered cases | `grep` finds 8 `BOOST_AUTO_TEST_CASE` + 2 `BOOST_FIXTURE_TEST_CASE` = 10; suite at line 88, end at line 624 | Confirmed |
| Eight use `BOOST_AUTO_TEST_CASE` | Lines 90, 186, 212, 280, 326, 370, 411, 435 | Confirmed |
| Two use `BOOST_FIXTURE_TEST_CASE` | Lines 512 and 569 | Confirmed |
| Earlier 8 count excluded fixture cases | Same 8 auto cases; D.4H counted only `BOOST_AUTO_TEST_CASE` | Confirmed |
| `src/test/CMakeLists.txt:70` registers monetary source | Line 70 is `monetary_tests.cpp`; `fairbit_tests.cpp` line 71 | Confirmed |
| A CTest registration exists | `build/src/test/CTestTestfile.cmake:135` adds `monetary_tests` with `--run_test=monetary_tests` | Confirmed |
| `--list_content` enumerates all 10 cases | Ran read-only `--list_content`; lists the same 10 names under `monetary_tests` | Confirmed |
| Existing tests primarily cover provisional schedule | `fairbit_subsidy_vectors` uses 500 FBT, 210,000 interval, 36 eras and total 20,999,999,996,850,000 | Confirmed |
| Production maximum 210,000,000 FBT covered | Rules, parsing, transaction, input/fee, `GetValueOut`, signing and fee-args tests assert 21,000,000,000,000,000 and max+1 boundaries | Confirmed |
| No tests executed in D.4H.1 | D.4H.2 also executed no test cases; only `--list_content` | Confirmed for D.4H.2; D.4H.1 historical record shown |
| Recommendation A | D.4H.1 Section 19 recommends Stage 1 test-only authorization request | Confirmed |
| Stage 2 conditional on Gate G1 | D.4H1 Sections 13 and 17.2 | Confirmed |
| Implementation unauthorized | Status remains `OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED` | Confirmed |
| Source line count in D.4H.1 says lines 1–662 | Actual file is 624 lines; all test line numbers and names match | **Minor D.4H.1 documentation error; no source change** |

Baseline revalidation:

- Branch, HEAD and origin match D.4H.1.
- 82 modified tracked files; 0 staged; diff stat unchanged; `git diff --check`
  exit 0.
- Untracked counts 65 / 68 include D.4H.1 report; expected +1 from D.4H.1's
  64 / 67 baseline.
- Root file `5` remains 0 bytes.
- `src/test/monetary_tests.cpp` mtime remains 2026-12-17 14:07:40, size 29,169
  bytes; `build/bin/test_bitcoin` remains 649,193,288 bytes, mtime
  2026-12-18 09:11:50. The binary is newer than the source.
- No test or production file was changed between D.4H.1 and D.4H.2.

---

## 8. Existing Monetary Test Inventory

Source: `src/test/monetary_tests.cpp` (624 lines). Suite:
`BOOST_AUTO_TEST_SUITE(monetary_tests)` at line 88; end at line 624.
Registration: `src/test/CMakeLists.txt:70`; CTest entry at
`build/src/test/CTestTestfile.cmake:135`.

| # | Test name | Type | Purpose | Source location | Function under test | Inputs | Key assertions | Schedule tested | Relevance to approved production schedule | Sufficiency |
|---:|---|---|---|---:|---|---|---|---|---|---|
| 1 | `monetary_rules_defaults_and_validity` | `BOOST_AUTO_TEST_CASE` | Bitcoin defaults, synthetic Fairbit rules, `Params::GetMonetaryRules`, invalid config rejection | 90–184 | `Consensus::MonetaryRules`, `MoneyRange`, `IsValid`, `BitcoinMonetaryRules`, `Consensus::Params::GetMonetaryRules` | Default rules, `FairbitRules()`, synthetic `Params`, 9 invalid rule variants | BTC fields = `MAX_MONEY`/50 COIN/210,000/`BITCOIN_HALVING`; Fairbit max 210M, subsidy 500 FBT, interval 210,000, `FAIRBIT_ELIGIBLE_BLOCKS`; range boundaries; invalid configs rejected; invalid schedule `GetSubsidy(1)==0` | Bitcoin defaults + provisional Fairbit fixture + production max | Covers production max and API validity; **does not** test production 100 FBT/1,050,000 values | Partial; production schedule missing |
| 2 | `bitcoin_subsidy_preserved` | `BOOST_AUTO_TEST_CASE` | Bitcoin subsidy regression | 186–210 | `GetBlockSubsidy` with Bitcoin `Consensus::Params` | Synthetic Bitcoin params; heights 0,1,209,999,210,000,210,001,420,000,6,930,000,13,440,000; 64-era loop | Values 50/25/1.25/0 COIN at boundaries; total `2'099'999'997'690'000` | Bitcoin `BITCOIN_HALVING` | Regression only; not Fairbit production | Sufficient as regression; not production Fairbit |
| 3 | `fairbit_subsidy_vectors` | `BOOST_AUTO_TEST_CASE` | Provisional Fairbit schedule and total supply | 212–278 | `MonetaryRules::GetSubsidy`, `GetBlockSubsidy` | Synthetic `FairbitRules()` and synthetic `Params`; 36-era vector | Height 0 = 0; height 1 = 500 FBT; 210,000/210,001; 420,000/420,001; 7,350,000/7,350,001; 7,560,000/7,560,001; negative/INT_MIN/INT_MAX; all era endpoints; total `20'999'999'996'850'000`; residual `3'150'000`; `GetBlockSubsidy` agreement | Provisional 500 FBT / 210,000 | Tests the same Interpretation A code path but with **provisional values**; not approved production | Incomplete for production schedule |
| 4 | `fairbit_monetary_parsing_and_compression_boundaries` | `BOOST_AUTO_TEST_CASE` | Parsing, fee-rate and amount compression boundaries | 280–324 | `ParseMoney`, `AmountFromValue`, `ParseFeeRate`, `CompressAmount`, `DecompressAmount` | Strings `210000000.00000000`, `22000000...`, `21000000...`, over-precision, negative, `92233720368.54775808`, `1e8`; `UniValue`; compression values 0, `MAX_MONEY`, `21'000'000'000'000'000`, 1,000,000 | Explicit Fairbit max accepts exact max, rejects max+1/negative/over-precision; single-arg defaults preserve Bitcoin limit; compression round-trips; fee rate rejects >= 1 coin | Production max (schedule-independent) + Bitcoin defaults | Covers production max 210M; schedule-independent; contains repeated assertions/comments from an earlier fix | Sufficient for parsing/max; no production subsidy |
| 5 | `chain_aware_fee_argument_parsing` | `BOOST_AUTO_TEST_CASE` | Fee argument parsing for Fairbit testnet vs Bitcoin main | 326–368 | `CreateChainParams`, `node::ReadMiningArgs`, `ApplyArgsManOptions` | `ChainType::FAIRBIT_TESTNET`, `ChainType::MAIN`; `-blockmintxfee`, `-minrelaytxfee`, `-incrementalrelayfee`, `-dustrelayfee` values 22,000,000 and invalid strings | Fairbit accepts 22M fee arg; Bitcoin rejects; invalid values rejected; `210000001` rejected on Fairbit | Provisional Fairbit testnet chain (500 FBT/210,000) + production max | Uses provisional chain; no production chain or production schedule | Not production schedule; sufficient for test-chain fee parsing |
| 6 | `cross_chain_transaction_checks` | `BOOST_AUTO_TEST_CASE` | `CheckTransaction` output limits and overflow, Bitcoin vs Fairbit | 370–409 | `CheckTransaction(tx, state, money)` | Synthetic `BitcoinMonetaryRules()` and `FairbitRules()`; outputs `MAX_MONEY+1`, `FAIRBIT_MAX_MONEY`, max+1, split max, split+1, 3 x max, -1 | Bitcoin rejects above Bitcoin max; Fairbit accepts above Bitcoin max up to fair max; max accepted; max+1 rejected `bad-txns-vout-toolarge`; aggregate overflow rejected `bad-txns-txouttotal-toolarge`; negative rejected | Production max (schedule-independent) + synthetic Fairbit fixture | Covers production max and transaction pre-add guards; no subsidy | Sufficient for limits; no schedule |
| 7 | `get_value_out_explicit_limits` | `BOOST_AUTO_TEST_CASE` | Explicit `GetValueOut` limit and throw behavior | 411–433 | `CTransaction::GetValueOut(max_money)` | Transactions above BTC max, at fair max, above fair max, negative; limits `MAX_MONEY`, `FAIRBIT_MAX_MONEY`, `FAIRBIT_MAX_MONEY-1` | Throws `std::runtime_error("GetValueOut: value out of range")` when over limit; returns exact value within limit | Production max (schedule-independent) | Covers production max boundary; no subsidy | Sufficient for helper |
| 8 | `cross_chain_check_tx_inputs` | `BOOST_AUTO_TEST_CASE` | `CheckTxInputs` input/output/fee limits and overflow | 435–510 | `Consensus::CheckTxInputs` | `CCoinsViewCache`; single/multi coin inputs; 500 inputs of max; btc/fair rules | Input above BTC max accepted on fair, rejected on btc; exact fair max accepted fee = max; max+1 rejected; BTC max accepted on btc; belowout rejected; 500 inputs rejected `bad-txns-inputvalues-outofrange` | Production max (schedule-independent) + synthetic Fairbit fixture | Covers production max, fee and overflow; no subsidy | Sufficient for limits; no schedule |
| 9 | `connect_block_accumulated_fee_overflow` | `BOOST_FIXTURE_TEST_CASE` (`FairbitTestChain100Setup`) | Block connection rejects accumulated fee overflow | 512–567 | `AcceptBlock`, `Chainstate::ConnectBlock`, `Consensus::Params::GetMonetaryRules` | `TestChain100Setup{ChainType::FAIRBIT_REGTEST}`; two transactions each spending one `money.max_money` coin to zero output; coinbase; PoW loop | `AcceptBlock` succeeds; `ConnectBlock(fJustCheck=true)` fails with `bad-txns-accumulated-fee-outofrange` | Provisional Fairbit regtest chain | Uses real test chain; verifies accumulated fee guard; no production values or production chain | Partial for consensus; production schedule missing |
| 10 | `signing_chain_monetary_limits` | `BOOST_FIXTURE_TEST_CASE` (`BasicTestingSetup`) | Signing and `SignTransaction` chain monetary limits | 569–623 | `MutableTransactionSignatureCreator`, `SignTransaction` | Deterministic key; 1,000-satoshi output; coin map; explicit default and `FAIRBIT_MAX_MONEY` limits | Default creator accepts `MAX_MONEY`, rejects `MAX_MONEY+1`; Fairbit creator accepts `MAX_MONEY+1` and fair max, rejects fair max+1/negative; default `SignTransaction` rejects above BTC max with "Input amount out of range"; fair-limit accepts it | Production max (schedule-independent) | Covers production max in signing; no subsidy | Sufficient for signing limits; no schedule |

No existing test case asserts 100 FBT, 1,050,000, 35,700,000/35,700,001,
20,999,999,988,450,000, or 11,550,000. All existing tests call real production
functions; expected monetary values are separate precomputed constants/vectors,
not duplicated production logic.

---

## 9. Production Monetary Source Dependencies

The following production files are relevant to monetary behaviour. All are
**read-only inspection only** for Stage 1 and must remain unchanged. None is
permitted for modification in Stage 1.

| Path | Relevant symbols and lines | Role | Stage 1 treatment |
|---|---|---|---|
| `src/consensus/amount.h` | `CAmount` 12; `COIN` 15; `MAX_MONEY` 26; global `MoneyRange` 27 | Global Bitcoin monetary constants; must remain Bitcoin defaults | Read-only; no change |
| `src/consensus/monetary.h` | `SubsidySchedule` 17–22; `MonetaryRules` 30–34; `MoneyRange` 36–39; `IsValid` 41–54; `GetSubsidy` 57–94; `BitcoinMonetaryRules` 98–104; `static_assert`s 103–104 | Chain-specific monetary rules and Interpretation A formula | Read-only; no change |
| `src/consensus/params.h` | `nSubsidyHalvingInterval` 91; `nMaxMoney` 93; `nInitialSubsidy` 95; `subsidy_schedule` 97; `GetMonetaryRules` 133–135 | Chain consensus monetary fields and adapter to `MonetaryRules` | Read-only; no change |
| `src/kernel/chainparams.cpp` | `FairbitTestNetParams` 692–716 (fields 698–701, spacing 712); `FairbitRegTestParams` 786–808 (fields 791–794, spacing 805) | Provisional Fairbit test-chain parameters; no production chain class | Read-only; no change; provisional values preserved |
| `src/util/chaintype.h` | `ChainType` enum; no production `FAIRBIT` | Production identity is absent | Read-only; no addition |
| `src/validation.cpp` | `GetBlockSubsidy` 1834–1837; `CheckBlock` 3921–3972 (uses rules at 3924, calls `CheckTransaction` at 3965); fee accumulation guard 2534–2539; coinbase reward check 2602–2606; mempool `CheckTxInputs` call 890 | Consensus subsidy, transaction/block/coinbase validation | Read-only; no change |
| `src/consensus/tx_check.cpp` | `CheckTransaction` 19–67 (output checks 34–40) | Context-free transaction output limits with chain `money` | Read-only; no change |
| `src/consensus/tx_verify.cpp` | `Consensus::CheckTxInputs` 170–220 (input guard 191–193; `GetValueOut` 201; fee check 209–211) | Input/output/fee monetary validation | Read-only; no change |
| `src/primitives/transaction.cpp` | `CTransaction::GetValueOut(CAmount max_money)` 98–108 | Aggregate output/value check with explicit limit | Read-only; no change |
| `src/node/miner.cpp` | `block_reward` 190–192; `nFees += entry.GetFee()` 287; max threshold 455–458 | Miner subsidy/fee accumulation | Read-only in Stage 1; deferred Stage 3 |
| `src/node/mining_args.cpp`, `src/node/mempool_args.cpp` | Fee argument parsing uses chain rules | Startup/policy fee parsing | Read-only; no change |
| `src/util/moneystr.cpp` | `ParseMoney` overloads (45–48 default; explicit max) | Parsing defaults and chain-aware overload | Read-only; no change |
| `src/rpc/util.cpp` | `AmountFromValue`, `ParseFeeRate` defaults and explicit overloads around 117–130 | RPC amount parsing | Read-only; no change |
| `src/script/sign.h`, `src/script/sign.cpp`, `src/common/types.h` | `SignOptions::max_money`, signing limit parameters | Signing chain context | Read-only; no change |
| `src/wallet/wallet.cpp`, `src/wallet/scriptpubkeyman.h`, `src/wallet/receive.cpp` | Wallet monetary checks and fallback (`wallet.cpp:3016`, `3037–3111`) | Wallet policy/application layer | Read-only; deferred Stage 4 |
| `src/bitcoin-tx.cpp` | Local amount parsing and global `MoneyRange` | Offline tool policy | Read-only; owner decision D4H-002 |
| `src/qt/forms/overviewpage.ui`, `src/qt/bitcoinunits.cpp` | Stale 21M BTC labels; chain-aware max helper | GUI display | Read-only; deferred Stage 5 |
| `src/ipc/capnp/mining.capnp`, `src/ipc/test/ipc_tests.cpp` | `maxMoney` schema constant | IPC interface | Read-only; deferred Stage 5 |
| `src/kernel/bitcoinkernel.cpp` | Context-free and chain-aware `CheckTransaction` overloads 1557, 1566 | Kernel API | Read-only; no Stage 1 dependency |
| `src/test/monetary_tests.cpp` | Current 10 cases | Stage 1 only allowed test file | **Allowed only for test additions if authorized** |
| `src/test/CMakeLists.txt` | Registration at line 70 | Build/test registration | Read-only; no change |
| `src/test/fairbit_tests.cpp` | Existing 5 Fairbit tests | Existing test coverage | Read-only in Stage 1; Stage 2 additions require separate authorization |

The Stage 1 test additions must not change any of these production files, the
provisional chain parameters, the global `MAX_MONEY`, or the `MoneyRules`
implementation. If a test reveals a production defect, Stage 1 must stop and
report it; fixing it requires a separate explicit authorization.

---

## 10. Approved Schedule Test Coverage Assessment

| Approved production property | Expected approved value | Current coverage | Status |
|---|---|---|---|
| Initial subsidy at height 1 | 100 FBT = 10,000,000,000 satoshis | Existing tests assert 500 FBT on provisional fixture | **NOT COVERED** |
| Last block of era 0 | Height 1,050,000 = 100 FBT | Existing boundary is 210,000 = 500 FBT (provisional) | **NOT COVERED** |
| First halving block | Height 1,050,001 = 50 FBT | Existing boundary is 210,001 = 250 FBT (provisional) | **NOT COVERED** |
| Subsequent halvings | Era 2 at 2,100,001 = 25 FBT; general right shift | Existing eras 0–35 checked with provisional values | **PARTIALLY COVERED** (formula path only; production values absent) |
| Last nonzero block | Height 35,700,000 = 1 satoshi | Existing boundary 7,560,000 = 1 sat (provisional) | **NOT COVERED** |
| First zero-subsidy block | Height 35,700,001 = 0 | Existing 7,560,001 = 0 (provisional) | **NOT COVERED** |
| Negative/zero height | <= 0 -> 0 | `fairbit_subsidy_vectors`: -1, INT_MIN, 0 = 0; `fairbit_tests` same | **COVERED** for formula; production fixture version still needed for G1 consistency |
| Total scheduled issuance | 20,999,999,988,450,000 satoshis | Existing total 20,999,999,996,850,000 (provisional) | **NOT COVERED** |
| Residual below maximum | 11,550,000 satoshis | Existing residual 3,150,000 (provisional) | **NOT COVERED** |
| Production maximum | 21,000,000,000,000,000 satoshis | Existing `MonetaryRules`, parsing, transaction, input, `GetValueOut`, signing tests | **COVERED** |
| Maximum + 1 rejection | 21,000,000,000,000,001 rejected | Existing same tests | **COVERED** |
| Bitcoin global limit remains 2,100,000,000,000,000 | Global `MAX_MONEY` and `MoneyRange` unchanged | Existing BTC rules/parsing/transaction/input tests | **COVERED** |
| Provisional test profile preserved | 500 FBT, 210,000, 600 seconds | Existing `fairbit_tests` and `monetary_tests` use provisional values | **COVERED** historically; not re-run in D.4H.2 |
| 60-second production spacing | Approved production parameter | No production chain or spacing test exists; chainparams uses 600s | **NOT COVERED / OUT OF STAGE 1 SCOPE** (requires production chain work) |

Conclusion: the approved production maximum is covered, but the approved
production subsidy schedule and total issuance are not. The production
schedule gap is the central reason Stage 1 is required.

---

## 11. Identified Test Gaps

| Gap ID | Gap | Current evidence | Stage 1 required? |
|---|---|---|---|
| G-01 | No production `MonetaryRules` fixture with 100 FBT, 1,050,000, `FAIRBIT_ELIGIBLE_BLOCKS`, 210M max | `FairbitRules()` at lines 59–65 uses 500 FBT / 210,000 | Yes |
| G-02 | No production-value first-subsidy/first-halving boundary assertions | `fairbit_subsidy_vectors` uses 210,000/210,001 | Yes |
| G-03 | No production-value subsequent halving boundaries, final nonzero block, first zero block | Provisional schedule only | Yes |
| G-04 | No production total issuance or residual assertion | Only provisional total/residual asserted | Yes |
| G-05 | No direct Fairbit `MoneyRange(0)`, `MoneyRange(1)` or one-satoshi transaction/input/parsing boundaries | Existing tests use max boundaries; `btc.MoneyRange(0)` exists but fair range 0/1 not asserted directly | Yes |
| G-06 | No production-value `CheckTransaction`/`GetValueOut`/`CheckTxInputs`/fee boundary tests | Existing tests use `FairbitRules()` with provisional schedule but same max; production fixture should be used to verify approved rules | Yes |
| G-07 | No production-value parsing/signing limit test using production `MonetaryRules` | Existing tests use max 210M but provisional constants; verify chain-aware max and defaults | Yes |
| G-08 | No focused Bitcoin regression guard covering global constant, global range, Bitcoin rules, Bitcoin subsidy, and Fairbit isolation | Existing tests cover pieces; D.4H1 proposed dedicated guard | Yes (proposed) |
| G-09 | No explicit provisional-profile preservation guard in Stage 1 suite | Existing tests use provisional values, but no single guard asserts all provisional fields | Yes (proposed) |
| G-10 | No block-level/coinbase production-value consensus tests | `CheckBlock`, coinbase reward and `ConnectBlock` not tested with production schedule | No for Stage 1; Stage 2 |
| G-11 | No context-free kernel `CheckTransaction` test | `src/kernel/bitcoinkernel.cpp:1557` uses `BitcoinMonetaryRules()`; no kernel test target in current build configuration | No for Stage 1; separate kernel scope |
| G-12 | No production 60-second spacing test | No production chain type; chainparams uses 600s | No; out of Stage 1; production chain scope |

---

## 12. Proposed Stage 1 Test Change Inventory

### 12.1 Category A — Required test additions

All additions are in `src/test/monetary_tests.cpp` inside the existing
`BOOST_AUTO_TEST_SUITE(monetary_tests)`. All are test-only. None can affect
production behavior. Proposed helper additions:

- Constants (names to be implemented locally, avoiding collision):
  - `PRODUCTION_FAIRBIT_MAX_MONEY = 210'000'000 * COIN = 21'000'000'000'000'000`
  - `PRODUCTION_FAIRBIT_INITIAL_SUBSIDY = 100 * COIN = 10'000'000'000`
  - `PRODUCTION_FAIRBIT_HALVING_INTERVAL = 1'050'000`
  - `PRODUCTION_FAIRBIT_TOTAL_ISSUANCE = 20'999'999'988'450'000`
  - `PRODUCTION_FAIRBIT_ROUNDING_RESIDUAL = 11'550'000`
- Helpers:
  - `ProductionFairbitRules()` returning
    `Consensus::MonetaryRules{PRODUCTION_FAIRBIT_MAX_MONEY,
    PRODUCTION_FAIRBIT_INITIAL_SUBSIDY, PRODUCTION_FAIRBIT_HALVING_INTERVAL,
    Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS}`.
  - `ProductionFairbitParams()` returning a synthetic `Consensus::Params` with
    those four fields, and Bitcoin defaults otherwise.

No other file changes are required. No existing test case is removed, renamed,
or weakened.

| # | Proposed test name | Existing function/test context | Proposed addition | Reason | Expected assertion | Relation to approved spec | Production impact | Test-only? |
|---:|---|---|---|---|---|---|---|---|
| 1 | `production_fairbit_rules_and_range` | New test in `monetary_tests` suite; uses `MonetaryRules`, `Params::GetMonetaryRules` | Add production rules fixture and range/boundary checks | Establish the approved production rule object without a production chain | `IsValid()` true; `MoneyRange(0)` and `MoneyRange(1)` true; `MoneyRange(MAX_MONEY)` true; `MoneyRange(MAX_MONEY+1)` true; `MoneyRange(FAIRBIT_MAX_MONEY)` true; `MoneyRange(FAIRBIT_MAX_MONEY+1)` false; `MoneyRange(-1)` false; `Params::GetMonetaryRules` equals production fields; global `MAX_MONEY` and global `MoneyRange` unchanged | D4D-001, D4D-002A, D4D-002B | None | Yes |
| 2 | `production_fairbit_subsidy_vectors` | New test; uses `MonetaryRules::GetSubsidy` and `GetBlockSubsidy` | Add 34-era integer vector and boundary checks with production values | Close the central production schedule gap | Heights -1, INT_MIN, 0 -> 0; 1 and 1,050,000 -> 10,000,000,000; 1,050,001 and 2,100,000 -> 5,000,000,000; 2,100,001 -> 2,500,000,000; 34,650,001 and 35,700,000 -> 1; 35,700,001 and INT_MAX -> 0; all 34 era endpoints match independent shift vector; total = 20,999,999,988,450,000; residual = 11,550,000; 34 nonzero eras; `GetBlockSubsidy` agrees with `GetSubsidy` | D4D-001; Phase C; D4B | None | Yes |
| 3 | `production_fairbit_transaction_boundaries` | New test; uses `CheckTransaction(tx, state, money)` | Add production-rule and Bitcoin comparison transaction boundary checks | Verify chain-specific output limits and pre-add guards with approved rules | Zero and 1-sat output accepted; exact fair max accepted; fair max+1 rejected `bad-txns-vout-toolarge`; two outputs summing to fair max accepted; sum max+1 rejected `bad-txns-txouttotal-toolarge`; three max outputs rejected; negative output rejected `bad-txns-vout-negative`; Bitcoin rules reject fair-above-Bitcoin values | D4D-002A, D4D-002B | None | Yes |
| 4 | `production_fairbit_get_value_out_boundaries` | New test; uses `CTransaction::GetValueOut(max_money)` | Add explicit production-max, max-1, max+1, aggregate and negative checks | Verify shared value helper boundary and exception behavior | Within-limit totals return exact value; over-limit/negative/aggregate-overflow throws `std::runtime_error("GetValueOut: value out of range")`; `FAIRBIT_MAX_MONEY` accepted, `FAIRBIT_MAX_MONEY - 1` and `FAIRBIT_MAX_MONEY + 1` behavior verified | D4D-002A, D4D-002B | None | Yes |
| 5 | `production_fairbit_input_and_fee_boundaries` | New test; uses `Consensus::CheckTxInputs`, `CCoinsViewCache` | Add production input/output/fee and overflow checks | Verify chain-specific input and fee validation with approved rules | 1-sat and max inputs accepted; fee = max accepted; max+1 input rejected `bad-txns-inputvalues-outofrange`; belowout rejected `bad-txns-in-belowout`; 500 max inputs rejected before signed overflow; Bitcoin rules reject fair-only input; no output above max passed directly to `CheckTxInputs` without prior `CheckTransaction` contract note | D4D-002A, D4D-002B | None | Yes |
| 6 | `production_fairbit_parsing_and_signing_limits` | New test; uses `ParseMoney`, `AmountFromValue`, `ParseFeeRate`, `MutableTransactionSignatureCreator`, `SignTransaction` | Add production-max chain-aware and default-limit checks | Verify D4H-001 behavior without changing legacy defaults | Chain-aware parsing and signing accept up to `FAIRBIT_MAX_MONEY`, reject above and negative; single-argument `ParseMoney`, default `AmountFromValue`/`ParseFeeRate`/signing retain Bitcoin `MAX_MONEY`; no global default change | D4D-002A, D4D-002B; D4H-001 | None | Yes |
| 7 | `bitcoin_monetary_regression_preserved` | New test; uses `MAX_MONEY`, global `MoneyRange`, `BitcoinMonetaryRules`, `GetBlockSubsidy`, `CheckTransaction` | Add focused Bitcoin regression guard | Ensure production tests cannot hide a global Bitcoin monetary change | `MAX_MONEY == 2'100'000'000'000'000`; global `MoneyRange(MAX_MONEY)` true, `MAX_MONEY+1` false; Bitcoin rules = `MAX_MONEY`, 50 COIN, 210,000, `BITCOIN_HALVING`; Bitcoin subsidy at 0/210,000/6,930,000 = 50/25/0 COIN; Bitcoin rejects fair-above-Bitcoin transaction | D4D-002B | None | Yes |
| 8 | `fairbit_provisional_profile_preserved` | New test; uses `CreateChainParams(FAIRBIT_TESTNET/FAIRBIT_REGTEST)` | Add guard that the provisional profile remains separate and unchanged | Prevent accidental mixing of production and provisional values | Both test chains: `nMaxMoney == 210'000'000 * COIN`; `nInitialSubsidy == 500 * COIN`; `nSubsidyHalvingInterval == 210'000`; schedule `FAIRBIT_ELIGIBLE_BLOCKS`; `nPowTargetSpacing == 600`; no production chain type added | D4D-003 | None | Yes |

### 12.2 Category B — Required test corrections

**None.**

Reason: Existing tests use Interpretation A consistently with the provisional
profile:

- `fairbit_subsidy_vectors` computes `first_height = era * 210'000 + 1` and
  `last_height = (era + 1) * 210'000`, so era 0 is heights 1 through 210,000
  and the first halving is 210,001. This matches Interpretation A.
- `fairbit_tests::fairbit_monetary_schedule_and_supply` uses the same
  convention.
- No existing test asserts an incorrect height convention for the provisional
  profile.
- Existing tests must remain unchanged under Stage 1 preservation requirements.
- The parsing test has duplicate/legacy comments from an earlier correction,
  but its assertions pass and do not require correction for Stage 1 acceptance.

### 12.3 Category C — Optional test improvements

These are **not required for Stage 1 acceptance** and should not be combined
into the Stage 1 authorization without separate approval:

| Optional item | Reason | Recommendation |
|---|---|---|
| Remove duplicate assertions/comments in `fairbit_monetary_parsing_and_compression_boundaries` | Cleanliness only; existing test is preserved | Defer; do not edit existing tests in Stage 1 |
| Add a shared test helper in a new header | Reduces local duplication | Defer; would require a new file/registration and scope expansion |
| Add context-free kernel `CheckTransaction` test | Kernel API coverage | Separate kernel test scope; current build has no kernel test target |
| Add randomized/property-based era checks | Extra assurance | Optional future; deterministic 34-era vector is sufficient for Gate G1 |
| Add functional tests using provisional test chains | Existing functional coverage | Out of scope; existing functional tests remain historical regression only |
| Add comments documenting production-vs-provisional separation | Documentation clarity | Can be included as comments inside new test code only |

### 12.4 Category D — Out-of-scope work

The following are prohibited in Stage 1 and require separate explicit owner
authorization:

- Changing `src/kernel/chainparams.cpp` to use production values or to add a
  production chain class.
- Adding `ChainType::FAIRBIT` or any production identity, genesis, magic, ports,
  address prefixes, activation, difficulty, checkpoints or minimum chain work.
- Changing `src/consensus/monetary.h`, `src/consensus/amount.h`,
  `src/consensus/params.h`, `src/consensus/tx_check.cpp`,
  `src/consensus/tx_verify.cpp`, `src/primitives/transaction.cpp` or
  `src/validation.cpp`.
- Changing global `MAX_MONEY` or global `MoneyRange`.
- Changing the provisional 500 FBT / 210,000 / 600-second test profile.
- Changing legacy defaults, wallet, RPC, GUI, IPC, miner or offline tool code.
- Adding tests to `src/test/fairbit_tests.cpp` (Stage 2 only if separately
  authorized).
- Adding `CheckBlock`, `ConnectBlock`, coinbase or block-level production
  consensus tests (Stage 2).
- Changing test registration, build configuration, dependencies or historical
  reports.
- Editing existing tests or the existing 10 `monetary_tests` cases.
- Production implementation or production readiness claims.

If any Stage 1 test requires a production code change to pass, that is a
blocker: stop, report the defect, and do not patch production code under the
test-only authorization.

---

## 13. Production Code Protection Plan

### 13.1 Protected production files

At minimum the following production files must remain byte-for-byte unchanged
during Stage 1:

- `src/consensus/amount.h`
- `src/consensus/monetary.h`
- `src/consensus/params.h`
- `src/consensus/tx_check.cpp`, `src/consensus/tx_check.h`
- `src/consensus/tx_verify.cpp`, `src/consensus/tx_verify.h`
- `src/primitives/transaction.cpp`, `src/primitives/transaction.h`
- `src/validation.cpp`, `src/validation.h`
- `src/kernel/chainparams.cpp`
- `src/util/chaintype.h`
- `src/node/miner.cpp`, `src/node/mining_args.cpp`, `src/node/mempool_args.cpp`
- `src/util/moneystr.cpp`, `src/util/moneystr.h`
- `src/rpc/util.cpp` and RPC monetary callers
- `src/script/sign.cpp`, `src/script/sign.h`, `src/common/types.h`
- `src/wallet/wallet.cpp`, `src/wallet/receive.cpp`,
  `src/wallet/scriptpubkeyman.h`
- `src/bitcoin-tx.cpp`
- `src/qt/forms/overviewpage.ui`, `src/qt/bitcoinunits.cpp`
- `src/ipc/capnp/mining.capnp`, `src/ipc/test/ipc_tests.cpp`
- `src/kernel/bitcoinkernel.cpp`, `src/kernel/bitcoinkernel.h`
- `src/test/CMakeLists.txt`
- `src/test/fairbit_tests.cpp`
- All existing `fairbit-docs/` reports
- `build/` build configuration and artifacts except normal rebuild outputs
  produced when testing the authorized `test_bitcoin` target (no config change)

### 13.2 Stage 1 allowed file

Only `src/test/monetary_tests.cpp` is allowed, and only for additions inside the
existing suite. The file remains untracked before and after Stage 1 unless the
owner separately authorizes staging/committing; no staging is authorized here.

### 13.3 Protection checks

Before Stage 1 work:

1. Record `git branch --show-current`, HEAD, origin.
2. Record `git diff --name-only`, `git diff --stat`, `git diff --check`,
   `git diff --cached --name-only`.
3. Record `git status --porcelain=v1` and `-uall`; record untracked files.
4. Record size and mtime of root file `5`, `src/test/monetary_tests.cpp`, and
   `build/bin/test_bitcoin`.
5. Record content hash of `src/test/monetary_tests.cpp` and all protected
   production files, or `git diff` confirmation for tracked files.

After Stage 1 work:

- Diff must show only additions in `src/test/monetary_tests.cpp`.
- All protected files unchanged.
- Existing 10 test cases unchanged (same names, same assertions, same line
  ordering aside from added code below/around them).
- No staged files; no commits; no branch changes.
- `git diff --check` exit 0.
- File `5` unchanged.
- Report build artifact changes separately from source changes.

---

## 14. Stage 1 Validation Procedure

No validation has been executed in D.4H.2. The following is the proposed
procedure for a future authorized Stage 1.

### 14.1 Build target and test binary

- Build target: `test_bitcoin` in the existing `build/` directory.
- Test binary: `build/bin/test_bitcoin`.
- Build command proposed for Stage 1:
  `cmake --build build --target test_bitcoin -j12`
  (or the equivalent `make -C build -j12 test_bitcoin` if the build generator is
  Unix Makefiles; verify actual generator from `build/CMakeCache.txt`).
- Build success proves compilation only, not monetary correctness.
- The rebuild will update `build/bin/test_bitcoin` and object files under
  `build/`; these are build artifacts, not source or test-code changes. Record
  before/after size and timestamp and state that `build/` changed.

### 14.2 Registration and enumeration

- Run `build/bin/test_bitcoin --list_content` (read-only enumeration).
- Confirm all 10 existing cases and the 8 new cases appear under
  `monetary_tests` (expected total 18).
- Confirm CTest registration with:
  `ctest --test-dir build -N -R '^monetary_tests$'`
  or inspect `build/src/test/CTestTestfile.cmake` line 135.
- Registration success is not test success.

### 14.3 Individual test selection

Boost.Test syntax selects a suite/case path:

```
build/bin/test_bitcoin --run_test=monetary_tests/production_fairbit_rules_and_range --log_level=test_suite
build/bin/test_bitcoin --run_test=monetary_tests/production_fairbit_subsidy_vectors --log_level=test_suite
build/bin/test_bitcoin --run_test=monetary_tests/production_fairbit_transaction_boundaries --log_level=test_suite
build/bin/test_bitcoin --run_test=monetary_tests/production_fairbit_get_value_out_boundaries --log_level=test_suite
build/bin/test_bitcoin --run_test=monetary_tests/production_fairbit_input_and_fee_boundaries --log_level=test_suite
build/bin/test_bitcoin --run_test=monetary_tests/production_fairbit_parsing_and_signing_limits --log_level=test_suite
build/bin/test_bitcoin --run_test=monetary_tests/bitcoin_monetary_regression_preserved --log_level=test_suite
build/bin/test_bitcoin --run_test=monetary_tests/fairbit_provisional_profile_preserved --log_level=test_suite
```

### 14.4 Full monetary suite and CTest

```
build/bin/test_bitcoin --run_test=monetary_tests --log_level=test_suite
ctest --test-dir build -R '^monetary_tests$' --output-on-failure
```

Expected Stage 1 result: 18 cases, 18 passed, 0 failed, exit 0 for the suite.
Individual test failure must be treated as Stage 1 failure even if other cases
pass.

### 14.5 Regression validation

At minimum run:

```
build/bin/test_bitcoin --run_test=fairbit_tests --log_level=test_suite
ctest --test-dir build -R '^(amount_tests|compress_tests|transaction_tests|validation_tests|script_tests|rpc_tests|feerounder_tests)$' --output-on-failure
```

The exact available suite names must be confirmed with
`ctest --test-dir build -N` before running. If a named suite is absent from this
build configuration, record that fact and run the available monetary-relevant
suites; do not invent a pass result. Existing `fairbit_tests` must remain 5/5.
Broader full CTest history (154 passed, 1 skipped, 5 not run) is context only;
Stage 1 should record the actual current selected regression results and exit
codes.

### 14.6 Output recording

Capture for each command:

- exact command;
- working directory;
- exit code;
- stdout/stderr or relevant log excerpt;
- test count and individual test names;
- timestamps;
- before/after repository state.

Store evidence in the Stage 1 report; do not add files to the repository except
the one authorized Stage 1 report if separately authorized.

### 14.7 Regression and production protection checks

- `git diff --name-only` against baseline.
- `git diff -- src/test/monetary_tests.cpp` review: additions only.
- `git diff --check` exit 0.
- Check protected production files unchanged.
- Confirm existing 10 tests unmodified.
- Confirm no production chain type or network parameters added.
- Confirm root file `5` unchanged.

### 14.8 Distinguish validation levels

| Level | Evidence | Does not prove |
|---|---|---|
| Compilation success | Build exit 0 and binary linked | Test registration, test pass, consensus correctness |
| Registration success | `--list_content` shows 18 cases; CTest lists suite | Any test passes |
| Individual test success | Selected case exit 0 and `--log_level` output | Other cases, full suite, regression |
| Full monetary suite success | 18/18 cases passed, exit 0 | Broader regression, consensus behavior outside tested APIs, production chain wiring |
| Broader regression success | Selected suites exit 0 and expected counts | Production readiness, Stage 2, production identity |

---

## 15. Gate G1 Acceptance Criteria

Gate G1 is defined here, not passed. It can only be evaluated after separate
Stage 1 authorization and completion. Failure of any mandatory condition blocks
Stage 2 progression until corrected and re-reviewed, unless the owner explicitly
waives a condition in writing.

| Gate | Requirement | Evidence required | Pass condition | Failure condition | Blocks progression? |
|---|---|---|---|---|---|
| G1-01 | Approved specification integrity | Source diff of new tests; review of constants and expected values | All new tests use 100 FBT, 1,050,000, 210,000,000 FBT, `FAIRBIT_ELIGIBLE_BLOCKS`, Interpretation A, exact total/residual; no provisional values used as production expectations | Any production test uses provisional values or wrong convention | Yes |
| G1-02 | First subsidy verification | Test output for `production_fairbit_subsidy_vectors`; review of expected value | Height 1 and height 1,050,000 both assert 10,000,000,000 satoshis (100 FBT) | Missing or wrong first subsidy; off-by-one | Yes |
| G1-03 | First halving verification | Same test output; boundary review | 1,050,000 = 100 FBT; 1,050,001 = 50 FBT; 1,049,999 = 100 FBT if included | Wrong boundary or Interpretation B behavior | Yes |
| G1-04 | Subsequent halving verification | 34-era vector and loop assertions | Era values follow integer right shift and downward truncation; boundaries and final nonzero/zero values match; no floating point | Any mismatch, overflow, or floating-point calculation | Yes |
| G1-05 | Maximum supply verification | Rules/range test, total issuance and residual assertions | Max = 21,000,000,000,000,000 satoshis; MoneyRange max true, max+1 false; total = 20,999,999,988,450,000; residual = 11,550,000; total <= max | Wrong max, wrong total/residual, hard-coded-only expectation without calling real functions | Yes |
| G1-06 | Boundary safety | Transaction/input/GetValueOut/parsing test output | Zero, 1 sat, max, max+1, aggregate max/+1, negative, 500-input overflow, int extreme heights covered as specified | Missing boundary, overflow, or negative rejection | Yes |
| G1-07 | Existing test preservation | Source diff of `monetary_tests.cpp`; test output | Existing 10 cases unchanged and pass; no removed/weakened assertions | Any existing test changed/removed/weakened or failed | Yes |
| G1-08 | Production code preservation | `git diff --name-only`; protected file hashes/review | No production source changed; no chainparams/chaintype/amount/monetary/params/validation/tx files changed | Any production source change or global default change | Yes |
| G1-09 | Test execution | Build output, `--list_content`, suite output, exit codes | All 8 new and 10 existing cases pass; `monetary_tests` reports 18/18; exit 0 | Build failure, registration failure, any failing/skipped new test | Yes |
| G1-10 | Regression validation | `fairbit_tests` output, selected broader regression output and exit codes | `fairbit_tests` 5/5 pass; selected Bitcoin/consensus/parsing regression suites pass; no unexplained failure | Any regression failure or missing required suite without explanation | Yes |
| G1-11 | Repository preservation | Before/after branch, HEAD, status, diff, diff check, file `5`, untracked counts, line/size records | Only new Stage 1 report (if authorized) and allowed test additions exist; no staging/commits; file `5` preserved; no unexpected file changes | Unexpected file change, staging, commit, branch change, deleted/modified file | Yes |

Additional G1 review requirements:

- The Stage 1 report must record exact commands, exit codes, test names/counts,
  diff stat, and preservation checks.
- The report must state that tests passing against synthetic rules do not prove
  a production chain exists or that production consensus wiring is complete.
- The owner reviews Gate G1 evidence and explicitly decides whether to authorize
  Stage 2. Gate G1 passing does not itself authorize Stage 2.

---

## 16. Stage 2 Separation and Dependencies

### 16.1 What Stage 2 is expected to accomplish

Stage 2 is the consensus monetary validation verification phase, based on the
D.4H proposal and the approved D4D-002B architecture. It should add tests that
verify chain-specific monetary maximum enforcement in consensus-critical paths,
without changing subsidy policy or production network configuration:

- `src/consensus/tx_check.cpp`: `CheckTransaction` output limits and pre-add
  aggregate guard.
- `src/consensus/tx_verify.cpp`: `CheckTxInputs` input, output and fee limits.
- `src/primitives/transaction.cpp`: `GetValueOut(max_money)` boundary behavior.
- `src/validation.cpp`: `CheckBlock` chain-rule propagation,
  `GetBlockSubsidy` production-value agreement, `ConnectBlock` accumulated-fee
  and coinbase limits.
- Chain-isolation tests comparing Bitcoin rules, synthetic production Fairbit
  rules, and existing provisional Fairbit test chains.

No consensus source change is currently proposed. If a Stage 2 test reveals a
real defect, Stage 2 must stop and a separately authorized defect scope must
name the exact function and change.

### 16.2 Files that might eventually be involved

- Allowed test files under a separate Stage 2 authorization:
  `src/test/monetary_tests.cpp`; `src/test/fairbit_tests.cpp` only if explicitly
  allowed for chain-fixture tests.
- Production files under read-only inspection: `src/consensus/tx_check.*`,
  `src/consensus/tx_verify.*`, `src/primitives/transaction.*`,
  `src/validation.*`, `src/consensus/monetary.h`, `src/consensus/params.h`,
  `src/consensus/amount.h`, `src/kernel/chainparams.cpp`,
  `src/util/chaintype.h`, `src/node/mempool_args.cpp`,
  `src/node/mining_args.cpp`, `src/txmempool.*`.
- No production file is permitted for change under the baseline Stage 2 scope.

### 16.3 Stage 2 dependencies on Stage 1

- Gate G1 must pass and the owner must review the Stage 1 report.
- The production rules fixture, constants and subsidy vectors from Stage 1
  should be reused to avoid conflicting expected values.
- Stage 1 establishes the provisional-vs-production separation and existing-test
  preservation baseline.
- Outstanding design question: whether Stage 2 uses a synthetic chain-state
  harness for production coinbase/block connection or relies on the existing
  `FAIRBIT_REGTEST` provisional fixture. This must be decided before Stage 2
  authorization.

### 16.4 Outstanding decisions

- D4H-002: offline `bitcoin-tx` policy; not needed for Stage 1/2.
- D4H-004: GUI unit naming; not needed for Stage 1/2.
- D4H-007: GUI/IPC/fuzz build environment; not needed for Stage 1/2.
- D4H-010 through D4H-013: production chain identity, genesis, activation,
  difficulty/network; separate owner decisions, not Stage 1/2.
- D4H-014: Stage 1 authorization — requested in this report, not approved.
- D4H-015: Stage 2 authorization — conditional on Gate G1, not approved.
- D4H-016: Stage 3 and later production-dependent work — not approved.

### 16.5 Explicit separation statement

**Approval of Stage 1 does not authorize Stage 2.**

Stage 1 is test-only and does not authorize production implementation,
consensus changes, production chain identity, genesis, activation, difficulty,
mining, wallet, RPC, GUI, IPC or launch. Stage 2 requires a separate written
owner authorization after Gate G1.

---

## 17. Technical Risk Assessment

| Risk | Classification | Evidence | Impact | Mitigation |
|---|---|---|---|---|
| Incorrect height convention in new tests | **Critical** | Interpretation A vs B differs by 100 FBT at first halving; D4D-001 approves A | Tests could validate wrong consensus boundaries | Use approved Interpretation A exactly: height 1 = 100 FBT, 1,050,000 = 100 FBT, 1,050,001 = 50 FBT; independent integer vector; owner review |
| Production monetary code accidentally changed | **Critical** | Stage 1 touches source-adjacent test file; working tree has 82 modified tracked files | Consensus behavior or Global `MAX_MONEY` could change unnoticed | One allowed test file; diff review; protected file checks; no production source edits; stop on any source diff |
| Integer rounding/residual miscalculation | **Critical** | D.4F lines 156–157 contain a documentation error; true residual 11,550,000 comes from popcount 11 × 1,050,000 | A test could assert a wrong total/residual or use floating point | Use independent integer derivation; assert total 20,999,999,988,450,000 and residual 11,550,000; no floating point |
| Existing global Bitcoin `MAX_MONEY` changed or bypassed | **Critical** | D4D-002B requires preserving global Bitcoin limit; `src/consensus/amount.h:26-27` | Bitcoin consensus regression | New Bitcoin regression guard; assert global constant and global `MoneyRange`; no edits to `amount.h` |
| Repository modifications overwritten or accidental cleanup | **Critical** | 82 modified tracked files; many untracked work files; root file `5`; build/ | Loss of prior work | No reset/clean/checkout/stash; before/after baseline; file-scope diff; stop on unexpected changes |
| Tests validate synthetic rules only but claim production chain coverage | **High** | No production `ChainType::FAIRBIT`; synthetic `MonetaryRules` used | False production-readiness claim | Name tests explicitly production-rule unit tests; report states no production chain test; Stage 2/production identity separate |
| Hidden coupling to provisional 500 FBT/210,000 values | **High** | Existing `FairbitRules()` helper uses provisional constants | New tests could accidentally reuse provisional helper or constants | Define separate `ProductionFairbitRules()` / `PRODUCTION_*` constants; assert provisional guard separately; review diff |
| Stale `test_bitcoin` binary not rebuilt | **High** | Existing binary dated 2026-12-18 09:11:50; source dated 2026-12-17 14:07:40 | `--list_content`/test run could reflect old code | Explicit build step and record binary timestamp/size; verify all 18 cases listed after build |
| Test fixture contamination | **High** | Tests share `monetary_tests` suite; two fixture cases use `FAIRBIT_REGTEST` and `BasicTestingSetup` | State from fixtures could leak or confuse chain context | New Stage 1 tests use synthetic rules and no shared mutable global chain; leave existing fixture tests untouched |
| Missing production schedule coverage remains | **High** | No test asserts 100 FBT schedule; D4H-009 | Production policy unverified | Stage 1 Group 1 tests; Gate G1-02 to G1-05 |
| Conflicting documentation misleads implementation | **High** | D4E stale pending rows; D4F math error; D4H1 line count error | Reviewer/implementer could use wrong status/value | This report records conflicts and correct values; no historical edits; Stage 1 uses approved values |
| Test registration failure | **Medium** | CMake discovers suite via regex; existing suite already registered | New cases could be hidden if placed outside suite | Add only inside `BOOST_AUTO_TEST_SUITE(monetary_tests)`; verify `--list_content` shows 18 cases; verify CTest entry |
| Build/test command generates unintended repository files | **Medium** | Build directory exists; test runs may write temporary logs/datadirs | Untracked artifacts could change baseline | Use existing build/test conventions; record before/after status; keep temp files outside repository; no config changes |
| Incomplete regression coverage | **Medium** | Some test suites/features unavailable (GUI, IPC, fuzz, auxiliary CTest entries) | Stage 1 pass does not prove full project correctness | Run available monetary-relevant suites; report unavailable targets; do not claim production readiness |
| Existing parsing test has duplicated assertions/comments | **Low** | `fairbit_monetary_parsing_and_compression_boundaries` lines 280–324 | Readability only; assertions pass | Do not modify existing test in Stage 1; optional future cleanup separately authorized |
| Documentation line-count mismatch | **Low** | D4H1 says lines 1–662; actual 624 | Minor audit trail inconsistency | Recorded in this report; no source impact |

---

## 18. Outstanding Technical Questions

| ID | Category | Question | Evidence | Impact | Recommended resolution | Blocks Stage 1? | Blocks Stage 2? |
|---|---|---|---|---|---|---|---|
| D4H2-Q1 | OWNER POLICY / DOCUMENTATION | Should the stale D.4E pending rows and D.4F arithmetic explanation be corrected in a later documentation phase? | D4E lines 26, 300, 370, 455, 560–563, 620; D4F lines 152–158; D4F lines 103–106/748–751 | Audit clarity only; approved policy values are established | Keep historical files unchanged now; authorize a separate documentation-only correction if owner wants clean records | No | No |
| D4H2-Q2 | ENGINEERING DESIGN | Should Stage 1 include only the 8 proposed tests in `monetary_tests.cpp`, or also add tests to `fairbit_tests.cpp`? | D4H1 Section 12; current Stage 1 scope | Additional chain-fixture tests could blur provisional vs production coverage | Keep Stage 1 in `monetary_tests.cpp` only; chain-fixture tests go to Stage 2 if authorized | No | No |
| D4H2-Q3 | IMPLEMENTATION DETAIL | What fixture should Stage 2 use for production-value `ConnectBlock`/coinbase tests? | No production `ChainType::FAIRBIT`; `ConnectBlock` needs chain state | Stage 2 scope design | Decide before Stage 2 authorization; do not add production chain in Stage 1/2 baseline | No | Yes, for Stage 2 scope |
| D4H2-Q4 | TEST INFRASTRUCTURE | Is a kernel `CheckTransaction` test target available in the existing build? | `src/kernel/bitcoinkernel.cpp:1557,1566`; built binaries list has no kernel test target | Context-free kernel overload remains untested | Keep out of Stage 1; add only in a separately authorized kernel/test build scope | No | No |
| D4H2-Q5 | OWNER POLICY | Should production 60-second target spacing be tested in this programme? | Approved target spacing 60s; no production chain; chainparams test spacing 600s; `MonetaryRules` has no spacing field | Stage 1 cannot test a production spacing because no production parameter exists | Record as out of scope; address with production chain identity/difficulty decisions D4H-013 | No | No |
| D4H2-Q6 | IMPLEMENTATION DETAIL | Should the new production fixture helper names be `ProductionFairbitRules`/`PRODUCTION_*`? | Existing helper `FairbitRules()` uses provisional values | Clear naming prevents accidental mixing | Use explicit production-prefixed names in Stage 1; report actual names | No | No |
| D4H2-Q7 | EXTERNAL DEPENDENCY | Are the existing build artifacts and `test_bitcoin` binary still usable for Stage 1? | `build/bin/test_bitcoin` exists; CMakeCache has `BUILD_TESTS=ON`, `BUILD_GUI=OFF`, `ENABLE_IPC=OFF`, `BUILD_BENCH=OFF` | Build environment readiness | Use existing build directory for Stage 1; record actual command/result; do not change config | No | No |
| D4H2-Q8 | OWNER POLICY | Are separate approvals needed for Stage 2 and production identity? | D4H-015/D4H-016; D4H-010 to D4H-013 | Prevents accidental scope expansion | Yes; owner explicitly approves Stage 2 later and production identity separately | No | Yes |

---

## 19. Owner Decision and Authorization Request

### 19.1 Recommended decision

**Recommended: request Stage 1 test-only authorization now.**

Technical justification:

- The approved production values are verified from authoritative owner records
  and independent integer arithmetic.
- The existing test suite is registered, built and enumerable, with exactly 10
  cases; D.4H.1's historical reconciliation is confirmed.
- Existing tests cover the production maximum but not the production subsidy
  schedule, boundaries, total issuance or residual.
- The proposed Stage 1 additions are small, confined to one existing test file,
  use existing public APIs, require no production chain type, and require no
  production source change.
- Gate G1 can be objectively evaluated with commands already supported by the
  existing environment.
- Stage 2 remains separate and conditional; Stage 1 does not imply production
  implementation or production readiness.

### 19.2 Exact proposed authorization (PROPOSED — NOT APPROVED)

**Proposed authorization:** Authorize Stage 1 test-only work under this D.4H.2
package, limited to adding the 8 test cases and local test helpers/constants
listed in Section 12.1 to `src/test/monetary_tests.cpp`, running the Stage 1
validation commands in Section 14, and producing one Stage 1 verification
report. No other file may be modified. No production behavior may change.

### 19.3 Exact file scope

| File | Proposed permission | Notes |
|---|---|---|
| `src/test/monetary_tests.cpp` | **ALLOWED — test additions only** | Only inside existing `monetary_tests` suite; existing 10 tests unchanged |
| `src/test/CMakeLists.txt` | **READ-ONLY** | Already registers the file at line 70; no edit needed |
| `src/consensus/amount.h` | **READ-ONLY** | Global Bitcoin limit must stay unchanged |
| `src/consensus/monetary.h` | **READ-ONLY** | Approved rules already exist; no change |
| `src/consensus/params.h` | **READ-ONLY** | Fields/accessor already exist |
| `src/consensus/tx_check.*`, `src/consensus/tx_verify.*` | **READ-ONLY** | Consensus validation unchanged |
| `src/primitives/transaction.*` | **READ-ONLY** | Explicit-limit helper unchanged |
| `src/validation.cpp`, `src/validation.h` | **READ-ONLY** | Consensus paths unchanged |
| `src/kernel/chainparams.cpp` | **OUT OF SCOPE / READ-ONLY** | Provisional values preserved; no production class |
| `src/util/chaintype.h` | **OUT OF SCOPE / READ-ONLY** | Do not add production `ChainType::FAIRBIT` |
| `src/node/miner.cpp`, `src/node/mining_args.cpp`, `src/node/mempool_args.cpp` | **OUT OF SCOPE / READ-ONLY** | Miner/policy work later |
| `src/wallet/*`, `src/rpc/*`, `src/script/sign.*`, `src/util/moneystr.*`, `src/common/types.h`, `src/bitcoin-tx.cpp` | **OUT OF SCOPE / READ-ONLY** | Application-layer work later |
| `src/qt/*`, `src/ipc/*` | **OUT OF SCOPE / READ-ONLY** | GUI/IPC work later |
| `src/test/fairbit_tests.cpp` | **OUT OF SCOPE / READ-ONLY** | Stage 1 must preserve existing 5 cases |
| `test/functional/*` | **OUT OF SCOPE / READ-ONLY** | Functional tests not changed in Stage 1 |
| `build/` configuration, `build/CMakeCache.txt` | **OUT OF SCOPE / READ-ONLY** | Only authorized test build output may be regenerated; no config changes |
| `fairbit-docs/PHASE_D4H2_STAGE1_TEST_ONLY_AUTHORIZATION_PACKAGE.md` | **CREATED IN D.4H.2; READ-ONLY afterwards** | This report |
| Existing `fairbit-docs/` reports and root file `5` | **READ-ONLY / NEVER TOUCH** | Preservation requirement |
| Stage 1 completion report | **NEW FILE ONLY IF SEPARATELY AUTHORIZED** | One report under `fairbit-docs/` when Stage 1 completes |

No whole-directory authorization is proposed.

### 19.4 Explicit exclusions

Stage 1 authorization does **not** permit:

- Editing or fixing production code, consensus rules, monetary constants,
  `MAX_MONEY`, `MoneyRange`, chain parameters, genesis, activation, difficulty
  or network identity.
- Adding a production `ChainType::FAIRBIT` or production genesis/network data.
- Changing the provisional 500 FBT / 210,000 / 600-second test profile.
- Changing any existing test, helper assertion, or the existing 10 test cases.
- Adding Stage 2 consensus/block-level tests or tests in `fairbit_tests.cpp`.
- Starting Stage 2, Stage 3, wallet/RPC/GUI/IPC work, or production launch.
- Modifying build configuration, dependencies, database schema/records,
  historical reports, or unrelated untracked files.
- Staging, committing, pushing, resetting, cleaning, stashing or switching
  branches.
- Installing dependencies or running production network setup.

### 19.5 Acceptance conditions

When Stage 1 finishes, the owner must receive evidence that:

1. Only `src/test/monetary_tests.cpp` has test additions; all existing 10 cases
   are unchanged.
2. The suite reports 18/18 cases passing with exit 0.
3. The production subsidy schedule, total issuance, residual, maximum and
   max+1 boundaries match Section 5 exactly.
4. Bitcoin global monetary behavior and provisional test profile remain
   unchanged.
5. No production source file or build configuration changed.
6. Regression checks in Section 14 pass or have explained unavailable-suite
   status.
7. Repository preservation checks pass, including 82 modified tracked files,
   0 staged, unchanged root file `5`, unchanged branch/HEAD/origin, and the
   expected untracked additions.
8. The Stage 1 report declares that synthetic-rule tests do not prove a
   production chain and that Stage 2 remains unauthorized.

### 19.6 Owner approval wording (proposed; separated from Stage 2)

> **PROPOSED OWNER APPROVAL — STAGE 1 ONLY (NOT YET APPROVED)**
>
> I approve Stage 1 test-only work under the D.4H.2 authorization package.
> I authorize only additions to `src/test/monetary_tests.cpp` for the 8 test
> cases and local test helpers described in Section 12.1 of that report,
> together with the Stage 1 validation commands in Section 14 and a Stage 1
> verification report.
>
> I do not authorize any production source change, consensus change, change to
> global `MAX_MONEY` or `MoneyRange`, change to provisional test-chain
> parameters, production chain identity, genesis, activation, difficulty,
> Stage 2, Stage 3, wallet, RPC, GUI, IPC, build configuration change, staging,
> commit or push.
>
> Stage 2 is not approved by this Stage 1 approval. Stage 2 requires a separate
> owner decision after Gate G1 passes.

**This wording is a proposal only. No approval is recorded in this report.
Implementation status remains: OWNER APPROVED — IMPLEMENTATION NOT
AUTHORIZED.**

### 19.7 Stage 2 authorization outline (separate and conditional)

- **Status:** NOT APPROVED; conditional on Gate G1 passing.
- **Objective:** Verify consensus monetary enforcement with production-rule
  tests for `CheckBlock`, `CheckTransaction`, `CheckTxInputs`, `GetValueOut`,
  `ConnectBlock` fee/coinbase boundaries and chain isolation.
- **Potential files:** Stage 2 test additions in `src/test/monetary_tests.cpp`;
  `src/test/fairbit_tests.cpp` only if explicitly allowed by separate Stage 2
  authorization. No consensus source change is currently proposed.
- **Required conditions:** Gate G1 report accepted by owner; explicit written
  Stage 2 authorization; resolution of the block-connection fixture design
  question; no production `ChainType::FAIRBIT` addition.
- **Stop rule:** Any proven consensus defect stops Stage 2 and requires a
  separate defect authorization naming the exact function and change.

---

## 20. Recommendation and Final Status

### 20.1 Final readiness assessment

| Area | Status | Reason |
|---|---|---|
| Production monetary specification | **READY / OWNER APPROVED** | Four decisions approved; approved values independently confirmed |
| Existing test inventory | **READY** | 10 cases verified in source and built binary; D.4H.1 reconciliation confirmed |
| Production schedule test coverage | **NOT READY** | No existing test covers 100 FBT / 1,050,000 schedule, production boundaries, total or residual |
| Stage 1 scope definition | **READY FOR OWNER AUTHORIZATION** | 8 focused test-only additions in one already-registered file; no production source change needed |
| Stage 1 test environment | **READY** | `test_bitcoin` and build directory exist; no GUI/IPC/fuzz dependency |
| Stage 1 execution | **NOT AUTHORIZED / NOT RUN** | No test execution authorization; no builds or test cases run in D.4H.2 |
| Gate G1 | **DEFINED, NOT PASSED** | Can only be evaluated after authorized Stage 1 implementation |
| Stage 2 readiness | **SEPARATE / CONDITIONAL / NOT AUTHORIZED** | Requires Gate G1 and separate owner authorization; fixture design question open |
| Production readiness | **NOT ESTABLISHED** | No production chain, no production implementation, no production activation/difficulty/genesis |

### 20.2 Recommendation

**Request Stage 1 test-only authorization now, with the exact scope in Section
19.**

The owner may:

- **APPROVE** only the Stage 1 test-only scope in Section 19; or
- **REJECT / DEFER** Stage 1 and request clarification; or
- **APPROVE WITH CHANGES** that must still remain test-only and preserve the
  protected production and provisional files.

Approval of Stage 1 does not authorize Stage 2, production implementation,
production chain identity, genesis, activation, difficulty, wallet/RPC/GUI/IPC,
or launch.

### 20.3 Final Phase D.4H.2 status

**Phase D.4H.2: STAGE 1 TEST-ONLY AUTHORIZATION PACKAGE PREPARED — OWNER
DECISION REQUESTED — OWNER APPROVED MONETARY SPECIFICATION VERIFIED —
IMPLEMENTATION NOT AUTHORIZED — STAGE 2 NOT AUTHORIZED.**

The only file created by Phase D.4H.2 is:

`fairbit-docs/PHASE_D4H2_STAGE1_TEST_ONLY_AUTHORIZATION_PACKAGE.md`

No existing file was changed. No tests or builds were executed.
