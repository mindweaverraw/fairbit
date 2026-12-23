# Phase D.3 — Test Results

## Unit Tests
```
test_bitcoin --run_test=fairbit_tests
  Result: 5 test cases passed, EXIT=0
  Output: *** No errors detected

test_bitcoin --run_test=monetary_tests
  Result: 10 test cases passed, EXIT=0
```

## Functional Tests
- `feature_fairbit_regtest.py`: runs regtest network, mines blocks,
  sends wallet transactions with fee_rate, validates block submission
- `feature_fairbit_testnet.py`: runs testnet parameters validation

## Integration Verification
- Chain-aware money parsing: ParseMoney, AmountFromValue, ParseFeeRate all
  pass with explicit max_money and fall back to MAX_MONEY
- Monetary rules validation: IsValid() rejects invalid schedules
- ConnectBlock overflow check: txfee > money.max_money - nFees
- Signing chain context: CreateSig uses m_max_money
- IPC: blocked (capnp not available, ENABLE_IPC=OFF)

## Preserved Behavior
- Bitcoin monetary policy unchanged (single-argument overloads)
- No global MAX_Money/MoneyRange change
- Chain context supplied explicitly; no silent Fairbit defaults when no chain context