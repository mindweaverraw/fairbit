# FAIRBIT PHASE D.4H.1 — MONETARY TEST INVENTORY, HISTORICAL RECONCILIATION AND STAGE 1 TEST READINESS AUDIT

Date: 2026-12-19
Mode: Read-only source inspection, test inventory and readiness audit
Status: **OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED**
Implementation authorization: **NOT GRANTED**

---

## 1. Role and Objective

This phase acts as a senior Bitcoin-derived cryptocurrency protocol test engineer,
consensus validation auditor and test architecture specialist.

The objective is to establish the exact current state of Fairbit's monetary test
coverage and to determine whether the proposed Stage 1 test-only phase is ready for
narrowly scoped owner authorization.

The Phase D.4H report recommended:

- Stage 1 could potentially be authorized independently.
- The proposed initial scope is test-only.
- The candidate file is `src/test/monetary_tests.cpp`.
- Stage 2 should remain unauthorized until Stage 1 passes its acceptance gate.
- No production `ChainType::FAIRBIT` is currently required for the proposed initial
  test-only verification.

Phase D.4H left two matters open:

1. The current `monetary_tests.cpp` reportedly contained 8 test cases, while the
   D.3.1 report recorded 10/10.
2. The historical test result and the current test inventory were not reconciled.

This report resolves both matters from actual source code, test registration,
historical reports and available build evidence. It does not implement anything.

**Main findings:**

- `src/test/monetary_tests.cpp` registers **10 test cases** in the Boost.Test suite
  `monetary_tests`: 8 `BOOST_AUTO_TEST_CASE` cases and 2 `BOOST_FIXTURE_TEST_CASE`
  cases.
- The D.4H statement "8 `BOOST_AUTO_TEST_CASE` definitions" was accurate for that
  macro only. Its follow-on statement "8 test cases" excluded the two fixture test
  cases.
- The historical **10/10** result is **FULLY RECONCILED**. D.3.1 lists the same 10
  test case names that exist today, and the built `test_bitcoin` binary lists the
  same 10 cases under `monetary_tests`.
- The 10 existing tests are real and substantive, but they use the **provisional
  test profile** (500 FBT initial subsidy, 210,000-block interval). They do **not**
  test the approved production schedule (100 FBT, 1,050,000-block interval,
  60-second target spacing).
- The approved production maximum (210,000,000 FBT = 21,000,000,000,000,000
  satoshis) **is** exercised by existing tests.
- Stage 1 can proceed with test additions in `src/test/monetary_tests.cpp` only.
  No production chain type is needed.
- Recommendation: **A — Stage 1 test-only authorization can now be requested.**

No test was executed in this phase. Only `build/bin/test_bitcoin --list_content`
was run to enumerate registered tests. That command is read-only.

---

## 2. Repository Protection and Measured Baseline

Repository: `/home/fairbitdev/projects/fairbit`
Branch: `fairbit`
HEAD: `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
Origin: `https://github.com/mindweaverraw/fairbit.git`

Measured at the start of Phase D.4H.1:

| Item | Measured value | D.4H reference | Result |
|---|---:|---:|---|
| Modified tracked files | 82 | 82 | Matches |
| Tracked diff stat | 82 files changed, 678 insertions(+), 189 deletions(-) | Same | Matches |
| Untracked porcelain entries | 64 | 64 | Matches |
| Untracked paths with `-uall` | 67 | 67 | Matches |
| Staged files | 0 | 0 | Matches |
| `git diff --check` | exit 0 | exit 0 | Matches |
| Root-level file `5` | 0 bytes, mtime 1797513982 | 0 bytes | Preserved |

Target report path did not exist before this phase. No existing file was modified.
No staging, commit, push, branch switch, reset, clean, stash or restore was done.
No dependency was installed. No build or formatter was run.

The only new file authorized and created in Phase D.4H.1 is this report:

`fairbit-docs/PHASE_D4H1_MONETARY_TEST_INVENTORY_AND_STAGE1_READINESS_AUDIT.md`

---

## 3. Authoritative Monetary Policy

The four owner-approved decisions remain authoritative and are not reopened here.

**Status: OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED.**

### D4D-001 — Subsidy height convention (APPROVED: Interpretation A)

- For `height <= 0`: `subsidy = 0`.
- For `height >= 1`: `era = (height - 1) / 1,050,000`;
  `subsidy_satoshis = 10,000,000,000 >> era`.
- Initial subsidy: 100 FBT.
- First halving block: 1,050,001.
- Last nonzero subsidy block: 35,700,000.
- First zero subsidy block: 35,700,001.
- Integer-satoshi halving.

Independent integer check in this phase:

| Property | Value |
|---|---:|
| Nonzero eras | 34 (eras 0–33) |
| Era 0 subsidy | 10,000,000,000 satoshis (100 FBT) |
| Era 1 subsidy | 5,000,000,000 satoshis (50 FBT) |
| Era 33 subsidy | 1 satoshi |
| Era 34 subsidy | 0 |
| Total scheduled issuance | 20,999,999,988,450,000 satoshis |
| Total in FBT | 209,999,999.8845 FBT |
| Residual | 11,550,000 satoshis |
| Residual in FBT | 0.1155 FBT |

### D4D-002A — Maximum supply (APPROVED)

- 210,000,000 FBT.
- 21,000,000,000,000,000 satoshis.
- 8 decimal places.

### D4D-002B — Monetary validation architecture (APPROVED: Option 2)

- Preserve Bitcoin's global monetary limit and behaviour.
- Enforce Fairbit's 210-million FBT maximum through chain-specific
  `Consensus::MonetaryRules`.
- Preserve chain context through consensus validation.
- Do not globally increase Bitcoin's `MAX_MONEY`.

### D4D-003 — Test-network disposition (APPROVED: Option A)

| Parameter | Intended production | Provisional test profile |
|---|---:|---:|
| Initial subsidy | 100 FBT | 500 FBT |
| Halving interval | 1,050,000 blocks | 210,000 blocks |
| Target spacing | 60 seconds | 600 seconds |

The provisional test profile is preserved separately and must not be confused with
production monetary policy.

---

## 4. Historical Report Review

The following reports were inspected:

1. `fairbit-docs/PHASE_D3_1_FINAL_CLOSURE_REPORT.md`
2. `fairbit-docs/PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md`
3. `fairbit-docs/PHASE_D4D_MONETARY_VALIDATION_ARCHITECTURE_AND_OWNER_DECISION_REVIEW.md`
4. `fairbit-docs/PHASE_D4E_OWNER_MONETARY_DECISIONS_AND_APPROVAL_RECORD.md`
5. `fairbit-docs/PHASE_D4F_CONSOLIDATED_OWNER_MONETARY_APPROVAL_AND_IMPLEMENTATION_READINESS_AUDIT.md`
6. `fairbit-docs/PHASE_D4G_MONETARY_IMPLEMENTATION_DESIGN_AND_CONSENSUS_CHANGE_PLAN.md`
7. `fairbit-docs/PHASE_D4H_OUTSTANDING_DECISIONS_AND_IMPLEMENTATION_AUTHORIZATION_READINESS.md`

Supplementary D.3.1 planning documents inspected:

- `fairbit-docs/PHASE_D3_1_IMPLEMENTATION_REPORT.md`
- `fairbit-docs/PHASE_D3_1_REGRESSION_TEST_RESULTS.md`

### 4.1 Key historical statements

`PHASE_D3_1_FINAL_CLOSURE_REPORT.md`:

- Line 19: `monetary_tests`: 10/10 test cases pass (exit 0).
- Line 22: full CTest run: 154 passed, 1 skipped (`script_assets_tests`),
  5 not run.
- Lines 229–241: lists exactly 10 named `monetary_tests` cases.
- Line 269: `./test_bitcoin --run_test=monetary_tests` — exit 0, 10 cases,
  10 passed, 0 failed, 0 skipped.
- Line 270: `fairbit_tests` — 5 cases, 5 passed.
- Line 271: nine named consensus suites — 54 cases, 54 passed.
- Line 272: `ctest -j8 --output-on-failure` — 160 entries, 154 passed,
  1 skipped, 5 not run.
- Lines 329–341: skipped and not-run details.
- Lines 373–377: closure checklist: `monetary_tests` 10/10 and `fairbit_tests` 5/5.

`PHASE_D3_1_IMPLEMENTATION_REPORT.md` and
`PHASE_D3_1_REGRESSION_TEST_RESULTS.md` recorded an earlier state:

- `monetary_tests`: 9 of 10 passed; one expectation failure in
  `fairbit_monetary_parsing_and_compression_boundaries` at line 319 for
  `AmountFromValue("0.0000000012345678901")`.
- The planned fix was to correct the test expectation.

`PHASE_D3_1_FINAL_CLOSURE_REPORT.md` records that the assertion was corrected and
the suite passed 10/10. The current test file contains edited comments consistent
with that correction, such as `// Remove the has_value check that assumed failure;
test compression boundaries separately` and `// Use 210'000'000'000'000'001 to
exceed max and expect throw`.

`PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md`:

- Confirms the D.3.1 report matches the repository state.
- Confirms the 5 not-run CTest entries are auxiliary non-Fairbit subprojects.
- Records that IPC was disabled (`ENABLE_IPC=OFF`, no `capnp`).
- Records the build binaries and sizes, including `test_bitcoin` 649,193,288 bytes
  dated Dec 18 09:11.

`PHASE_D4D_MONETARY_VALIDATION_ARCHITECTURE_AND_OWNER_DECISION_REVIEW.md`:

- Section 21 lists the same 10 `monetary_tests` cases and their coverage limits.
- Its per-test table uses older CamelCase names for `fairbit_tests` (for example
  `FairbitMonetaryScheduleAndSupply`) that do not match the current lowercase
  Boost registrations (`fairbit_monetary_schedule_and_supply`). This is a
  documentation naming detail in D.4D; it does not change test count or coverage.

`PHASE_D4E`, `PHASE_D4F`, `PHASE_D4G`:

- D.4E records the owner decisions.
- D.4F consolidates approvals; it notes tests use provisional values.
- D.4G defines the test matrix and production-value test vectors. Its matrix uses
  the approved production values (100 FBT, 1,050,000 blocks, 34 eras, total
  20,999,999,988,450,000 satoshis).

`PHASE_D4H_OUTSTANDING_DECISIONS_AND_IMPLEMENTATION_AUTHORIZATION_READINESS.md`:

- Line 36: "Current `src/test/monetary_tests.cpp` has 8 `BOOST_AUTO_TEST_CASE`
  definitions. D.3.1 reported `monetary_tests` 10/10. This difference is recorded
  and not resolved in this read-only phase."
- Line 112 and line 506 repeat that the difference was unresolved.
- D4H-009 records missing production-value test vectors as required for Stage 1
  acceptance.
- Sections 11–14 define Stage 1, Stage 2, gates and file boundaries.

### 4.2 What the historical 10/10 means

The historical 10/10 is the Boost.Test suite result for the `--run_test=monetary_tests`
filter: 10 registered test cases, 10 passed, exit 0. It is not an assertion count,
not a subtest count, and not a different suite.

Evidence:

1. D.3.1 lists 10 named test cases.
2. D.3.1 reports "10 cases", "10 passed", "exit 0" for the suite command.
3. The current source has exactly those 10 test cases.
4. The built `test_bitcoin` binary lists exactly those 10 cases under `monetary_tests`.

