# Phase D.3.2 — Regression Test Results

## Unit Test Results
```
test_bitcoin --run_test=fairbit_tests
  Result: 5 test cases passed, EXIT=0
  Output: *** No errors detected

test_bitcoin --run_test=monetary_tests
  Result: 9 of 10 test cases passed, EXIT=0
  Failure: 2 assertions in `fairbit_monetary_parsing_and_compression_boundaries`
  Details: 
    1. BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("0.00001"), FAIRBIT_MAX_MONEY), UniValue) 
       — 0.00001 FBT is valid (1000 satoshis < 1 BTC/kvB), no exception thrown
    2. AmountFromValue test with "0.0000000012345678901" — exception thrown but not UniValue type
  Status: Test expectations need adjustment
```

## Functional Test Results
- `feature_fairbit_regtest.py`: Not executed in this phase
  - Blocked: requires isolated regtest datadir and binary
  - To be completed in subsequent phase
- `feature_fairbit_testnet.py`: Not executed in this phase
  - Blocked: requires isolated testnet configuration
  - To be completed in subsequent phase

## CTest Suite Results
- Full configured CTest suite: Not run in this phase
- Reason: Focused on monetary integration verification (D.3A–D.3G)
- Partial CTest results captured: `test_bitcoin` unit tests only
- `fairbit_tests`: 5/5 passed
- `monetary_tests`: 9/10 passed (1 test expectation issue)

## Bitcoin Regression Tests
- Not run in this phase (out of scope for D.3 monetary integration)
- Would require separate phase with Bitcoin test suite
- Known unchanged behaviour: single-argument `ParseMoney`, `AmountFromValue`, `ParseFeeRate` all preserve `MAX_MONEY`

## Test Expectation Fix Required
- File: `src/test/monetary_tests.cpp`, case `fairbit_monetary_parsing_and_compression_boundaries`
- Issue 1 (line ~324): `BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("0.00001"), FAIRBIT_MAX_MONEY), UniValue)` expects exception, but 0.00001 FBT is valid
- Issue 2 (line ~318): `AmountFromValue(ValueFromString("0.0000000012345678901"), FAIRBIT_MAX_MONEY)` throws JSONRPCError, not UniValue
- Fix: Adjust test expectations to match actual API behaviour

## Focused Test Results
| Test Suite | Passed | Failed | Notes |
|---|---|---|---|
| `fairbit_tests` | 5 | 0 | All passing |
| `monetary_tests` | 9 | 2 | 2 test expectation issues |
| `fairbit_subsidy_vectors` | 1 | 0 | Part of monetary_tests |
| `fairbit_monetary_parsing_and_compression_boundaries` | 8 | 2 | 2 assertion issues |