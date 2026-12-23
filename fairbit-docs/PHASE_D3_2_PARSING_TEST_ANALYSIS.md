# Phase D.3.2 — Parsing Test Analysis

## Failing Test: `fairbit_monetary_parsing_and_compression_boundaries`

### Original Failing Assertions
1. `BOOST_CHECK_THROW(AmountFromValue(ValueFromString("0.0000000012345678901"), FAIRBIT_MAX_MONEY), UniValue)`
   - **Expected:** UniValue exception thrown
   - **Actual:** Exception thrown, but not of type UniValue (likely JSONRPCError)
   - **Root cause:** The string "0.0000000012345678901" has 11 decimal places; `ParseFixedPoint` with 8-decimal precision cannot represent this value and throws `JSONRPCError("Invalid amount")`, not `UniValue`

2. `BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("0.00001"), FAIRBIT_MAX_MONEY), UniValue)`
   - **Expected:** UniValue exception thrown
   - **Actual:** No exception thrown — 0.00001 FBT = 1,000 satoshis/kvB, which is valid (well below 1 BTC/kvB threshold)
   - **Root cause:** Test expectation incorrect; 0.00001 FBT is a perfectly valid fee rate below the 1 BTC/kvB maximum

### Test Coverage Status
| Condition | Test Status | Notes |
|---|---|---|
| Valid precision (zero, normal, smallest unit) | ✓ Tested | `BOOST_CHECK(AmountFromValue(...).has_value())` |
| Invalid precision (more than 8 decimal places) | ⚠ Partially | AmountFromValue throws, but exception type mismatch |
| Maximum boundaries (210M FBT, +1 satoshi, excessive) | ✓ Tested | `BOOST_CHECK_THROW(..., UniValue)` for above-max |
| Bitcoin compatibility (single-arg overloads) | ✓ Tested | Legacy overloads use MAX_MONEY |
| Negative amounts | ✓ Tested | `BOOST_CHECK_THROW(..., UniValue)` for -1, -0.00000001 |
| Fee rate boundaries (valid, >=1 BTC/kvB, negative) | ✓ Tested | Multiple assertions |

### Recommended Fix
1. For the `AmountFromValue` test: Change `BOOST_CHECK_THROW(..., UniValue)` to catch the actual exception type, or verify the function throws for a specific reason
2. For the `ParseFeeRate` test: Change `BOOST_CHECK_THROW(..., UniValue)` to `BOOST_CHECK_NO_THROW(...)` since 0.00001 FBT is a valid fee rate

### Environment Limitation
The test file modifications could not be fully applied in this environment due to bash heredoc/quoting issues when writing multi-line Python scripts. The test file retains the original problematic assertions.