### 4.3 What the D.4H count of 8 means

The D.4H count of 8 refers to the 8 occurrences of the `BOOST_AUTO_TEST_CASE` macro
in `src/test/monetary_tests.cpp`. It did not count the 2 occurrences of
`BOOST_FIXTURE_TEST_CASE` in the same suite.

Both macros register one Boost.Test test case each. Therefore the suite has
8 + 2 = 10 registered test cases. The D.4H phrase "8 `BOOST_AUTO_TEST_CASE`
definitions" is correct; the statement that the file has 8 test cases is a
counting-method error.

---

## 5. Complete Current Monetary Test Inventory

Source inspected in full: `src/test/monetary_tests.cpp` (lines 1–662).
Suite: `BOOST_AUTO_TEST_SUITE(monetary_tests)` at line 88.
Framework: Boost.Test with `BOOST_TEST_MODULE Bitcoin Core Test Suite`
(`src/test/main.cpp:10`).

Helpers in anonymous namespace:

| Helper | Lines | Purpose |
|---|---|---|
| `FAIRBIT_MAX_MONEY` | 48 | `210'000'000 * COIN` = 21,000,000,000,000,000 |
| `FAIRBIT_INITIAL_SUBSIDY` | 49 | `500 * COIN` = 50,000,000,000 (**provisional**) |
| `FAIRBIT_HALVING_INTERVAL` | 50 | 210,000 (**provisional**) |
| `FAIRBIT_TOTAL_ISSUANCE` | 51 | 20,999,999,996,850,000 (**provisional**) |
| `FAIRBIT_ROUNDING_REMAINDER` | 52 | 3,150,000 (**provisional**) |
| `static_assert`s | 54–57 | Check the above constants |
| `FairbitRules()` | 59–65 | Synthetic `MonetaryRules` with the provisional profile and production max |
| `MakeTx()` | 67–75 | Build a transaction with given output values |
| `ValueFromString()` | 77–83 | Build a numeric `UniValue` |

**Registered test case count: 10 (8 auto + 2 fixture).**

| # | Test name | Line | Macro | Purpose | Inputs | Expected outputs / assertions | Monetary assumptions | Boundary conditions | Global Bitcoin or Fairbit-specific | Chain context | Production, provisional or generic |
|---:|---|---:|---|---|---|---|---|---|---|---|---|
| 1 | `monetary_rules_defaults_and_validity` | 90 | `BOOST_AUTO_TEST_CASE` | Check Bitcoin default rules, synthetic Fairbit rules, `Params::GetMonetaryRules`, and invalid rule rejection | Default rules; `FairbitRules()`; synthetic `Consensus::Params`; 9 invalid rule variants | BTC: `max_money == MAX_MONEY == 21'000'000*COIN`, subsidy 50 COIN, interval 210,000, `BITCOIN_HALVING`, `IsValid()`, `MoneyRange(0, MAX_MONEY, MAX_MONEY+1, -1)`. Fairbit: max 210,000,000 COIN, subsidy 500 COIN, interval 210,000, `FAIRBIT_ELIGIBLE_BLOCKS`, `MoneyRange(MAX_MONEY+1, FAIRBIT_MAX_MONEY, FAIRBIT_MAX_MONEY+1, -1)`. Invalid schedules/parameters return `!IsValid()`; invalid schedule `GetSubsidy(1) == 0` | Both global Bitcoin and chain-specific Fairbit rules | Uses synthetic rules and synthetic params; no chain type | Tests production max (D4D-002A), provisional schedule values, and generic validity logic. Does **not** test production 100 FBT / 1,050,000 schedule |
| 2 | `bitcoin_subsidy_preserved` | 186 | `BOOST_AUTO_TEST_CASE` | Bitcoin subsidy regression | Synthetic `Consensus::Params` with Bitcoin defaults and interval 210,000 | `GetBlockSubsidy` at 0, 1, 209,999, 210,000, 210,001, 420,000, 6,930,000, 13,440,000; 64-era loop; total `2'099'999'997'690'000` | Bitcoin `50 COIN`, interval 210,000, `BITCOIN_HALVING` | Bitcoin halving boundaries, zero era, 64 eras | Global Bitcoin regression | Synthetic Bitcoin params; no chain type | Production Bitcoin policy and generic arithmetic. Not Fairbit |
| 3 | `fairbit_subsidy_vectors` | 212 | `BOOST_AUTO_TEST_CASE` | Provisional Fairbit subsidy schedule and total supply | Synthetic `FairbitRules()`; synthetic `Consensus::Params` with provisional values; 36 era vector | `GetSubsidy`: 0, 1, 2, 210,000, 210,001, 420,000, 420,001, 7,350,000, 7,350,001, 7,560,000, 7,560,001, 7,560,002, -1, `INT_MIN`, `INT_MAX`; first/last height of each of 36 eras; total `20'999'999'996'850'000`; residual `3'150'000`; total <= max; same via `GetBlockSubsidy` for 36 eras and height 0, 7,560,001, `INT_MAX` | Provisional 500 FBT, 210,000 interval, Interpretation A | Negative/zero height, first block, halving boundaries, last nonzero (7,560,000), first zero (7,560,001), int extremes, integer shift/truncation | Fairbit-specific | Synthetic rules/params; no chain type | Provisional schedule and generic Interpretation A arithmetic. **No production values** |
| 4 | `fairbit_monetary_parsing_and_compression_boundaries` | 280 | `BOOST_AUTO_TEST_CASE` | Parse/amount/fee-rate boundaries and amount compression | Strings and `UniValue` values; explicit `FAIRBIT_MAX_MONEY` vs single-argument defaults | `ParseMoney("210000000.00000000", FAIRBIT_MAX_MONEY)` succeeds; `ParseMoney("22000000.00000000", FAIRBIT_MAX_MONEY)` succeeds; single-arg `ParseMoney("22000000.00000000")` fails; single-arg with `MAX_MONEY` fails; over-precision/negative/9-decimal/`92233720368.54775808`/`1e8` fail; BTC 21M succeeds; `AmountFromValue` explicit Fairbit max accepts max, rejects negative/above max; `ParseFeeRate` chain-aware and default rejection of >= 1 coin; compression roundtrip for 0, `MAX_MONEY`, `21'000'000'000'000'000`, 1,000,000 | Chain max 210,000,000 FBT; single-arg default Bitcoin max; provisional fixture constant not used in parsing assertions except max | Exact max, max+1, negative, 8 decimals, 9 decimals, int64-sized string, fee rate >= 1 coin | Bitcoin defaults and Fairbit chain-specific parser | No chain type; explicit max passed by caller | Production max (210M) and generic parsing/compression. Legacy default checked. Note: file contains repeated assertions and comments from a prior correction |
| 5 | `chain_aware_fee_argument_parsing` | 326 | `BOOST_AUTO_TEST_CASE` | Fee argument parsing across actual test chain params | `ArgsManager`; `CreateChainParams(FAIRBIT_TESTNET)` and `CreateChainParams(MAIN)`; `-blockmintxfee`, `-minrelaytxfee`, `-incrementalrelayfee`, `-dustrelayfee` values | `ReadMiningArgs` accepts 22,000,000 on Fairbit (`22'000'000 * COIN` per kvB), rejects on Bitcoin; rejects invalid strings; `ApplyArgsManOptions` accepts relay fees on Fairbit, rejects on Bitcoin; rejects `210000001` on Fairbit | Fairbit testnet chain parameters (provisional subsidy/interval, production max); Bitcoin main params | Above Bitcoin max, above Fairbit max (210,000,001), negative, over-precision, non-numeric | Chain-specific policy/startup, not consensus | Real `FAIRBIT_TESTNET` and `MAIN` chain params | Provisional test chain + production max; not production chain |
| 6 | `cross_chain_transaction_checks` | 370 | `BOOST_AUTO_TEST_CASE` | Context-free transaction output limits for Bitcoin vs Fairbit synthetic rules | `MakeTx` with values `MAX_MONEY+1`, `FAIRBIT_MAX_MONEY`, `FAIRBIT_MAX_MONEY+1`, two-output split, split+1, three max outputs, -1 | Bitcoin rejects `MAX_MONEY+1` (`bad-txns-vout-toolarge`), accepts Fairbit-max? No: rejects Fairbit max on BTC. Fairbit accepts `MAX_MONEY+1`; accepts exact max; rejects max+1 (`bad-txns-vout-toolarge`); accepts two halves totaling max; rejects total+1 and three max (`bad-txns-txouttotal-toolarge`); negative rejected both (`bad-txns-vout-negative`) | Synthetic `BitcoinMonetaryRules()` and `FairbitRules()` | Exact max, max+1, aggregate, multi-output, pre-addition overflow, negative | Chain-specific consensus check vs Bitcoin global | Synthetic rules; no chain type | Production max and generic arithmetic; no subsidy schedule |
| 7 | `get_value_out_explicit_limits` | 411 | `BOOST_AUTO_TEST_CASE` | `CTransaction::GetValueOut(max_money)` boundary and exception behaviour | Transactions above BTC max, at Fairbit max, above Fairbit max, negative; explicit limits | Throws `std::runtime_error("GetValueOut: value out of range")` when above caller limit; returns `MAX_MONEY+1` with Fairbit limit and Fairbit max at exact limit; throws for Fairbit max under `FAIRBIT_MAX_MONEY-1`; throws for max+1 and negative | Caller-supplied limit | Exact max, max+1, max-1, negative | Chain-agnostic helper with explicit chain limit | No chain type; explicit parameter | Production max and generic arithmetic |
| 8 | `cross_chain_check_tx_inputs` | 435 | `BOOST_AUTO_TEST_CASE` | `CheckTxInputs` input/output/fee limits and overflow prevention | `CCoinsViewCache` with single/multiple coins; `CheckTxInputs(..., btc/fair rules, fee)` | Input `MAX_MONEY+1`: accepted fair (fee = value), rejected btc (`bad-txns-inputvalues-outofrange`); input max fair accepted fee max; max+1 fair rejected; BTC max accepted btc; input below output rejected (`bad-txns-in-belowout`); 500 inputs of max rejected on both (`bad-txns-inputvalues-outofrange`) | Synthetic btc/fair rules | Exact max, max+1, belowout, 500-input overflow | Chain-specific consensus check | Synthetic rules; no chain type | Production max and generic arithmetic; no subsidy |
| 9 | `connect_block_accumulated_fee_overflow` | 512 | `BOOST_FIXTURE_TEST_CASE` with `FairbitTestChain100Setup` | Block connection rejects accumulated fees above chain max | `TestChain100Setup{ChainType::FAIRBIT_REGTEST}`; two transactions each spending one coin of `money.max_money` with 0 output; coinbase; `AcceptBlock`; `ConnectBlock` with `fJustCheck=true` | `AcceptBlock` succeeds; `ConnectBlock` returns false; reject reason `bad-txns-accumulated-fee-outofrange` | Real Fairbit regtest consensus rules (provisional 500 FBT / 210,000 / production max) | Accumulated fee `2 * max_money` overflow guard | Chain-specific consensus block validation | Real `FAIRBIT_REGTEST` fixture, PoW loop, `TestChain100Setup` | Provisional test chain only; no production chain; does not test subsidy/coinbase boundary values |
| 10 | `signing_chain_monetary_limits` | 569 | `BOOST_FIXTURE_TEST_CASE` with `BasicTestingSetup` | Signing and `SignTransaction` monetary limits | Deterministic key, `FlatSigningProvider`, transaction with 1,000-satoshi output, coin map, `SignOptions` | Default creator accepts `MAX_MONEY`, rejects `MAX_MONEY+1`; Fairbit creator accepts `MAX_MONEY+1` and `FAIRBIT_MAX_MONEY`, rejects `FAIRBIT_MAX_MONEY+1` and -1; default `SignTransaction` rejects input `MAX_MONEY+1` ("Input amount out of range"); Fairbit-limit `SignTransaction` accepts it | Global default and explicit Fairbit max | Exact max, max+1, above Bitcoin max, negative | Wallet/signing application layer, Bitcoin default vs Fairbit chain max | `BasicTestingSetup`; no chain type; explicit limit | Production max and generic signing; not consensus validation |

