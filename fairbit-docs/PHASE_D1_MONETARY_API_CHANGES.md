# FAIRBIT — Phase D.1 Monetary API Changes

**Date:** 2026-12-17
**Branch:** `fairbit`
**Baseline HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Status:** Implemented for the approved Option A+B monetary foundation. No
production FAIRBIT chain identity was added.

This document records every changed monetary signature and its callers. Global
`MAX_MONEY = 21,000,000 * COIN` and global `MoneyRange()` remain unchanged in
`src/consensus/amount.h` as Bitcoin defaults and compatibility helpers.

## 1. New Monetary Rules Type

File: `src/consensus/monetary.h` (new)

```cpp
namespace Consensus {

enum class SubsidySchedule : uint8_t {
    BITCOIN_HALVING,
    FAIRBIT_ELIGIBLE_BLOCKS,
};

struct MonetaryRules {
    CAmount max_money{21'000'000 * COIN};
    CAmount initial_subsidy{50 * COIN};
    int halving_interval{210'000};
    SubsidySchedule schedule{SubsidySchedule::BITCOIN_HALVING};

    constexpr bool MoneyRange(CAmount value) const;
    constexpr bool IsValid() const;
    CAmount GetSubsidy(int height) const;
};

constexpr MonetaryRules BitcoinMonetaryRules();

}
```

Properties:

- Header-only and lightweight; depends only on `consensus/amount.h` and
  standard integer headers.
- Carries no network identity, genesis data, ports, seeds or address encoding.
- Bitcoin branch preserves `50 * COIN`, `height / interval`, and 64-halving
  cutoff for all valid non-negative heights.
- FAIRBIT branch implements approved Interpretation A: height 0 returns 0;
  `era = (height - 1) / interval` for height >= 1; `era >= 64` returns 0;
  integer right shift only.
- Guards interval <= 0, non-positive subsidy and negative heights before any
  division or shift.
- Compile-time assertions check the default rules are valid and that the
  Bitcoin default maximum still equals global `MAX_MONEY`.

## 2. Consensus Parameter Changes

File: `src/consensus/params.h`

Added fields to `Consensus::Params` with Bitcoin default member initializers:

```cpp
CAmount nMaxMoney{MAX_MONEY};
CAmount nInitialSubsidy{50 * COIN};
SubsidySchedule subsidy_schedule{SubsidySchedule::BITCOIN_HALVING};
```

Added:

```cpp
MonetaryRules Params::GetMonetaryRules() const;
```

`nSubsidyHalvingInterval` remains the single canonical interval field.
`GetMonetaryRules()` copies it into the value type.

## 3. Subsidy Function

File: `src/validation.cpp`

Signature unchanged:

```cpp
CAmount GetBlockSubsidy(int nHeight, const Consensus::Params& consensusParams);
```

New implementation:

```cpp
return consensusParams.GetMonetaryRules().GetSubsidy(nHeight);
```

All existing callers (mining, `ConnectBlock()`, `getblockstats`,
`coinstatsindex`, unit/bench/fuzz helpers) therefore use the selected chain's
monetary rules without signature changes.

## 4. Consensus Transaction Validation

### `CheckTransaction()`

Files: `src/consensus/tx_check.h`, `src/consensus/tx_check.cpp`

Old:

```cpp
bool CheckTransaction(const CTransaction& tx, TxValidationState& state);
```

New:

```cpp
bool CheckTransaction(const CTransaction& tx, TxValidationState& state,
                      const Consensus::MonetaryRules& money);
```

No two-argument production overload remains. Uses `money.max_money` for the
per-output upper bound and `money.MoneyRange()` for the accumulated output sum.
Check order and reject reasons are unchanged.

Callers updated:

- `src/validation.cpp`: `MemPoolAccept::PreChecks()` uses active chainstate
  rules; `CheckBlock()` derives rules from its existing `consensusParams`.
- `src/kernel/bitcoinkernel.cpp`: legacy entry point passes explicit
  `BitcoinMonetaryRules()`; new entry point passes supplied consensus params.
- Tests/fuzz: `src/test/transaction_tests.cpp`, `src/test/sighash_tests.cpp`,
  `src/test/fuzz/coins_view.cpp`, `src/test/fuzz/transaction.cpp`.

### `Consensus::CheckTxInputs()`

Files: `src/consensus/tx_verify.h`, `src/consensus/tx_verify.cpp`

Old:

```cpp
bool CheckTxInputs(const CTransaction& tx, TxValidationState& state,
                   const CCoinsViewCache& inputs, int nSpendHeight,
                   CAmount& txfee);
```

