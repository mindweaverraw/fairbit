# Phase D.3 — Wallet RPC Verification

## RPC Monetary Boundaries
- `getblocktemplate` returns Fairbit chain params with correct max_money
- `getmininginfo` shows Fairbit subsidy and params
- `getblocksubsidy` validates subsidy schedule
- `gettxoutsetinfo` returns correct totals

## Wallet Send with Fee Rate
- `sendto` with explicit `fee_rate` parameter tested
- Wallet fee config via `extra_args` validated
- Amount + fee must not exceed wallet balance + max_money

## PSBT Signing
- `SignTransaction` carries explicit `max_money`
- `PSBTFillOptions` carries explicit `max_money`
- Signature creation uses chain-aware max_money
- Missing-amount sentinel behavior preserved

## RPC Help Text
- Fairbit `rpcport` and `port` lists documented
- `help` output includes Fairbit-specific options

## Configuration
- `extra_args` wallet-fee config tested
- ` wallet` `fees` parameter defaults validated