No assertion in the suite tests production subsidy values
(100 FBT = 10,000,000,000 satoshis; interval 1,050,000; total
20,999,999,988,450,000; residual 11,550,000; last nonzero height 35,700,000;
first zero height 35,700,001).

`fairbit_tests` was also inspected: 5 test cases
(`fairbit_chain_selection_args`, `fairbit_network_identity`,
`fairbit_monetary_schedule_and_supply`, `fairbit_transaction_and_input_limits`,
`fairbit_address_and_wif_separation`). Its monetary schedule test uses the same
provisional 500 FBT / 210,000 profile and total `20'999'999'996'850'000`.
No production subsidy values exist there either.

---

## 6. Test Registration and Execution Path

### 6.1 Build registration

- `src/test/CMakeLists.txt` adds `monetary_tests.cpp` at line 70 to the
  `test_bitcoin` executable (source list starts at line 7).
- `fairbit_tests.cpp` is at line 71.
- `add_all_test_targets()` (lines 204–225) calls `add_boost_test()` for each
  source file.
- `add_boost_test()` (lines 178–203) reads each file and matches
  `(BOOST_FIXTURE_TEST_SUITE|BOOST_AUTO_TEST_SUITE)\(([A-Za-z0-9_]+)`.
  For `monetary_tests.cpp` it finds the suite name `monetary_tests`.
- It then adds one CTest entry per suite:
  `test_bitcoin --run_test=monetary_tests --catch_system_error=no --log_level=test_suite -- -printtoconsole=1`.
- `build/src/test/CTestTestfile.cmake` line 135 contains exactly this entry.
  Line 136 sets `SKIP_REGULAR_EXPRESSION` to
  `no test cases matching filter;skipping script_assets_test`.
- `monetary_tests.cpp` line 88 has `BOOST_AUTO_TEST_SUITE(monetary_tests)` and
  line 662 has `BOOST_AUTO_TEST_SUITE_END()`.

### 6.2 Questions answered

| Question | Answer |
|---|---|
| Which executable contains the monetary tests? | `build/bin/test_bitcoin` (the single Boost.Test unit-test executable). |
| How is the suite registered? | By `BOOST_AUTO_TEST_SUITE(monetary_tests)` and CMake's source-list entry plus regex-based CTest discovery. |
| What exact command runs the suite? | From `build/`: `./bin/test_bitcoin --run_test=monetary_tests` or `ctest --test-dir build -R '^monetary_tests$' --output-on-failure`. |
| Can the suite run independently? | Yes, with `--run_test=monetary_tests` or the CTest filter `-R '^monetary_tests$'`. It does not require other suites to run first. |
| Is it part of a broader unit-test executable? | Yes, part of `test_bitcoin` and one of 160 CTest entries. |
| Does it require a configured chain? | No external chain. Tests 1–4, 6–8, 10 use synthetic rules or explicit limits. Test 5 calls `CreateChainParams` for `FAIRBIT_TESTNET` and `MAIN`. Test 9 uses the built-in `FAIRBIT_REGTEST` `TestChain100Setup` fixture. No production chain is required. |
| Does it depend on GUI, IPC or other optional components? | No. The includes and tests cover consensus, chainparams, script/sign, RPC parsing, util and mining args. GUI, IPC, fuzz and bench are not used. |
| Are test results individually identifiable? | Yes. Boost.Test reports each test case with `--log_level=test_suite` (`Entering test case ...`, `Leaving test case ...`). The default summary reports total test cases. |
| Does the framework report test cases or assertion counts? | Boost.Test counts and reports test cases in its summary ("Running N test cases", "N test cases passed"). Assertions are checked inside each case and a case fails if any assertion fails; the summary is a case count, not an assertion count. |

### 6.3 Verification of registered tests

Command run (read-only):

```
build/bin/test_bitcoin --list_content
```

Filtered output for `monetary_tests`:

```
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
```

This confirms 10 registered test cases in the built binary.

Build/source timing:

| File | Timestamp | Size |
|---|---|---:|
| `src/test/monetary_tests.cpp` | 2026-12-17 14:07:40 | — |
| `src/test/fairbit_tests.cpp` | 2026-12-17 09:26:01 | — |
| `build/bin/test_bitcoin` | 2026-12-18 09:11:50 | 649,193,288 bytes |

The binary is newer than the test source, so the listing matches the current
source. This phase did not run the tests themselves.

Proposed (unexecuted) test commands for a future authorized Stage 1:

```
cd build && ./bin/test_bitcoin --run_test=monetary_tests
cd build && ctest -R '^monetary_tests$' --output-on-failure
```

Both remain unexecuted in Phase D.4H.1.

---

## 7. Historical 10/10 Reconciliation

### 7.1 Evidence examined

- `PHASE_D3_1_FINAL_CLOSURE_REPORT.md` lines 19, 229–241, 269.
- `PHASE_D3_1_IMPLEMENTATION_REPORT.md`.
- `PHASE_D3_1_REGRESSION_TEST_RESULTS.md`.
- `src/test/monetary_tests.cpp` current source.
- `src/test/CMakeLists.txt` and `build/src/test/CTestTestfile.cmake`.
- `build/bin/test_bitcoin --list_content`.
- `build/Testing/Temporary/CTestCostData.txt` line 70:
  `monetary_tests 1 0.425085`.
- `build/Testing/Temporary/LastTest.log` does not contain `monetary_tests`
  output. It appears to be from a different/overwritten CTest log. No preserved
  D.3.1 per-case log was found in the repository.

Git history is not available for this file: `git log -- src/test/monetary_tests.cpp`
returns nothing because the file is untracked. Historical versions cannot be
inspected through Git objects. The historical reports and current source provide
the available evidence.

### 7.2 Reconciliation table

| Evidence | Historical result | Current result | Interpretation | Confidence |
|---|---|---|---|---|
| D.3.1 final closure report, line 19 | `monetary_tests`: 10/10 test cases pass, exit 0 | Suite has 10 registered test cases | Same suite and count | High |
| D.3.1 final closure report, lines 229–241 | Lists 10 named test cases | Current source contains the same 10 names in the same order | No tests were removed, renamed, merged or split | High |
| D.3.1 final closure report, line 269 | `./test_bitcoin --run_test=monetary_tests`, 10 cases, 10 passed, exit 0 | `--list_content` shows 10 cases | Count is a Boost.Test case count, not assertion count | High |
| D.3.1 implementation and regression reports | Earlier 9 of 10 passed; 1 expectation error in `fairbit_monetary_parsing_and_compression_boundaries` | Current file contains corrected comments/assertions in that test | The failure was fixed before final closure; test count was already 10 | High |
| D.4H line 36 | "8 `BOOST_AUTO_TEST_CASE` definitions" | 8 `BOOST_AUTO_TEST_CASE` + 2 `BOOST_FIXTURE_TEST_CASE` = 10 | D.4H counted only one registration macro | High |
| Built binary `--list_content` | Not recorded historically | Lists 10 cases under `monetary_tests` | Current binary matches current source | High |
| CTestCostData.txt line 70 | `monetary_tests` entry present, 0.425085 s | Same entry present | Confirms suite ran under CTest historically; not a count proof | Medium |
| D.3.1 CTest summary | 154 passed, 1 skipped, 5 not run, 160 entries | CTestTestfile has 160 entries; D.3.1A verified log consistency | Auxiliary non-Fairbit entries account for skip/not-run | High for record consistency; not re-run |
| D.4D Section 21 test names | Old CamelCase names for `fairbit_tests` | Actual Boost names are lowercase | Documentation naming mismatch in D.4D only | High |

### 7.3 Conclusion

**FULLY RECONCILED.**

Reasons:

1. D.3.1's 10/10 is the Boost.Test test-case count for the suite
   `monetary_tests`.
2. The current file registers exactly 10 test cases: 8 `BOOST_AUTO_TEST_CASE` and
   2 `BOOST_FIXTURE_TEST_CASE`.
3. The 10 test names match the D.3.1 list exactly.
4. The built binary lists the same 10 cases.
5. The D.4H difference came from counting only `BOOST_AUTO_TEST_CASE` macros.

No test case is missing. Historical pass/fail execution was not re-run in this
phase, so the pass status itself remains historical. The count discrepancy is
resolved.

---

## 8. Monetary Test Coverage Matrix

Status values: COVERED, PARTIALLY COVERED, NOT COVERED, NOT APPLICABLE,
NOT VERIFIABLE.

"Covered" below means an existing assertion directly checks the property. Where
the assertion uses provisional values, the production-value variant is marked
separately.

### A. Subsidy schedule

| Item | Status | Evidence and gap |
|---|---|---|
| Negative height | COVERED | `fairbit_subsidy_vectors`: `fair.GetSubsidy(-1) == 0`, `INT_MIN == 0`; `fairbit_tests::fairbit_monetary_schedule_and_supply`: `GetBlockSubsidy(-1) == 0`. Formula is independent of production constants |
| Height zero | COVERED | `fairbit_subsidy_vectors`: `fair.GetSubsidy(0) == 0`, `GetBlockSubsidy(0, params) == 0`; `fairbit_tests` same |
| Height one (initial subsidy with production value) | PARTIALLY COVERED | Formula and height 1 are checked, but with provisional 500 FBT (`fairbit_subsidy_vectors`); 100 FBT is not checked |
| First subsidy | PARTIALLY COVERED | Same as above: provisional 500 FBT only |
| Last block before first halving (1,050,000) | PARTIALLY COVERED | Provisional boundary 210,000 tested (`fairbit_subsidy_vectors`); 1,050,000 not tested |
| First halving block (1,050,001) | PARTIALLY COVERED | Provisional 210,001 tested; 1,050,001 not tested |
| Blocks before/after subsequent halvings | PARTIALLY COVERED | Provisional two halvings (420,000/420,001) and all 36 era endpoints tested; production era boundaries (2,100,000/2,100,001, etc.) not tested |
| Last nonzero subsidy block (35,700,000) | PARTIALLY COVERED | Provisional equivalent 7,560,000 = 1 sat tested; 35,700,000 not tested |
| First zero subsidy block (35,700,001) | PARTIALLY COVERED | Provisional 7,560,001 = 0 tested; 35,700,001 not tested |
| Heights beyond final nonzero era | PARTIALLY COVERED | Provisional large heights 7,560,002 and `INT_MAX` tested; production heights beyond 35,700,001 not tested |
| Integer-satoshi halving | COVERED | `fairbit_subsidy_vectors` 36-era vector verifies exact integer shifts including truncation to 1 satoshi; `bitcoin_subsidy_preserved` verifies Bitcoin shift logic |
| Total theoretical issuance (production) | NOT COVERED | Provisional total `20'999'999'996'850'000` tested; approved production total `20'999'999'988'450'000` and residual `11'550'000` are not asserted anywhere |

