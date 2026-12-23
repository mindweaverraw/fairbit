# FAIRBIT — Phase D.2 Monetary Verification

**Date:** 2026-12-17
**Branch:** `fairbit`
**Baseline HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Status:** Provisional FAIRBIT testnet/regtest monetary schedule implemented and
verified. Production mainnet parameters are not finalized.

## 1. Provisional FAIRBIT Monetary Schedule

Both FAIRBIT testnet and regtest chains select
`Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS` with:

- initial eligible-block subsidy: `500 * COIN` = `50,000,000,000` satoshis;
- halving interval: `210,000` blocks;
- maximum money: `210,000,000 * COIN` = `21,000,000,000,000,000` satoshis;
- genesis block reward: `0`.

Exact integer rule:

```text
subsidy(height) = 0                                  if height <= 0
era = (height - 1) / 210,000                         if height > 0
subsidy(height) = 0                                  if era >= 64
subsidy(height) = (500 * COIN) >> era                 otherwise
```

No floating point is used. Right shift is integer arithmetic.

## 2. Height Boundaries

| Height | Era | Subsidy (satoshis) | Subsidy (FBT) |
|---:|---:|---:|---:|
| 0 | n/a | 0 | 0 |
| 1 | 0 | 50,000,000,000 | 500 |
| 210,000 | 0 | 50,000,000,000 | 500 |
| 210,001 | 1 | 25,000,000,000 | 250 |
| 420,000 | 1 | 25,000,000,000 | 250 |
| 420,001 | 2 | 12,500,000,000 | 125 |
| 7,350,001 | 35 | 1 | 0.00000001 |
| 7,560,000 | 35 | 1 | 0.00000001 |
| 7,560,001 | 36 | 0 | 0 |
| 7,560,002 and later | >= 36 | 0 | 0 |

The complete 36-era subsidy array used by `fairbit_tests` is:

```text
500, 250, 125, 62.5, 31.25, 15.625, 7.8125, 3.90625,
1.953125, 0.9765625, 0.48828125, 0.244140625,
0.1220703125, 0.06103515625, 0.030517578125, 0.0152587890625,
0.00762939453125, 0.003814697265625, 0.0019073486328125,
0.00095367431640625, 0.000476837158203125,
0.0002384185791015625, 0.00011920928955078125,
0.000059604644775390625, 0.0000298023223876953125,
0.00001490116119384765625, 0.000007450580596923828125,
0.0000037252902984619140625,
0.00000186264514923095703125,
0.000000931322574615478515625,
0.0000004656612873077392578125,
0.00000023283064365386962890625,
0.000000116415321826934814453125,
0.0000000582076609134674072265625,
0.00000002910383045673370361328125,
0.000000014551915228366851806640625
```

The array is encoded as exact integer satoshis in `src/test/fairbit_tests.cpp`.

## 3. Supply Totals

- Issued across all 36 eras:
  `20,999,999,996,850,000` satoshis =
  `209,999,999.9685` FBT.
- Theoretical maximum:
  `21,000,000,000,000,000` satoshis =
  `210,000,000` FBT.
- Residual unissued dust:
  `3,150,000` satoshis =
  `0.0315` FBT.
- Total is below the chain maximum and fits `int64_t` safely.

The total is `sum(era_subsidy[i] * 210,000)` for eras `0..35`. The
`fairbit_tests` array is hardcoded independently from `MonetaryRules` and
checks both era endpoints, the first zero-subsidy block, and the total.

## 4. D.1 Monetary Audit and Fixes

The D.1 foundation was audited in this phase. Three defects were corrected:

1. **Accumulated output overflow risk** in `CheckTransaction()`:
   pre-addition checks now reject a value that would make the output sum
   exceed the active chain maximum before signed addition can overflow.
2. **Accumulated input overflow risk** in `Consensus::CheckTxInputs()`:
   pre-addition checks reject a coin value or accumulated input value outside
   the active chain range before addition.
3. **Invalid rule acceptance** in `MonetaryRules::IsValid()`:
   `initial_subsidy <= max_money` is now required in addition to positive
   interval, schedule, and non-negative value checks.

Tests in `fairbit_tests` exercise a 500-input transaction whose naive
post-addition check could overflow, verifying rejection with
`bad-txns-inputvalues-outofrange`. Output-side checks verify
`bad-txns-vout-toolarge` and
`bad-txns-txouttotal-toolarge` at the Fairbit maximum.

## 5. Consensus and Mining Consistency

- `GetBlockSubsidy()` reads the active chain's `MonetaryRules`; the same
  function is used by block connection, mining templates, `getblockstats`,
  and the coinstats index.
- Coinbase validation remains `coinbase_out <= fees + subsidy(height)`. Fees
  are existing coins, not new issuance.
- The Fairbit regtest functional test mines 102 blocks and verifies that the
  first coinbase output at height 1 is `500 FBT`.
- It then sends a wallet transaction, confirms it, and verifies the next
  coinbase output equals `500 FBT + fee` (computed independently from the
  wallet transaction fee).
- It submits a block at height 104 with a coinbase output of
  `500 FBT + 1 satoshi` and verifies `submitblock` rejects it with
  `bad-cb-amount`.

## 6. Bitcoin Preservation

- Global `MAX_MONEY` remains `21,000,000 * COIN`.
- Global `MoneyRange()` remains unchanged.
- Bitcoin monetary rules remain 50 BTC initial subsidy, 210,000-block halving
  interval, and 21,000,000 BTC maximum.
- `monetary_tests` still checks Bitcoin defaults and the 64-halving cutoff.
- `fairbit_tests` checks that the same transaction output above Bitcoin's
  maximum is rejected under Bitcoin rules and accepted under Fairbit rules,
  and that a Fairbit-maximum output is rejected under Bitcoin rules.
- No Bitcoin chain parameter value, genesis block, port, prefix, or consensus
  rule was changed.

## 7. Remaining Monetary Limitations

- The provisional 500 FBT schedule applies only to `fairbit-testnet` and
  `fairbit-regtest`. It is not an approved production mainnet schedule.
- Single-argument `AmountFromValue()` and `ParseMoney()` retain Bitcoin's
  21,000,000 limit for compatibility; chain-aware RPC callers pass the
  selected chain maximum.
- Wallet fee-configuration argument parsing still uses the Bitcoin-default
  compatibility path and needs a chain-aware audit before production.
- `bitcoin-tx` offline amount parsing remains Bitcoin-limited because it has
  no chain selection.
- The networking fee-filter cap remains a non-consensus Bitcoin `MAX_MONEY`
  constant; it does not limit valid Fairbit outputs.
- GUI and IPC were not built in this configuration; future IPC schema handling
  of the 210,000,000 FBT range requires a separate decision.
- Per-chain fee-rate arithmetic at the 210,000,000 FBT range has not received
  an exhaustive non-consensus audit.
