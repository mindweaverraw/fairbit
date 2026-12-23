# Phase D.3.3 - Monetary Parser Root-Cause Analysis

## AmountFromValue Precision Issue

### Test Input: 0.0000000012345678901

**Code flow:**


**Exception type:** JSONRPCError("Invalid amount"), NOT UniValue

**Why test originally failed:**
- Test expected: BOOST_CHECK_THROW(..., UniValue)
- Actual: Function throws JSONRPCError, not UniValue
- The function behavior is correct: valid amounts below max_money are accepted,
  even with extra decimal digits that get truncated

## ParseFeeRate Valid Fee Rate Issue

### Test Input: 0.00001

**Code flow:**


**Result:** Valid fee rate (1000 sat/kV < 1 BTC/kV = COIN), no exception thrown

**Why test originally failed:**
- Test expected: BOOST_CHECK_THROW(..., UniValue) - exception expected
- Actual: 0.00001 FBT = 1,000 sat/kV is a valid fee rate below the 1 BTC/kV threshold
- The test expectation was incorrect; 0.00001 FBT is valid

### Bitcoin Compatibility Preserved
- Single-argument ParseMoney("21000000.00000000") -> MAX_MONEY
- Single-argument AmountFromValue -> uses MAX_MONEY
- Single-argument ParseFeeRate -> uses MAX_MONEY
- No changes to global MAX_MONEY or MoneyRange()
- Integer right-shift halving schedule preserved
- 210,000,000 FBT maximum supply preserved
- 500 FBT initial subsidy preserved