### B. Monetary limits

| Item | Status | Evidence and gap |
|---|---|---|
| Zero amount | COVERED | `monetary_rules_defaults_and_validity`: `btc.MoneyRange(0)`; `fair` range does not explicitly assert 0 but `MoneyRange` is shared logic; `ParseMoney`/`GetValueOut`/transaction zero outputs are used implicitly. `MoneyRange(0)` for Fairbit is not asserted directly |
| One satoshi | NOT COVERED | No `MoneyRange(1)`, zero/one-satoshi output, or input assertion in `monetary_tests` |
| Exact maximum Fairbit amount | COVERED | `monetary_rules_defaults_and_validity` (`MoneyRange(FAIRBIT_MAX_MONEY)`), `cross_chain_transaction_checks`, `cross_chain_check_tx_inputs`, `get_value_out_explicit_limits`, parsing test, signing test |
| One satoshi above maximum | COVERED | Same tests assert `FAIRBIT_MAX_MONEY + 1` rejected |
| Negative amount | COVERED | Range tests, `CheckTransaction`, `GetValueOut`, `CheckTxInputs`, parsing, signing |
| Individual output above maximum | COVERED | `cross_chain_transaction_checks`: `fair_over` rejected `bad-txns-vout-toolarge` |
| Aggregate output above maximum | COVERED | `cross_chain_transaction_checks`: `split_over` and `many_large` rejected `bad-txns-txouttotal-toolarge` |
| Multiple outputs approaching maximum | COVERED | `cross_chain_transaction_checks`: `split_ok` (half + remainder = max) accepted on Fairbit and rejected on Bitcoin |
| Overflow-safe aggregate calculations | COVERED | `cross_chain_transaction_checks` (`many_large`), `cross_chain_check_tx_inputs` (500 inputs), `connect_block_accumulated_fee_overflow`; all verify pre-addition rejection |
| Fee arithmetic boundaries | PARTIALLY COVERED | `cross_chain_check_tx_inputs` verifies fee = max accepted, belowout rejected, 500-input overflow rejected; `connect_block_accumulated_fee_overflow` verifies accumulated fee overflow rejection. No explicit fee = max+1 input combination or fee-boundary just below max |
| Coinbase amount boundaries | NOT COVERED | No test in `monetary_tests` builds a coinbase at subsidy, subsidy + fees, or above them. `connect_block_accumulated_fee_overflow` uses a zero-value coinbase and fails earlier on accumulated fees. Functional `feature_fairbit_regtest.py` covers a 500 FBT coinbase and overpay rejection only, with provisional values |

### C. Chain-specific behaviour

| Item | Status | Evidence and gap |
|---|---|---|
| Bitcoin global monetary limit | COVERED | `monetary_rules_defaults_and_validity`, `bitcoin_subsidy_preserved`, `cross_chain_transaction_checks`, `cross_chain_check_tx_inputs`; external `amount_tests::MoneyRangeTest` |
| Fairbit chain-specific maximum | COVERED | `monetary_rules_defaults_and_validity`, parsing test, cross-chain tests, signing test; max is the approved 210,000,000 FBT |
| Context-aware monetary checks | COVERED | `CheckTransaction` and `CheckTxInputs` take explicit `MonetaryRules`; parsing takes explicit max; signing takes explicit max; fee args use chain params. All are exercised |
| Context-free helper behaviour | PARTIALLY COVERED | Single-argument `ParseMoney` and default signing creator are explicitly tested as Bitcoin-limit defaults. Single-argument `AmountFromValue`/`ParseFeeRate` defaults are checked, but the context-free kernel `CheckTransaction` overload is not tested in `monetary_tests` |
| Prevention of Fairbit limit leakage into Bitcoin | COVERED | Same Fairbit-above-Bitcoin amounts rejected by Bitcoin rules in `cross_chain_transaction_checks`, `cross_chain_check_tx_inputs`, parsing, fee args and signing. Global `MAX_MONEY` constant is also asserted unchanged |
| Prevention of Bitcoin limit leakage into valid Fairbit paths | COVERED | `MAX_MONEY+1` and `MAX_MONEY+1` input accepted by synthetic Fairbit rules in `CheckTransaction`, `CheckTxInputs`, `GetValueOut`, parsing, fee args and signing |

### D. Arithmetic safety

| Item | Status | Evidence and gap |
|---|---|---|
| Addition boundaries | COVERED | Pre-addition guards exercised in `CheckTransaction` (`split_over`, `many_large`) and `CheckTxInputs` (500 inputs); `GetValueOut` pre-addition guard; `ConnectBlock` accumulated fee guard |
| Subtraction boundaries | PARTIALLY COVERED | `Cross-chain_check_tx_inputs` verifies input below output rejection; subtraction guard in `nValueIn > max - value` is exercised. No direct test for underflow near zero beyond the belowout case |
| Multiplication where applicable | NOT APPLICABLE | Monetary validation helpers do not multiply amounts; subsidy uses right shift. No multiplication path to test here |
| Integer conversion boundaries | PARTIALLY COVERED | `fairbit_subsidy_vectors` tests `INT_MIN`, `INT_MAX`; parsing tests `92233720368.54775808`; `IsValid` tests `INT64_MAX/2+1`. No test of era `int64_t` cast near 64-bit limits beyond `int` extremes |
| Negative-value rejection | COVERED | `CheckTransaction`, `CheckTxInputs`, `GetValueOut`, parsing, signing, and rule validity |
| Overflow prevention before addition | COVERED | `CheckTransaction`, `CheckTxInputs`, `GetValueOut`, `ConnectBlock` all exercised with overflow-inducing inputs |
| Maximum-value comparisons | COVERED | Exact max and max+1 tested for rules, parsing, transactions, inputs, outputs, signing |

### Coverage summary

- Existing provisional schedule and limit tests are strong.
- Production **maximum** coverage is present.
- Production **schedule** coverage is absent.
- Coinbase boundary coverage is absent from `monetary_tests`.
- One-satoshi lower-bound coverage is absent.
- Context-free kernel overload is untested in `monetary_tests`.

---

## 9. Required Test Additions

No test code is written in this phase. All proposed names below were checked
against `--list_content` and the source; none collides with an existing test
name in `monetary_tests` or `fairbit_tests`.

### Group 1 — Essential Stage 1 tests

All located in `src/test/monetary_tests.cpp`, using synthetic
`Consensus::MonetaryRules` and `Consensus::Params` only. No production chain
type is required.

| # | Proposed test name | Property tested | Inputs | Expected result | Why necessary | Production API | Dependencies | Stage | Importance |
|---:|---|---|---|---|---|---|---|---|---|
| 1 | `production_fairbit_rules_and_range` | Production rule object is valid and its range is exact | `MonetaryRules{21'000'000'000'000'000, 10'000'000'000, 1'050'000, FAIRBIT_ELIGIBLE_BLOCKS}`; values 0, 1, `MAX_MONEY`, `MAX_MONEY+1`, `FAIRBIT_MAX_MONEY`, `FAIRBIT_MAX_MONEY+1`, -1; synthetic production `Consensus::Params`; global `MAX_MONEY`/`MoneyRange` | `IsValid()`; `MoneyRange` true for 0, 1, `MAX_MONEY`, `MAX_MONEY+1`, max; false for max+1, -1; `Params::GetMonetaryRules()` returns the production fields; global `MAX_MONEY` unchanged and global `MoneyRange(MAX_MONEY+1)` false | Establishes production rules without production chain; closes range lower-bound gap | `Consensus::MonetaryRules`, `MoneyRange`, `IsValid`, `Params::GetMonetaryRules`, global `MoneyRange` | `consensus/monetary.h`, `consensus/params.h`, `consensus/amount.h` | Stage 1 | Mandatory |
| 2 | `production_fairbit_subsidy_vectors` | Approved Interpretation A schedule and total issuance | Synthetic production `MonetaryRules` and `Consensus::Params`; heights -1, `INT_MIN`, 0, 1, 1'050'000, 1'050'001, 2'100'000, 2'100'001, 35'700'000, 35'700'001, `INT_MAX`; independent 34-era vector | Heights <= 0 -> 0; height 1 and 1,050,000 -> 100 FBT; 1,050,001 and 2,100,000 -> 50 FBT; 2,100,001 -> 25 FBT; 35,700,000 -> 1 sat; 35,700,001 and `INT_MAX` -> 0; all 34 era vectors match; total `20'999'999'988'450'000`; residual `11'550'000`; total <= max; `GetSubsidy` and `GetBlockSubsidy` agree | Closes D4H-009 and the missing production schedule coverage | `MonetaryRules::GetSubsidy`, `GetBlockSubsidy` | `validation.h` for `GetBlockSubsidy`, `consensus/params.h` | Stage 1 | Mandatory |
| 3 | `production_fairbit_transaction_boundaries` | `CheckTransaction` uses production max and pre-addition guards | Transactions: zero output, 1-satoshi output, exact `FAIRBIT_MAX_MONEY`, max+1, two outputs totaling max, total+1, 3 x max, negative, mixed zero+max | Zero and 1 sat accepted; exact max accepted; max+1 rejected `bad-txns-vout-toolarge`; split max accepted; total+1 and 3 x max rejected `bad-txns-txouttotal-toolarge`; negative rejected `bad-txns-vout-negative`; Bitcoin rules reject Fairbit-above-Bitcoin values | Ensures production rules reach transaction validation unchanged | `CheckTransaction(tx, state, money)` | `consensus/tx_check.h` | Stage 1 | Mandatory |
| 4 | `production_fairbit_get_value_out_boundaries` | Explicit `GetValueOut` boundary and throw behaviour at production max | Transactions with aggregate 0, max, max+1, max-1 limit, negative; limits `FAIRBIT_MAX_MONEY`, `FAIRBIT_MAX_MONEY-1`, `MAX_MONEY` | Returns exact totals within limit; throws `std::runtime_error("GetValueOut: value out of range")` at limit and for negative/above-limit outputs | Confirms shared helper accepts chain max and rejects boundary violations | `CTransaction::GetValueOut` | `primitives/transaction.h` | Stage 1 | Mandatory |
| 5 | `production_fairbit_input_and_fee_boundaries` | `CheckTxInputs` input, output and fee boundaries and overflow | `CCoinsViewCache`; inputs 1 sat, max, max+1, 500 x max; outputs 0, max, max+1 context; fee max; belowout; Bitcoin comparison | 1 sat and max inputs accepted; max fee accepted; max+1 input rejected `bad-txns-inputvalues-outofrange`; belowout rejected `bad-txns-in-belowout`; 500 inputs rejected before overflow; Bitcoin rules reject Fairbit-only input | Confirms chain-specific input/fee validation with production rules | `Consensus::CheckTxInputs` | `consensus/tx_verify.h`, `coins.h` | Stage 1 | Mandatory |
| 6 | `production_fairbit_parsing_and_signing_limits` | Chain-aware and default parsing/signing behaviour at production max | `ParseMoney`, `AmountFromValue`, `ParseFeeRate`, `MutableTransactionSignatureCreator`, `SignTransaction` with explicit `FAIRBIT_MAX_MONEY` and single-argument defaults; values 0, 1 sat, `MAX_MONEY`, `MAX_MONEY+1`, `FAIRBIT_MAX_MONEY`, `FAIRBIT_MAX_MONEY+1`, -1 | Chain-aware calls accept up to production max and reject above; single-argument/default calls keep Bitcoin limit; no global default change | Documents D4H-001 and prevents accidental legacy-default change | `ParseMoney`, `AmountFromValue`, `ParseFeeRate`, signing APIs | `util/moneystr.h`, `rpc/util.h`, `script/sign.h` | Stage 1 | Mandatory |
| 7 | `bitcoin_monetary_regression_preserved` | Explicit Bitcoin monetary regression guard | `MAX_MONEY`, global `MoneyRange`, `BitcoinMonetaryRules()`, Bitcoin `Consensus::Params`, `GetBlockSubsidy` at 0/210,000/6,930,000 | `MAX_MONEY == 2'100'000'000'000'000`; `MoneyRange(MAX_MONEY)` true and `MAX_MONEY+1` false; Bitcoin rules remain `MAX_MONEY`, 50 COIN, 210,000, `BITCOIN_HALVING`; subsidy boundaries unchanged; Bitcoin rules reject `MAX_MONEY+1` | Makes global-limit preservation an explicit test property | `consensus/amount.h`, `BitcoinMonetaryRules`, `GetBlockSubsidy` | `validation.h` | Stage 1 | Mandatory |
| 8 | `fairbit_provisional_profile_preserved` | Guard that the provisional test-chain profile was not changed | `CreateChainParams(FAIRBIT_TESTNET)` and `FAIRBIT_REGTEST` consensus fields | `nMaxMoney == 210'000'000*COIN`; `nInitialSubsidy == 500*COIN`; `nSubsidyHalvingInterval == 210'000`; `FAIRBIT_ELIGIBLE_BLOCKS`; target spacing 600 | Prevents accidental mixing of production and provisional profiles during test additions | `CreateChainParams`, `GetConsensus` | `chainparams.h`, `util/chaintype.h` | Stage 1 | Mandatory |

