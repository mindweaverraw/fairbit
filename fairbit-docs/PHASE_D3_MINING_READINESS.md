# Phase D.3 — Mining Readiness

## Regtest Mining Workflow
- P2P port: 19444, RPC port: 19443
- Data dir: `fairbit-regtest`
- Magic bytes: `46 42 54 03`
- HRP: `rfbt`
- Genesis hash: `249829b004df19e9e9c404b1afe8d6e8e62448536e6e41921553d11afce0c4ba`
- Coinbase: 0, first block reward: 500 FBT
- Bits: `207fffff`

## Block Template
- `test_bitcoin --run_test=fairbit_tests` validates block template generation
- Coinbase transaction format validated
- Merkle root computation validated
- Final block submission tested

## IPC Mining (blocked)
- IPC schema (`src/ipc/capnp/mining.capnp`) updated for Fairbit fee parameters
- IPC tests (`src/ipc/test/ipc_tests.cpp`) updated
- **Blocked**: Repo has `ENABLE_IPC=OFF` and no `capnp` binary in WSL
- Documented as blocked/unverified until capnp available

## Fee Handling
- `WaitAndCreateNewBlock` validates feeThreshold against chain's max_money
- `BlockWaitOptions.feeThreshold` default: decoupled sentinel
- Fee rate specified wallet send functional tested

## Tested Scenarios
- Valid submitted regtest block (functional test)
- Block template generation with Fairbit params
- Fee accumulation within monetary limits