New:

```cpp
bool CheckTxInputs(const CTransaction& tx, TxValidationState& state,
                   const CCoinsViewCache& inputs, int nSpendHeight,
                   const Consensus::MonetaryRules& money, CAmount& txfee);
```

Uses `money.MoneyRange()` for input values, accumulated input value and fee,
and passes `money.max_money` to `CTransaction::GetValueOut()`.

Callers updated:

- `src/validation.cpp`: `MemPoolAccept::PreChecks()` and
  `Chainstate::ConnectBlock()`.
- `src/txmempool.cpp`: `CTxMemPool::check()`.
- Tests/fuzz: `src/test/transaction_tests.cpp`, `src/test/fuzz/coins_view.cpp`.

### `CTransaction::GetValueOut()`

Files: `src/primitives/transaction.h`, `src/primitives/transaction.cpp`

Old:

```cpp
CAmount GetValueOut() const;
```

New:

```cpp
CAmount GetValueOut(CAmount max_money) const;
```

No without-argument overload remains. Implementation rejects negative outputs,
single outputs above `max_money`, and sums that would exceed `max_money` using
a subtraction-based overflow-safe comparison before throwing the existing
`std::runtime_error("GetValueOut: value out of range")` message. No
`CChainParams` dependency was added to transaction primitives.

Callers updated:

- `src/consensus/tx_verify.cpp`
- `src/validation.cpp` (`ConnectBlock()` coinbase value, evaluated once)
- `src/wallet/receive.cpp` (`CachedTxGetAmounts()`)
- `src/wallet/rpc/transactions.cpp` (`gettransaction`)
- `src/qt/transactionrecord.cpp`, `src/qt/transactiondesc.cpp`
- Tests/fuzz: `src/test/transaction_tests.cpp`,
  `src/test/txospenderindex_tests.cpp`, `src/test/fuzz/transaction.cpp`

## 5. Validation and Mempool Plumbing

Files: `src/validation.cpp`, `src/txmempool.h`, `src/txmempool.cpp`

- `MemPoolAccept::PreChecks()` obtains rules from
  `m_active_chainstate.m_chainman.GetConsensus().GetMonetaryRules()`.
- `Chainstate::ConnectBlock()` obtains rules from the chain params, uses them
  for `CheckTxInputs()`, accumulated fees and coinbase `GetValueOut()`.
- `CheckBlock()` derives rules from `consensusParams`.
- `ChainstateManager::PopulateAndValidateSnapshot()` uses selected chain rules
  for loaded UTXO coin values.
- `CTxMemPool::check()` signature changed to:

```cpp
void check(const CCoinsViewCache& active_coins_tip, int64_t spendheight,
           const Consensus::MonetaryRules& money) const;
```

Both callers in `src/validation.cpp` pass the selected chain's rules.

## 6. Kernel API

Files: `src/kernel/bitcoinkernel.h`, `src/kernel/bitcoinkernel.cpp`,
`src/kernel/bitcoinkernel_wrapper.h`

Additive C API:

```c
int btck_transaction_check_with_consensus_params(
    const btck_Transaction* tx,
    const btck_ConsensusParams* consensus_params,
    btck_TxValidationState* validation_state);
```

- Existing `btck_transaction_check()` remains ABI-compatible and is documented
  as a Bitcoin-default compatibility entry point; it now passes explicit
  `Consensus::BitcoinMonetaryRules()`.
- New C++ wrapper overload:

```cpp
bool CheckTransaction(const Transaction& tx,
                      const ConsensusParamsView& consensus_params,
                      TxValidationState& state);
```

- `btck_block_check()` already receives consensus parameters and uses the
  chain-aware `CheckBlock()`.

## 7. Non-Consensus Consumer Changes

### Chain interface and wallet

- `src/interfaces/chain.h`: added
  `virtual Consensus::MonetaryRules getMonetaryRules() = 0;`.
- `src/node/interfaces.cpp`: `ChainImpl` returns
  `chainman().GetConsensus().GetMonetaryRules()`.
- `src/wallet/receive.cpp`: credit, debit-change and fee paths use wallet chain
  rules; `GetValueOut()` receives wallet chain maximum.
- `src/wallet/wallet.cpp`: `CWallet::GetDebit()` uses chain rules.
- `src/wallet/rpc/transactions.cpp`: `gettransaction` passes wallet chain
  maximum to `GetValueOut()`.

### Sentinels decoupled from consensus maximum