### Group 2 — Essential Stage 2 consensus tests

| # | Proposed test name | Property tested | Inputs | Expected result | Why necessary | Production API | Location | Dependencies | Stage | Importance |
|---:|---|---|---|---|---|---|---|---|---|---|
| 9 | `production_fairbit_check_block_rules` | `CheckBlock` passes chain `MonetaryRules` into `CheckTransaction` | Synthetic production `Consensus::Params`; blocks containing coinbase and transactions with max, max+1, aggregate-max, aggregate+1, negative outputs; work/merkle checks disabled or satisfied | Block with fee-valid max-output tx passes context-free checks; max+1 tx fails with `bad-txns-vout-toolarge`; aggregate overflow fails; Bitcoin params reject Fairbit-only tx | Verifies block-level chain context reaches transaction validation | `CheckBlock` | `src/test/monetary_tests.cpp` | `validation.h`, block and tx builders | Stage 2 | Mandatory |
| 10 | `production_fairbit_coinbase_and_fee_limits` | Block coinbase and accumulated fee limits at production values | Synthetic/controlled chain fixture or existing regtest fixture; coinbase at subsidy, subsidy+fees, above; accumulated fees at max and max+1 | Valid coinbase accepted; overpay rejected `bad-cb-amount`; accumulated fee over max rejected `bad-txns-accumulated-fee-outofrange` | Closes coinbase boundary gap and checks fee sum guard | `ConnectBlock`, `GetBlockSubsidy`, `GetValueOut` | `src/test/monetary_tests.cpp` or `fairbit_tests.cpp` if chain fixture needed | Existing chain test harness; production values via synthetic rules | Stage 2 | Mandatory |
| 11 | `production_fairbit_chain_isolation` | No leakage between Bitcoin and Fairbit consensus rules | Same transactions and inputs tested under Bitcoin and synthetic production rules; `FAIRBIT_TESTNET`/`REGTEST` remain provisional | Bitcoin rejects Fairbit-above-Bitcoin values; Fairbit accepts them; global `MAX_MONEY`/`MoneyRange` unchanged; provisional test chain values unchanged | Regression guard for D4D-002B and D4D-003 | Consensus helpers, chainparams | `src/test/monetary_tests.cpp` or `fairbit_tests.cpp` | Stage 1 fixtures | Stage 2 | Mandatory |
| 12 | `production_fairbit_subsidy_validation_agreement` | Mining/validation subsidy agreement | `GetBlockSubsidy` vs `MonetaryRules::GetSubsidy` at production boundary heights; block reward calculation | Both return identical production values and totals | Confirms validation and mining share subsidy source before Stage 3 | `GetBlockSubsidy`, `MonetaryRules::GetSubsidy` | `src/test/monetary_tests.cpp` | Stage 1 vectors | Stage 2 | Required |

### Group 3 — Deferred mining tests

| # | Proposed test name | Property tested | Inputs | Expected result | Why necessary | Production API | Location | Dependencies | Stage | Importance |
|---:|---|---|---|---|---|---|---|---|---|---|
| 13 | `production_fairbit_miner_fee_accumulation` | Miner pre-addition fee guard and coinbase reward bound | Block assembler with many high-fee transactions near chain max | Miner rejects or stops before overflow/invalid block; coinbase reward bounded by chain max | D4H-008; miner hardening is not consensus | `BlockAssembler::AddToBlock`, `CreateNewBlock` | `src/test/miner_tests.cpp`, new tests | Miner source change authorization | Stage 3 | Required before production mining |
| 14 | `production_fairbit_miner_coinbase_construction` | Miner coinbase at production subsidy + fees boundaries | Synthetic production chain parameters (after production identity exists) | Coinbase reward matches subsidy + fees; no overpay | Confirms end-to-end mining/validation consistency | `BlockAssembler`, `GetBlockSubsidy` | `src/test/miner_tests.cpp` | Production chain identity or authorized synthetic harness | Stage 3 | Required |

### Group 4 — Deferred wallet/RPC/GUI/IPC tests

| # | Proposed test name | Property tested | Inputs | Expected result | Why necessary | Production API | Location | Dependencies | Stage | Importance |
|---:|---|---|---|---|---|---|---|---|---|---|
| 15 | `fairbit_wallet_chain_context_limits` | Wallet always uses chain max, including no-chain fallback policy | Wallet amount checks, `wallet.cpp:3016` fallback; chain-aware and missing-context cases | Fairbit wallet accepts up to 210M FBT and rejects above; no silent Bitcoin-limit fallback in a Fairbit wallet | D4H-003 | Wallet monetary checks | `src/wallet/test/` | Wallet policy decision/audit | Stage 4 | Required before production wallet |
| 16 | `fairbit_rpc_chain_amount_limits` | RPC callers pass chain max and report errors correctly | `rawtransaction`, `mempool`, `blockchain` RPC amount paths | Accept up to Fairbit max, reject above, preserve Bitcoin defaults | Caller audit | RPC parsing helpers | `src/test/rpc_tests.cpp` or wallet RPC tests | Stage 4 audit | Stage 4 | Required |
| 17 | `fairbit_offline_tool_limit_policy` | Offline `bitcoin-tx` policy matches owner decision | `bitcoin-tx` amount parsing with amounts above 21M FBT | Behaviour matches approved D4H-002 policy | Owner decision D4H-002 | `src/bitcoin-tx.cpp` | Functional/tool tests | Owner decision | Stage 4 or tool phase | Required if policy changes |
| 18 | `fairbit_gui_unit_and_max_labels` | GUI labels and chain-aware max | Overview labels, amount display; `BitcoinUnits::maxMoney` | No stale 21M BTC label; displays chain-appropriate values | D4H-004, D4H-005 | Qt UI/units | `src/qt/test/` | GUI build (`BUILD_GUI=ON`) | Stage 5 | Required before GUI |
| 19 | `fairbit_ipc_monetary_contract` | IPC does not apply Bitcoin schema max to Fairbit amounts | `mining.capnp` `maxMoney`, IPC calls | Chain-aware amounts accepted; no Bitcoin-limit rejection leakage | D4H-006 | IPC mining interface | `src/ipc/test/ipc_tests.cpp` | IPC/capnp build | Stage 5 | Required before IPC |

Test count if Group 1 is implemented: 8 new cases, total `monetary_tests` = 18.
Group 1 is the only scope proposed for Stage 1.

---

## 10. Can Stage 1 Be Tested Without Production Fairbit Chain Identity?

### 10.1 What can be tested independently

- `Consensus::MonetaryRules` is a standalone value struct
  (`src/consensus/monetary.h:30-34`) with default member initializers and
  `constexpr` `MoneyRange`, `IsValid`, and `GetSubsidy`.
- `Consensus::Params::GetMonetaryRules()` (`src/consensus/params.h:133-135`)
  constructs `MonetaryRules` from the four fields:
  `nMaxMoney`, `nInitialSubsidy`, `nSubsidyHalvingInterval`, `subsidy_schedule`.
- `GetBlockSubsidy` (`src/validation.cpp:1834-1837`) takes `Consensus::Params`
  and delegates to `GetMonetaryRules().GetSubsidy(nHeight)`.
- `CheckTransaction` (`src/consensus/tx_check.cpp:19-67`) takes
  `const Consensus::MonetaryRules& money`.
- `Consensus::CheckTxInputs` (`src/consensus/tx_verify.cpp:170-220`) takes
  `const MonetaryRules& money`.
- `CTransaction::GetValueOut(CAmount max_money)` takes an explicit limit.
- `ParseMoney(string, max_money)`, `AmountFromValue(value, max_money, decimals)`
  and `ParseFeeRate(json, max_money)` take explicit limits.
- `SignTransaction` and `MutableTransactionSignatureCreator` take explicit
  monetary limits.
- `CheckBlock` (`src/validation.h:391`) takes `const Consensus::Params&` and
  reads `GetMonetaryRules()` at `src/validation.cpp:3924`, then calls
  `CheckTransaction(*tx, tx_state, money)` at line 3965.

The existing tests already exercise parts of this pattern:
`FairbitRules()` at `src/test/monetary_tests.cpp:59-65` and synthetic
`Consensus::Params` at lines 121–130 and 250–256.

### 10.2 What requires an actual chain parameter object

- `CheckBlock` requires a `Consensus::Params` object. It does not require a
  registered chain type. A default-constructed `Consensus::Params` plus the four
  production fields can exercise it. If a block header check is enabled, valid
  PoW/nBits must be supplied; tests can use `fCheckPOW=false` and
  `fCheckMerkleRoot=false` or a valid synthetic header as appropriate.
- `GetBlockSubsidy` requires a `Consensus::Params`.
- `BlockAssembler` and `ConnectBlock` require chain state or a chain state
  fixture. Those belong to Stage 2/3 or use the existing `FAIRBIT_REGTEST`
  fixture. They cannot be instantiated from a bare `MonetaryRules` alone.

### 10.3 What requires a production chain type

None of the Stage 1 tests require a production `ChainType::FAIRBIT`. The current
`ChainType` enum (`src/util/chaintype.h`) has `MAIN`, `TESTNET`, `SIGNET`,
`REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST` only. No production
chain class exists in `src/kernel/chainparams.cpp`.

