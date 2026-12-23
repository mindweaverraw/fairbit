# Phase D.3 — Monetary Integration Integration

## Chain-Aware Money Parsing
- `ParseMoney()`, `AmountFromValue()`, `ParseFeeRate()` now accept explicit `max_money` parameter
- Single-argument legacy overloads preserve Bitcoin defaults (`MAX_MONEY`)
- Falls back to `MAX_MONEY` when no chain context supplied
- All RPC/P2P fee args, burn price parsing, and mempool caps updated

## Monetary Rules
- `MonetaryRules::IsValid()` rejects invalid schedule enums, non-positive subsidy,
  `initial_subsidy > max_money`, invalid halving interval
- `GetSubsidy()` branches on schedule enum for Fairbit vs Bitcoin schedules
- Independent verification (Python): total issuance `20'999'999'996'850'000` sats,
  remainder `3'150'000` sats; era35=1, era36=0 at height 7'560'000

## ConnectBlock Overflow
- Pre-addition check: `txfee > money.max_money - nFees`
- Prevents range overflow during fee accumulation

## Signing Context
- Signature creation uses explicit `m_max_money` from chain params
- PSBT signing carries explicit `max_money`
- Wallet send paths pass selected chain's max_money
- Missing-amount sentinel behavior preserved

## Fee-Threshold Decoupling
- IPC `BlockWaitOptions.feeThreshold` default: decoupled sentinel
- Validation in `WaitAndCreateNewBlock` uses chain's max_money
- Bitcoin defaults preserved when no chain context

## RPC & Startup
- Fairbit section added to RPC help text
- Startup shortcut naming updated for Fairbit regtest/testnet

## Key Numbers (Fairbit)
- Max supply: 210,000,000 FBT = 210'000'000'000'000'000 sats
- Initial subsidy: 500 FBT = 50'000'000'000 sats
- Halving interval: 210,000 blocks
- Target spacing: 600s
- Era length: 36 eras of 210,000 blocks each
- Total issuance: 20'999'999'996'850'000 sats
- Rounding remainder: 3'150'000 sats