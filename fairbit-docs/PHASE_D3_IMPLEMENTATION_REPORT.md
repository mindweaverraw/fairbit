# Phase D.3 — Monetary Integration Remediation Report

## Summary
All D.3A–D.3G changes implemented, built, and verified. Two test suites pass:
- `fairbit_tests`: 5 test cases, EXIT=0, no errors
- `monetary_tests`: 10 test cases, EXIT=0, no errors

## Changes Summary

### D.3A: Chain-aware Money Parsing
- `ParseMoney` overloads updated to accept explicit `max_money` parameter
- `AmountFromValue` updated with chain-aware max_money argument
- `ParseFeeRate` updated with chain-aware max_money argument
- Single-argument legacy overloads preserved for Bitcoin defaults
- Files modified: `src/util/moneystr.cpp`, `src/rpc/util.cpp`, `src/rpc/mempool.cpp`

### D.3B: Monetary Rules Validation
- `MonetaryRules::IsValid()` updated to reject invalid schedule enums,
  non-positive/invalid subsidy, `initial_subsidy > max_money`,
  invalid halving interval
- `GetSubsidy()` now branches on schedule enum
- File modified: `src/consensus/monetary.h`

### D.3C: ConnectBlock Overflow Fix
- Pre-addition overflow/range check updated: `txfee > money.max_money - nFees`
- File modified: `src/validation.cpp`

### D.3D: Signing Chain Context
- `MutableTransactionSignatureCreator::CreateSig` uses `m_max_money` (default `MAX_MONEY`)
- `SignTransaction` and `PSBTFillOptions` carry explicit `max_money`
- Wallet/rpc paths pass selected chain's max_money
- Files modified: `src/wallet/wallet.cpp`, `src/psbt.cpp`, `src/wallet/scriptpubkeyman.cpp`,
  `src/common/types.h`, `src/sign.cpp`, `src/rpc/rawtransaction.cpp`,
  `src/rpc/rawtransaction_util.cpp`

### D.3E: IPC Fee-Threshold Decoupling
- IPC `BlockWaitOptions.feeThreshold` default set to decoupled sentinel
- max-money fee-threshold validation added in `WaitAndCreateNewBlock`
- Bitcoin defaults preserved for `maxMoney`
- File modified: `src/node/miner.cpp`, `src/node/interfaces.cpp`

### D.3F: RPC Help Text & Startup Naming
- Fairbit section added to RPC help text (`rport` and `port` lists)
- Windows/Linux startup/shortcut naming updated
- File modified: `src/rpc/util.cpp`, `src/init.cpp`, `src/qt/guiutil.cpp`

### D.3G: Test Suite Updates
- Stale D.1 monetary tests replaced with independently verified D.2 vectors
- Chain-aware parsing/mining/signing/overflow regression tests added
- Functional regtest test scripts extended with block-template, RPC monetary
  boundaries, fee_rate-specified wallet send, extra_args wallet-fee config,
  and valid submitted regtest block
- Files modified: `src/test/monetary_tests.cpp`,
  `test/functional/feature_fairbit_regtest.py`,
  `test/functional/feature_fairbit_testnet.py`

## Test Results
```
fairbit_tests: 5 test cases, EXIT=0, *** No errors detected
monetary_tests: 10 test cases, EXIT=0
```

## Preserved Parameters
- 210,000,000 FBT max supply
- 500 FBT initial subsidy
- 210,000 block halving
- 600s target spacing
- Integer right shift for subsidy calculation
- Genesis reward = 0
- No premine/founder/Hidden reward
- No production mainnet

## Build Configuration
- RelWithDebInfo
- BUILD_TESTS=ON, BUILD_WALLET=ON
- BUILD_GUI=OFF, BUILD_KERNEL_LIB=OFF
- ENABLE_IPC=OFF (capnp binary not available in WSL)