A production `ChainType::FAIRBIT` is required only for:

- Testing production parameters through `CreateChainParams(ChainType::FAIRBIT)`.
- Testing production genesis, magic, ports, prefixes, activation, difficulty or
  chain work.
- End-to-end node/mining/wallet functional tests against a production-parameter
  regtest chain.

Those are out of scope for Stages 1 and 2.

### 10.4 Controlled test-only construction and fidelity

`Consensus::MonetaryRules{FAIRBIT_MAX_MONEY, 100*COIN, 1'050'000,
SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS}` and a `Consensus::Params` with the same
four fields represent the approved production monetary semantics exactly for the
functions listed in Section 10.1. These functions receive the rules as an
explicit parameter; the test object goes through the same code paths as a
production chain would after `GetMonetaryRules()`.

Limits of test-only construction:

- It does not test chain registration, `CreateChainParams`, genesis, network
  identity, activation, or production difficulty.
- It does not test `BlockAssembler` or wallet/RPC callers that obtain chain
  parameters from a live chain state.
- It can prove the monetary rules object and direct consensus helpers behave
  correctly; it cannot prove that a future production chain class wires the same
  values. That wiring must be reviewed and tested when production identity is
  authorized.

### 10.5 Conclusion

**Yes, Stage 1 can be performed without a production `ChainType::FAIRBIT`.**
Test-only `MonetaryRules` and `Consensus::Params` objects exercise the same
production code paths for the Stage 1 APIs. The tests must be named and scoped so
that they do not claim to test a production chain network.

---

## 11. Stage 1 Test-Only Scope

### 11.1 Candidate file sufficiency

`src/test/monetary_tests.cpp` is sufficient for all Group 1 additions.

- The file is already registered at `src/test/CMakeLists.txt:70`.
- The suite is already discovered by CMake's `add_boost_test` regex.
- No registration change is needed for new test cases inside the existing
  `BOOST_AUTO_TEST_SUITE(monetary_tests)`.
- If a new suite or a new source file were added, `src/test/CMakeLists.txt` would
  need a change. Such a change is **not** needed for the proposed Stage 1 scope
  and would require separate explicit approval.

### 11.2 Exact Stage 1 scope

| Item | Definition |
|---|---|
| Permitted file | `src/test/monetary_tests.cpp` only |
| Permitted change type | Additions only: new test cases, helpers, constants, includes required by the additions. Do not remove or weaken existing assertions or tests |
| Existing suite | Keep `BOOST_AUTO_TEST_SUITE(monetary_tests)` |
| Proposed cases | The 8 Group 1 tests in Section 9 |
| APIs exercised | `Consensus::MonetaryRules`, `MoneyRange`, `IsValid`, `GetSubsidy`, `BitcoinMonetaryRules`, `Consensus::Params::GetMonetaryRules`, `GetBlockSubsidy`, `CheckTransaction`, `Consensus::CheckTxInputs`, `CTransaction::GetValueOut`, `ParseMoney`, `AmountFromValue`, `ParseFeeRate`, `MutableTransactionSignatureCreator`, `SignTransaction`, and `CreateChainParams` for the provisional registration guard |
| Expected results | All production values in Section 3; all Bitcoin values unchanged; all provisional values preserved; all new and existing tests pass |
| Bitcoin regression checks | Existing `monetary_tests::bitcoin_subsidy_preserved`, new `bitcoin_monetary_regression_preserved`, `amount_tests`, `validation_tests`, `transaction_tests`, `script_tests`, `rpc_tests`, `util_tests`, `compress_tests`, `feerounder_tests` and kernel tests remain passing |
| Fairbit regression checks | All 10 existing `monetary_tests` cases remain unchanged and pass; all 5 `fairbit_tests` pass; provisional test-chain values unchanged |
| Test-only construction | Yes, sufficient for Stage 1 |
| Production source changes | None. Existing production code must remain untouched |
| Registration changes | None needed. `src/test/CMakeLists.txt` remains unchanged |
| Build configuration | Unchanged. Existing `build/` configuration and artifacts preserved |
| Explicit exclusions | No production chain type, no chainparams changes, no consensus source changes, no global `MAX_MONEY` change, no legacy default change, no miner/wallet/RPC/GUI/IPC source changes, no historical report edits |

### 11.3 If a production defect is found

If a Group 1 test exposes a real defect in production code, Stage 1 must stop.
The defect must be reported with the exact failing API and evidence. Fixing
production source requires a separate explicit owner authorization. Do not patch
production code under the Stage 1 test-only scope.

---

## 12. Stage 1 Acceptance Gate

This gate is defined, not passed. No Stage 1 work has been authorized or run.

### 12.1 Gate G1 requirements

| # | Requirement | Verification |
|---:|---|---|
| 1 | Existing 10 `monetary_tests` cases remain unchanged and pass | Source diff shows no edits to existing cases; test run exit 0 |
| 2 | 8 new Group 1 cases pass and verify approved production values | Boost output lists all 18 cases; exit 0 |
| 3 | Bitcoin global monetary behaviour unchanged | `MAX_MONEY == 2'100'000'000'000'000`; `MoneyRange(MAX_MONEY)` true, `MAX_MONEY+1` false; Bitcoin subsidy boundaries unchanged; Bitcoin rules reject Fairbit-above-Bitcoin amounts |
| 4 | Chain-specific rules exercised correctly | Synthetic production rules accept 0, 1 sat, exact 21e15 sats; reject 21e15+1 and -1; `Params::GetMonetaryRules` matches |
| 5 | Exact maximum and one-satoshi-above boundaries tested | Assertions at `FAIRBIT_MAX_MONEY` and `FAIRBIT_MAX_MONEY+1` for rules, transaction, inputs, outputs, parsing, signing |
| 6 | Subsidy boundaries match Interpretation A | Heights -1/0 -> 0; 1/1,050,000 -> 100 FBT; 1,050,001/2,100,000 -> 50 FBT; 2,100,001 -> 25 FBT; 35,700,000 -> 1 sat; 35,700,001 -> 0; 34 eras; total 20,999,999,988,450,000; residual 11,550,000 |
| 7 | No integer overflow in tested paths | 500-input overflow test, 3 x max output test, `IsValid` max bound, int extreme heights |
| 8 | Test registration and execution documented | Exact commands, exit codes, 18/18 `monetary_tests` cases, `fairbit_tests` 5/5, regression suite results |
| 9 | No unrelated source files modified | `git diff --name-only` contains no non-test source; `git status` shows only allowed additions; `src/test/CMakeLists.txt` unchanged |
| 10 | Results reproducible | Same command sequence repeated; output captured; independent integer vector check recorded |

### 12.2 Test commands

Proposed commands (unexecuted in this phase):

```
cd /home/fairbitdev/projects/fairbit
cmake --build build --target test_bitcoin -j12
build/bin/test_bitcoin --run_test=monetary_tests --log_level=test_suite
build/bin/test_bitcoin --run_test=fairbit_tests --log_level=test_suite
ctest --test-dir build -R '^(monetary_tests|fairbit_tests|amount_tests|validation_tests|transaction_tests|script_tests|rpc_tests|util_tests|compress_tests|feerounder_tests)$' --output-on-failure
```

The exact CTest suite names should be confirmed from `ctest --test-dir build -N`
before running. `util_tests` may not be a suite name in this build; the Stage 1
report must list actual names and exit codes.

### 12.3 Expected reporting

- `monetary_tests`: 18 test cases, 18 passed, 0 failed (10 existing + 8 new).
- `fairbit_tests`: 5 cases, 5 passed.
- Regression suites: all selected cases pass, exit 0.
- Boost output or CTest output must show every new test name and the final
  "No errors detected" or CTest pass lines.
- A complete Stage 1 report must include commands, exit codes, diff stat,
  `git diff --check`, untracked counts, and confirmation that file `5` and
  identity remain unchanged.

### 12.4 Conditions for rejection

- Any new or existing test fails.
- Compile error.
- Any non-test source change.
- Any change to `src/test/CMakeLists.txt` or build configuration.
- Any production chain type or chain parameter addition.
- Any change to global `MAX_MONEY`, global `MoneyRange`, `MonetaryRules`, or
  legacy defaults.
- Any removal or weakening of existing tests.
- Any mismatch in production subsidy values or total issuance.
- A new test that is skipped or not actually registered.
- A test-only rules object presented as proof of production chain wiring.

### 12.5 Conditions for stopping

- A genuine production defect is found.
- An unexpected repository change occurs.
- A required API is missing or does not behave as expected.
- Scope needs to expand beyond `src/test/monetary_tests.cpp`.
- Owner authorization is absent or ambiguous.
- Any instruction conflicts with repository preservation.

### 12.6 Current gate status

**NOT PASSED — NOT RUN.** No Stage 1 authorization exists.

---

## 13. Stage 2 Dependency and Readiness

### 13.1 Is D.4H correct that Stage 2 must follow Stage 1?

Yes. Stage 2 consensus tests need the production rules fixture, subsidy vectors,
and boundary style established in Stage 1. The Stage 1 fixture prevents duplicate
or inconsistent production constants. Stage 2 should remain unauthorized until
Stage 1 passes Gate G1 and the owner reviews the evidence.

### 13.2 Stage 2 consensus targets

| File | Function | Current source status | Stage 2 test need |
|---|---|---|---|
| `src/consensus/tx_check.cpp` | `CheckTransaction` | Uses `money.max_money` at lines 37–38 and pre-add guard at 39–40 | Production-rule boundary and overflow tests |
| `src/consensus/tx_verify.cpp` | `Consensus::CheckTxInputs` | Uses `money.MoneyRange` and pre-add guard at 191–193; `GetValueOut(money.max_money)` at 201; fee check at 209–211 | Production input/output/fee boundary tests |
| `src/primitives/transaction.cpp` | `GetValueOut(CAmount max_money)` | Explicit limit, pre-add guard, throws on range error | Production max/max+1/aggregate tests |
| `src/validation.cpp` | `CheckBlock` | Gets `money` at 3924; calls `CheckTransaction` with `money` at 3965 | Synthetic production-params block tests |
| `src/validation.cpp` | `ConnectBlock` | Gets `money` at 2298; accumulated fee guard at 2534–2538; coinbase reward at 2602–2606 | Coinbase and accumulated-fee boundary tests via chain fixture |
| `src/validation.cpp` | `GetBlockSubsidy` | Delegates to `GetMonetaryRules().GetSubsidy` at 1834–1837 | Production subsidy agreement check |
| `src/validation.cpp` | `MemPoolAccept` | Passes `money` at 890 | Mempool acceptance/rejection test where practical |

### 13.3 What Stage 2 still needs

- Gate G1 report with complete evidence.
- Written owner authorization for Stage 2.
- A decision on whether Stage 2 may add a test harness for chain-state block
  connection using synthetic production rules, or only use the existing
  `FAIRBIT_REGTEST` fixture for chain-state tests. Production values in
  `ConnectBlock` cannot be tested through the existing provisional chain without
  either a synthetic test chain or a production chain class. That design choice
  must be explicit before Stage 2 work starts.
- Clarification that `src/test/fairbit_tests.cpp` additions are Stage 2 only and
  must use existing test chains without claiming production chain coverage.
