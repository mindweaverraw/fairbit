# Phase D.3.2 — Remaining Blockers

## 1. Test Expectation Fix in monetary_tests.cpp
- **File:** `src/test/monetary_tests.cpp`, case `fairbit_monetary_parsing_and_compression_boundaries`
- **Issue 1:** `BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("0.00001"), FAIRBIT_MAX_MONEY), UniValue)` 
  - 0.00001 FBT = 1,000 satoshis/kvB is valid (below 1 BTC/kvB threshold), no exception should be thrown
  - **Fix needed:** Change to `BOOST_CHECK_NO_THROW(ParseFeeRate(ValueFromString("0.00001"), FAIRBIT_MAX_MONEY))` or remove
- **Issue 2:** `AmountFromValue(ValueFromString("0.0000000012345678901"), FAIRBIT_MAX_MONEY)` 
  - Exception thrown (JSONRPCError from ParseFixedPoint), but not of type `UniValue` as test expects
  - **Fix needed:** Adjust test to catch correct exception type or use different assertion

## 2. IPC Build/Test Blocked
- **Repo configuration:** `ENABLE_IPC=OFF`
- **No capnp binary** available in WSL environment
- `src/ipc/capnp/mining.capnp` schema updated but cannot compile
- `src/ipc/test/ipc_tests.cpp` tests updated but cannot run
- **Status:** Documented as blocked; requires capnp binary or repo config change
- **Impact:** Does not affect normal Fairbit monetary integration operation

## 3. Wallet Functional Workflow Blocked
- Requires isolated Fairbit regtest datadir
- Requires `build/bin/bitcoind` or `build/bin/test_bitcoin` with regtest mode
- Not executed in this phase due to environment limitations
- To be completed in subsequent phase

## 4. Mining RPC Functional Workflow Blocked
- Requires isolated Fairbit regtest node
- Requires `getblocktemplate` and block submission RPC workflow
- Not executed in this phase due to environment limitations
- To be completed in subsequent phase

## 5. Full CTest Suite Not Run
- Focused on monetary integration verification (D.3A–D.3G)
- Full configured CTest suite would include: GUI, fuzz, kernel, IPC (all blocked/skipped)
- Partial CTest results captured: `test_bitcoin` unit tests only

## 6. No Production Mainnet Claim
- Fairbit remains regtest/testnet only
- No mainnet deployment or public testnet readiness claimed
- All testing performed on isolated regtest/testnet configurations

## 7. Git History Preservation
- No commits, pushes, stashes, or rebases performed
- All D.1, D.2, and D.3 prior work preserved in working tree
- `git diff --check` passes (no whitespace errors)
- Branch: `fairbit`, HEAD: `f0ab1465925dae3a0bac3953e0a67793571cd4d0`