- `src/script/sign.cpp`: context-free WITNESS_V0 signing checks only
  non-negative amount (consensus limits stay at validation boundaries); missing
  amount sentinel changed from `MAX_MONEY` to
  `std::numeric_limits<CAmount>::max()`.
- `src/bitcoin-tx.cpp`, `src/rpc/rawtransaction_util.cpp`: unknown signing
  amount sentinel changed to `std::numeric_limits<CAmount>::max()`.
- `src/wallet/coinselection.cpp`: waste and selection-amount sentinels changed
  to `std::numeric_limits<CAmount>::max()`.
- `src/wallet/spend.h`, `src/wallet/spend.cpp`: coin-filter max and
  min-sum sentinels changed to `std::numeric_limits<CAmount>::max()`.
- `src/node/mining_types.h`, `src/node/miner.cpp`: disabled fee-threshold
  sentinel changed to `std::numeric_limits<CAmount>::max()`.
- `src/rpc/blockchain.cpp`: `getblockstats` min-fee sentinels changed to
  `std::numeric_limits<CAmount>::max()`; fee range check uses chain rules.

### RPC, PSBT, amount parsing, tools

- `src/rpc/util.h/.cpp`:

```cpp
CAmount AmountFromValue(const UniValue& value, int decimals = 8);
CAmount AmountFromValue(const UniValue& value, CAmount max_money,
                        int decimals = 8);
```

The single-argument form is the documented Bitcoin-default compatibility form.
Chain-aware RPC callers pass the selected chain maximum:
`src/rpc/mempool.cpp`, `src/rpc/rawtransaction_util.cpp`,
`src/wallet/rpc/coins.cpp`, `src/wallet/rpc/spend.cpp`.

- `src/node/psbt.h/.cpp`: `AnalyzePSBT()` now requires
  `const Consensus::MonetaryRules& money`. Callers updated in
  `src/rpc/rawtransaction.cpp`, `src/qt/psbtoperationsdialog.cpp`,
  `src/test/fuzz/psbt.cpp`.
- `src/rpc/rawtransaction.cpp`: `decodepsbt` uses selected chain rules.
- `src/util/moneystr.h/.cpp`: added
  `ParseMoney(const std::string&, CAmount max_money)`; single-argument form
  remains Bitcoin-default compatibility.
- `src/core_io.cpp`: display-only fee sanity check changed from Bitcoin
  `MoneyRange(fee)` to non-negative representational check; no consensus limit
  is available in this helper.
- `src/compressor.h`: documented precondition updated to selected chain
  maximum; no wire or algorithm change.
- `src/qt/bitcoinunits.cpp`: display maximum uses selected chain rules (GUI not
  built in this configuration).

## 8. Global Uses Left Intentionally

| Location | Use | Reason / classification |
|---|---|---|
| `src/consensus/amount.h` | `MAX_MONEY`, global `MoneyRange()` | Unchanged Bitcoin default and compatibility helpers required by authorization |
| `src/consensus/params.h` | Default initializers | Bitcoin defaults; FAIRBIT chains must set fields explicitly |
| `src/bitcoin-tx.cpp` local amount parser | Global `MoneyRange` | Offline tool has no chain selection; Bitcoin-default behavior documented |
| `src/rpc/util.cpp` single-argument overload | `MAX_MONEY` | Legacy/test/offline compatibility overload; chain-aware RPC callers pass explicit max |
| `src/util/moneystr.cpp` single-argument overload | `MAX_MONEY` | Legacy/startup compatibility overload; chain-aware overload available |
| `src/net_processing.cpp` fee filter cap | `MAX_MONEY` / `MoneyRange` | Non-consensus fee-rate protocol cap; not a valid coin amount; no collision with FAIRBIT payments |
| `src/ipc/test/ipc_tests.cpp` | `static_assert` | IPC disabled in current build; global value unchanged; future IPC scope needed |
| `src/wallet/test/fuzz/*` | `MAX_MONEY` fuzz ranges | Existing Bitcoin-default fuzz coverage; no FAIRBIT fuzz target yet |

No FAIRBIT consensus path calls global `MAX_MONEY` or global `MoneyRange()`
under the new implementation.

## 9. Explicitly Unchanged

- No changes to `ChainType`, `CreateChainParams()`, `CreateBaseChainParams()`,
  `select params` or kernel chain-type selection.
- No production genesis, network magic, ports, address prefixes, seeds, BIP44
  coin type or default-chain changes.
- No global `MAX_MONEY` value change.
- No Bitcoin chain parameter values changed.
- No ASERT, difficulty, activation, serialization, proof-of-work or wallet
  format changes.