- A rule that any consensus source defect stops Stage 2 and requires separate
  defect authorization.

Stage 2 is **not authorized** in this phase and no consensus source was changed.

---

## 14. Test Infrastructure and Build Limitations

### 14.1 Historical D.3.1 environment

| Item | Historical claim | Current inspection | Effect on monetary testing |
|---|---|---|---|
| Unit test binary | Built, exit 0 | `build/bin/test_bitcoin` exists, 649,193,288 bytes, Dec 18 09:11 | Monetary tests can run in existing environment |
| CTest entries | 160 entries: 154 passed, 1 skipped, 5 not run | `build/src/test/CTestTestfile.cmake` has the `monetary_tests` entry; CTestCostData has `monetary_tests` | Five not-run entries are auxiliary non-Fairbit targets; they do not affect `monetary_tests` |
| Skipped | `script_assets_tests` | Same historical result; no relation to monetary tests | No effect |
| GUI | Disabled/not built | `BUILD_GUI=OFF` | No effect on Stage 1/2 unit tests; affects Stage 5 only |
| IPC | Disabled, no `capnp` | `ENABLE_IPC=OFF` | No effect on Stage 1/2; affects IPC tests only |
| Fuzz | Disabled | `BUILD_FOR_FUZZING=OFF`, `BUILD_FUZZ_BINARY=OFF` | No effect on Stage 1/2 |
| Bench | Not built | `BUILD_BENCH=OFF` | No effect |
| CTest log | D.3.1 report recorded results | `build/Testing/Temporary/LastTest.log` has no `monetary_tests` entry; `CTestCostData.txt` line 70 has `monetary_tests 1 0.425085` | Historical pass status cannot be re-proven from that log; new Stage 1 run must record fresh output |

### 14.2 Can Stage 1 be validated in the existing environment?

Yes. Stage 1 only adds unit tests to the already-built `test_bitcoin` target
using existing headers and libraries. No GUI, IPC, capnp, fuzz or external chain
is needed. The existing build has `BUILD_TESTS=ON` and a working
`test_bitcoin` binary. A rebuild of `test_bitcoin` will compile the updated
`monetary_tests.cpp`.

No dependency was installed and no configuration was changed in this phase.

---

## 15. Bitcoin Regression Coverage

### 15.1 Existing regression tests

| Property | Existing test | Status |
|---|---|---|
| Global `MAX_MONEY` remains 21,000,000 BTC | `monetary_tests::monetary_rules_defaults_and_validity` checks `btc.max_money == MAX_MONEY == 21'000'000*COIN`; `amount_tests::MoneyRangeTest` checks global `MoneyRange` | COVERED |
| Bitcoin subsidy schedule unchanged | `monetary_tests::bitcoin_subsidy_preserved`; `validation_tests::block_subsidy_test`, `subsidy_limit_test` | COVERED |
| Global monetary helpers preserve semantics | `amount_tests::MoneyRangeTest`, `GetFeeTest`, `BinaryOperatorTest`, `ToStringTest`; `compress_tests::compress_amounts`; `rpc_tests::rpc_parse_monetary_values` | COVERED historically; not re-run |
| Fairbit limit not applied globally | `monetary_rules_defaults_and_validity`: global `MAX_MONEY` and BTC range; `cross_chain_transaction_checks` rejects Fairbit max on BTC; parsing single-arg rejects 22M FBT; fee args reject 22M on Bitcoin; signing default rejects `MAX_MONEY+1` | COVERED |
| Existing transaction amount checks work for Bitcoin | `cross_chain_transaction_checks`, `cross_chain_check_tx_inputs`, `get_value_out_explicit_limits` with `BitcoinMonetaryRules()`; `transaction_tests`; `script_tests` | COVERED, with specific Bitcoin comparisons in monetary tests |
| No accidental replacement of `MAX_MONEY` or `MoneyRange` | Source inspection: `src/consensus/amount.h:26-27` unchanged global definitions; `src/consensus/monetary.h` has separate chain-specific `MoneyRange`; `static_assert`s protect Bitcoin defaults; `git diff` of `amount.h` does not replace the constant | COVERED by source state; no test directly diffs source |
| Context-free kernel `CheckTransaction` uses Bitcoin rules | Source inspection `src/kernel/bitcoinkernel.cpp:1557`; no test in `monetary_tests` | PARTIALLY COVERED; not built/tested in this configuration if kernel tests are absent |

### 15.2 Recommended new regression test

The Stage 1 test `bitcoin_monetary_regression_preserved` (Group 1, #7) is
recommended to make the first five properties a direct single regression guard:
it checks the literal `MAX_MONEY` value, global `MoneyRange` boundaries,
`BitcoinMonetaryRules()` fields, Bitcoin subsidy boundaries, and Bitcoin rejection
of a Fairbit-above-Bitcoin transaction. It does not change any global definition.

The context-free kernel overload should be covered in a separate kernel test
scope if the kernel library/test target is built. It must not be added to
`monetary_tests.cpp` as a dependency on an optional build target unless that
target is available. In the current build, no kernel test binary is listed among
the five built binaries.

---

## 16. Proposed Test File Authorization Boundary

No file is authorized in Phase D.4H.1. The table defines the boundary for a future
owner authorization.

| Path | Classification | Stage | Reason |
|---|---|---|---|
| `src/test/monetary_tests.cpp` | **ALLOWED IF EXPLICITLY AUTHORIZED** — test additions only | Stage 1 | Sole Stage 1 test file; already registered; no existing test may be removed or weakened |
| `src/test/CMakeLists.txt` | READ-ONLY INSPECTION ONLY (registration change REQUIRES SEPARATE APPROVAL) | Stage 1 | Already registers `monetary_tests.cpp` at line 70; no change needed |
| `src/consensus/monetary.h` | READ-ONLY INSPECTION ONLY | Stage 1/2 | Approved rules already implemented; change is consensus-critical and needs separate approval |
| `src/consensus/amount.h` | READ-ONLY INSPECTION ONLY | Stage 1/2 | Global `MAX_MONEY` and `MoneyRange` must remain Bitcoin defaults |
| `src/consensus/params.h` | READ-ONLY INSPECTION ONLY | Stage 1/2 | Monetary fields and accessor already exist |
| `src/consensus/tx_check.cpp`, `src/consensus/tx_check.h` | READ-ONLY INSPECTION ONLY | Stage 2 | Chain-aware validation already implemented; no source change proposed |
| `src/consensus/tx_verify.cpp`, `src/consensus/tx_verify.h` | READ-ONLY INSPECTION ONLY | Stage 2 | Chain-aware validation already implemented |
| `src/primitives/transaction.cpp`, `src/primitives/transaction.h` | READ-ONLY INSPECTION ONLY | Stage 2 | `GetValueOut(max_money)` already explicit |
| `src/validation.cpp`, `src/validation.h` | READ-ONLY INSPECTION ONLY | Stage 2 | Consensus paths already pass chain rules; defects need separate approval |
| `src/kernel/chainparams.cpp` | OUT OF SCOPE / REQUIRES SEPARATE APPROVAL | Later | Provisional test values must remain; production parameters need identity approval |
| `src/util/chaintype.h` | OUT OF SCOPE / REQUIRES SEPARATE APPROVAL | Later | Adding production `ChainType::FAIRBIT` is production identity work |
| `src/node/miner.cpp`, `src/node/mining_args.cpp`, `src/node/mempool_args.cpp` | OUT OF SCOPE for Stage 1; READ-ONLY for Stage 2; mining change requires Stage 3 approval | Stage 3+ | Miner fee accumulation is D4H-008; fee args are already chain-aware |
| `src/wallet/*`, `src/rpc/*`, `src/script/sign.*`, `src/util/moneystr.*`, `src/common/types.h` | READ-ONLY INSPECTION ONLY / OUT OF SCOPE for Stage 1 | Stage 4 | Legacy defaults and wallet/RPC callers need separate audit/authorization |
| `src/bitcoin-tx.cpp` | OUT OF SCOPE / REQUIRES OWNER DECISION D4H-002 | Stage 4 or tool phase | Offline tool policy is an owner decision |
| `src/qt/*` | OUT OF SCOPE / REQUIRES GUI BUILD AND D4H-004/005 | Stage 5 | GUI labels and unit naming are separate work |
| `src/ipc/*` | OUT OF SCOPE / REQUIRES IPC BUILD AND D4H-006 | Stage 5 | IPC schema max and tests need separate build/setup |
| `test/functional/feature_fairbit_*.py` | READ-ONLY INSPECTION ONLY / OUT OF SCOPE | Stage 6 | Provisional-profile functional regression only; production functional tests do not exist |
| `src/test/fairbit_tests.cpp` | READ-ONLY INSPECTION ONLY for Stage 1; ALLOWED IF EXPLICITLY AUTHORIZED for Stage 2 | Stage 2 | Existing 5 cases must pass; Stage 2 may add chain-fixture tests only with separate Stage 2 authorization |
| `src/test/fuzz/*`, `src/bench/*` | OUT OF SCOPE | Later | Fuzz/bench disabled; no monetary build target |
| `build/`, `build/CMakeCache.txt` | OUT OF SCOPE | All | Build configuration and artifacts preserved |
| `fairbit-docs/PHASE_D4H1_MONETARY_TEST_INVENTORY_AND_STAGE1_READINESS_AUDIT.md` | CREATED IN D.4H.1; READ-ONLY afterwards | D.4H.1 only | Sole new file for this phase |
| Existing reports in `fairbit-docs/` | READ-ONLY INSPECTION ONLY | All | Historical preservation requirement |
| Root-level file `5` | PRESERVED, NEVER TOUCH | All | Existing untracked zero-byte file; do not modify or delete |

No whole-directory permission is proposed. Any path not explicitly allowed in a
future written authorization is prohibited.

---

## 17. Owner Authorization Request Preparation

The following is a **proposal only**. It is not approved, not granted and not
signed by the owner. Status remains **OWNER APPROVED — IMPLEMENTATION NOT
AUTHORIZED**.

### 17.1 Proposed Stage 1 authorization statement (NOT APPROVED)

**Objective:** Add production-value monetary unit tests that verify the approved
Fairbit monetary policy, the exact maximum and one-satoshi-above boundary, the
Interpretation A subsidy schedule, chain-specific isolation from Bitcoin, and
preservation of legacy Bitcoin defaults. Do not change production code.

**Exact permitted file path:**

- `src/test/monetary_tests.cpp`

**Permitted change types:**

- Add new test cases, helpers, constants and needed includes inside the existing
  `monetary_tests` suite.
- Do not remove, rename, disable or weaken existing tests or assertions.
- Do not edit any other file, including `src/test/CMakeLists.txt`.

**Permitted test additions:**

- The 8 Group 1 tests in Section 9 (production rules/range, production subsidy
  vectors, transaction boundaries, `GetValueOut` boundaries, input/fee
  boundaries, parsing/signing chains, Bitcoin regression guard, provisional
  profile guard). Test names may be adjusted only to avoid a real collision and
  must be reported.

**Prohibited changes:**

- No production source changes, including consensus source, headers,
  `amount.h`, `monetary.h`, `params.h`, `tx_check.cpp`, `tx_verify.cpp`,
  `transaction.cpp`, `validation.cpp`, `chainparams.cpp`, `chaintype.h`.
- No test registration or build configuration changes.
- No production `ChainType::FAIRBIT`, genesis, magic, ports, prefixes,
  activation, difficulty, checkpoints or minimum chain work.
- No change to provisional test-chain values.
- No change to global `MAX_MONEY`, global `MoneyRange`, legacy defaults or
  offline `bitcoin-tx` policy.
- No miner, wallet, RPC, GUI or IPC source changes.
- No edits to historical reports, `build/` configuration or untracked files.
- No staging, commit, push, branch switch, reset, clean, stash or restore.
- No dependency installation.

**Required acceptance criteria:**

- All 10 existing `monetary_tests` remain unchanged and pass.
- All 8 new Group 1 tests pass; suite reports 18 cases, 18 passed, 0 failed.
- `fairbit_tests` 5/5 passes.
- Bitcoin regression suites in Section 12 pass.
- Production schedule values, total issuance, residual, maximum and max+1
  boundaries match Section 3 exactly.
- `git diff` shows no non-test source changes; `git diff --check` exits 0.
- Repository preservation: 82 modified tracked files unchanged, 0 staged,
  file `5` preserved, HEAD/branch/origin unchanged, only one new report file in
  the stage report if authorized.
- No production chain type or chain parameters were added.

**Required completion report:** One Stage 1 report recording exact commands,
exit codes, complete test output (test names and counts), diff stat,
`git diff --check`, preservation checks, confirmation that existing tests were
not modified, and an independent integer check of the production vectors.

**Repository preservation requirements:** Keep all existing tracked and untracked
changes, `build/` artifacts, file `5`, branch `fairbit`, HEAD
`f0ab1465925dae3a0bac3953e0a67793571cd4d0` and origin intact. Stop on any
unexpected change.

### 17.2 Proposed Stage 2 authorization outline (NOT APPROVED, CONDITIONAL)

**Condition:** Stage 1 Gate G1 must pass, and the owner must review the Stage 1
report and explicitly authorize Stage 2.

**Objective:** Add consensus-level production-rule tests for `CheckBlock`,
`CheckTransaction`, `CheckTxInputs`, `GetValueOut`, accumulated fee and coinbase
boundaries, and chain isolation, using synthetic production `MonetaryRules` /
`Consensus::Params` and existing Fairbit test-chain fixtures. No consensus source
change is currently proposed.

**Potential files if separately allowed:**

- `src/test/monetary_tests.cpp` (Stage 2 test additions).
- `src/test/fairbit_tests.cpp` only if the Stage 2 authorization explicitly allows
  chain-fixture additions.
- No other file without separate written approval.

**Required design clarification before start:** Decide the block-connection
fixture for production values (synthetic test harness versus existing provisional
regtest fixture). Do not add a production chain type.

**Stop rule:** Any proven consensus defect stops Stage 2 and requires a separate
defect authorization naming the exact function and change. Do not patch consensus
source under the baseline Stage 2 scope.

---

## 18. Unresolved Questions and Risk Register

### 18.1 Unresolved questions

| ID | Category | Question | Evidence | Impact | Stage affected | Recommended resolution | Blocks Stage 1 | Blocks Stage 2 |
|---|---|---|---|---|---|---|---|---|
| D4H1-001 | TEST INFRASTRUCTURE | Can the historical D.3.1 pass/fail output be recovered for exact per-case evidence? | D.3.1 report and CTestCostData entry exist; `LastTest.log` has no `monetary_tests` output; file is untracked with no Git history | Historical count is reconciled; historical pass/fail cannot be independently re-run from log | Stage 1 | Record fresh Stage 1 output; do not rely on the historical log | No | No |
| D4H1-002 | ENGINEERING DESIGN | Should Stage 1 keep all 8 proposed tests in one file or add a shared production fixture helper? | `monetary_tests.cpp` already has local helpers; no shared monetary test helper exists | Affects test readability and duplicate constants | Stage 1 | Keep the fixture and constants local to `monetary_tests.cpp` in Stage 1; avoid new files | No | No |
| D4H1-003 | IMPLEMENTATION DETAIL | Should the Stage 1 production fixture be named to avoid confusion with `FairbitRules()` (provisional)? | Existing helper `FairbitRules()` uses provisional values `src/test/monetary_tests.cpp:59-65` | Clear naming avoids accidental use of provisional values as production | Stage 1 | Use an explicit `ProductionFairbitRules()` / `PRODUCTION_*` naming convention and document it in the Stage 1 report | No | No |
| D4H1-004 | TEST INFRASTRUCTURE | Are kernel tests available for the context-free `CheckTransaction` overload? | `src/kernel/bitcoinkernel.cpp:1557`; built binaries list has no kernel test target; D.4H notes kernel tests only if built | Context-free kernel overload coverage gap | Stage 1/separate kernel scope | Keep kernel overload out of Stage 1; add kernel test only if a kernel test target is authorized and available | No | No |
| D4H1-005 | ENGINEERING DESIGN | Which fixture should Stage 2 use to test production coinbase limits through `ConnectBlock`? | `ConnectBlock` uses chain state and production chain type does not exist; D.4H notes synthetic params and existing regtest fixture | Determines whether production coinbase tests can run without production chain identity | Stage 2 | Decide before Stage 2 authorization; do not add production `ChainType::FAIRBIT` | No | Yes for production coinbase test scope |
| D4H1-006 | OWNER POLICY | Is `bitcoin-tx` offline Bitcoin-limit behaviour accepted or should a chain-aware tool mode be defined? | D4H-002; `src/bitcoin-tx.cpp` uses global limit | Production tool completeness only | Stage 4/tool phase | Owner decides under D4H-002/016 | No | No |
| D4H1-007 | OWNER POLICY | What GUI unit name and label policy should be used? | D4H-004/005; `overviewpage.ui` has stale BTC labels | Production GUI only | Stage 5 | Owner decides in GUI phase | No | No |
| D4H1-008 | IMPLEMENTATION DETAIL | Should the Stage 1 provisional-profile guard test live in `monetary_tests.cpp` or `fairbit_tests.cpp`? | `monetary_tests.cpp` currently contains provisional schedule tests; `fairbit_tests.cpp` also checks provisional chain params | Duplicate guard risk | Stage 1 | Put the guard in `monetary_tests.cpp` as proposed; do not edit `fairbit_tests.cpp` in Stage 1 | No | No |

### 18.2 Risk register

| Risk | Description | Likelihood | Impact | Mitigation | Owner or stage |
|---|---|---:|---|---|---|
| Misinterpreted historical test count | Treating D.4H's 8 as missing tests or treating 10/10 as unverifiable | Resolved | Low | This report proves 10 = 8 auto + 2 fixture; Stage 1 report must show 18 cases after additions | D.4H.1 resolved |
| Missing test registration | Adding a test outside the suite or changing registration incorrectly | Low | High | Add only inside `BOOST_AUTO_TEST_SUITE(monetary_tests)`; verify `--list_content` and CTest count | Stage 1 |
| False-positive coverage claim | Claiming production coverage because `FairbitRules()` has production max but provisional subsidy | High if not careful | High | Every new test name and assertion must state production values; provisional tests remain labeled provisional | Stage 1 |
| Synthetic rules mistaken for production chain | A test-only `MonetaryRules` object is presented as proof of production chain wiring | Medium | High | Keep names explicit; report states synthetic scope; no production chain claim | Stage 1/2 |
| Bitcoin regression | Changing a default or global helper to make Fairbit tests pass | Low | Critical | Separate synthetic rules; explicit Bitcoin regression test; no source change allowed in Stage 1 | Stage 1 |
| Arithmetic overflow | A new test or implementation path overflows signed `CAmount` | Low | Critical | Use 500-input and 3 x max tests; pre-addition guards; verify `INT64_MAX/2` bound | Stage 1 |
| Incorrect subsidy boundaries | Off-by-one at height 0/1 or 1,050,000/1,050,001 | Medium | Critical | Independent integer vector in test; exact boundary heights; 34-era total and residual | Stage 1 |
| Incomplete consensus coverage | Unit tests pass but block-level validation path not exercised | Medium | High | Stage 2 adds `CheckBlock` and block-level checks; do not claim Stage 1 covers consensus | Stage 2 |
| Unavailable build targets | Kernel/GUI/IPC/fuzz tests cannot run in current build | High | Medium | Scope Stage 1 to available `test_bitcoin`; defer missing targets | Stage 1/2 |
| Accidental repository modification | Editing source or historical reports while adding tests | Low | High | Single allowed file; preservation checks before/after; stop on unexpected change | Stage 1 |

---

## 19. Final Readiness Assessment

| Area | Status | Explanation |
|---|---|---|
| Current monetary test inventory | **READY** | All 10 cases inventoried from source and verified in built binary. No missing or hidden cases. |
| Historical 10/10 reconciliation | **FULLY RECONCILED** | 8 `BOOST_AUTO_TEST_CASE` + 2 `BOOST_FIXTURE_TEST_CASE` = 10; D.3.1 names match current source exactly. |
| Subsidy schedule coverage | **NOT READY FOR PRODUCTION** | Provisional 500 FBT/210,000 schedule is well covered; approved production 100 FBT/1,050,000 schedule is not tested. |
| Monetary limit coverage | **PARTIALLY READY** | Production max and max+1 boundaries are well covered. Zero/one-satoshi and coinbase boundaries are missing. |
| Chain-specific behaviour coverage | **READY** | Synthetic Fairbit vs Bitcoin isolation is tested; context-free default behaviour is partly covered. |
| Arithmetic safety coverage | **READY WITH MINOR GAPS** | Overflow and pre-addition guards are tested; subtraction and one-satoshi lower bound have limited direct tests. |
| Bitcoin regression coverage | **READY** | Existing tests cover global `MAX_MONEY`, Bitcoin subsidy, and isolation; a dedicated regression guard is proposed for Stage 1. |
| Test registration readiness | **READY** | `monetary_tests.cpp` is registered at line 70; no CMake change is needed. Existing suite can run independently. |
| Stage 1 scope readiness | **READY FOR OWNER AUTHORIZATION** | Scope is narrow, test-only, one file, no production chain identity required, and exact acceptance criteria are defined. |
| Stage 2 preparation readiness | **CONDITIONALLY READY** | Stage 2 is correctly dependent on Gate G1. Block-connection fixture design needs clarification before Stage 2 authorization. |
| Overall authorization readiness | **READY FOR OWNER AUTHORIZATION (STAGE 1 ONLY)** | No blocker remains for requesting narrow Stage 1 test-only authorization. Stage 2 and production work remain unauthorized. |

### Recommendation

**A. Stage 1 test-only authorization can now be requested.**

Reasons:

1. The 10/10 discrepancy is fully reconciled; no tests are missing.
2. The existing suite is registered, executable in the current environment, and
   does not require production chain identity.
3. The missing production-value tests are small, well-defined, and fit entirely
   in `src/test/monetary_tests.cpp`.
4. No production source or build configuration change is needed for Stage 1.
5. Bitcoin regression and repository preservation can be checked with the same
   environment.

This report recommends requesting Stage 1 authorization. It does not grant it.
Stage 2 remains unauthorized until Stage 1 passes Gate G1 and the owner
explicitly authorizes Stage 2. Production identity, genesis, activation,
difficulty and launch remain separate owner decisions.

**Phase D.4H.1 status: OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED.**
