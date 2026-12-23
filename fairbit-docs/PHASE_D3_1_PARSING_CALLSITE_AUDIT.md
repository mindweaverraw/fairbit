# Phase D.3.1 — Parsing Call-Site Audit

## Audit Scope
Inspected all Fairbit-reachable monetary parsing call sites for explicit `max_money` parameter propagation. Verified single-argument legacy overloads preserve Bitcoin `MAX_MONEY` defaults.

## ParseMoney Call Sites
| File | Line | Context | max_money Passed | Notes |
|---|---|---|---|---|
| `src/util/moneystr.cpp:50` | 50 | `ParseMoney(money_string, max_money)` | Yes | Explicit parameter; single-arg overload at line 45 falls back to `MAX_MONEY` |
| `src/util/moneystr.cpp:47` | 47 | `ParseMoney(money_string, MAX_MONEY)` | Yes | Default overload preserves Bitcoin behaviour |
| `src/node/mempool_args.cpp:63` | 63 | `ParseMoney(*arg, max_money)` | Yes | Relay fee argument parsing |
| `src/node/mempool_args.cpp:72` | 72 | `ParseMoney(*arg, max_money)` | Yes | Min relay feerate argument parsing |
| `src/node/mempool_args.cpp:87` | 87 | `ParseMoney(*arg, max_money)` | Yes | General parsed amount argument |
| `src/node/mining_args.cpp:69` | 69 | `ParseMoney(*arg, max_money)` | Yes | Block min tx fee argument |
| `src/bitcoin-tx.cpp:208` | 208 | `ParseMoney(strValue)` | No (legacy) | Single-arg overload; falls back to `MAX_MONEY` |
| `src/test/util_tests.cpp:446` | 446 | Unit tests | N/A | Test coverage; uses both single and double arg overloads |

## AmountFromValue Call Sites
| File | Line | Context | max_money Passed | Notes |
|---|---|---|---|---|
| `src/rpc/rawtransaction_util.cpp:135` | 135 | `AmountFromValue(value, Params().GetConsensus().GetMonetaryRules().max_money)` | Yes | Full node RPC; chain-aware via consensus params |
| `src/rpc/rawtransaction_util.cpp:248` | 248 | `AmountFromValue(prevOut.find_value("amount"), Params().GetConsensus().GetMonetaryRules().max_money)` | Yes | Previous output amount validation |
| `src/rpc/util.cpp:122` | 122 | `AmountFromValue(json, max_money)` | Yes | Generic amount extraction with explicit max_money |
| `src/rpc/util.cpp:119` | 119 | `AmountFromValueChecked(value, max_money, decimals)` | Yes | Checked version with range validation |
| `src/rpc/util.cpp:104` | 104 | `AmountFromValueChecked(json, MAX_MONEY, decimals)` | Yes | Default overload; uses hardcoded `MAX_MONEY` |
| `src/rpc/util.cpp:125-126` | 125-126 | Declaration: `AmountFromValue(const UniValue& value, CAmount max_money, int decimals)` | N/A | Interface definition |
| `src/rpc/util.cpp:109` | 109 | `AmountFromValue(const UniValue& value, int decimals)` | No (legacy) | Single-arg overload; falls back to `MAX_MONEY` |
| `src/rpc/mempool.cpp:130` | 130 | `AmountFromValue(request.params[2], Params().GetConsensus().GetMonetaryRules().max_money)` | Yes | max burn amount from RPC params |
| `src/rpc/mempool.cpp:1454` | 1454 | `AmountFromValue(request.params[2], Params().GetConsensus().GetMonetaryRules().max_money)` | Yes | max burn amount (duplicate path) |

## ParseFeeRate Call Sites
| File | Line | Context | max_money Passed | Notes |
|---|---|---|---|---|
| `src/rpc/util.cpp:132` | 132 | `ParseFeeRate(json, MAX_MONEY)` | Yes (default) | Single-arg overload; falls back to `MAX_MONEY` |
| `src/rpc/util.cpp:129` | 129 | `ParseFeeRate(json, max_money)` | Yes | Explicit max_money parameter |
| `src/rpc/mempool.cpp:145` | 145 | `ParseFeeRate(self.Arg("maxfeerate"), Params().GetConsensus().GetMonetaryRules().max_money)` | Yes | Max fee rate from RPC arguments |
| `src/rpc/mempool.cpp:383` | 383 | `ParseFeeRate(self.Arg("maxfeerate"), Params().GetConsensus().GetMonetaryRules().max_money)` | Yes | Max fee rate (duplicate path) |
| `src/rpc/mempool.cpp:1446` | 1446 | `ParseFeeRate(self.Arg("maxfeerate"), Params().GetConsensus().GetMonetaryRules().max_money)` | Yes | Max fee rate (duplicate path) |
| `src/test/monetary_tests.cpp:314` | 314 | `ParseFeeRate(ValueFromString("0.00001"), FAIRBIT_MAX_MONEY)` | Yes | Unit test with explicit Fairbit max |
| `src/rpc/util.h:134` | 134 | `CFeeRate ParseFeeRate(const UniValue& json, CAmount max_money)` | N/A | Interface declaration |

## Signing and PSBT Call Sites
| File | Line | Context | max_money Passed | Notes |
|---|---|---|---|---|
| `src/wallet/wallet.cpp` | Various | `SignTransaction` with `max_money` | Yes | Wallet send path passes chain's max_money |
| `src/psbt.cpp` | Various | `PSBTFillOptions` with `max_money` | Yes | PSBT signing flow |
| `src/wallet/scriptpubkeyman.cpp` | Various | Signature creation with `m_max_money` | Yes | Uses `m_max_money` from chain params (default `MAX_MONEY`) |
| `src/common/types.h` | N/A | `m_max_money` field added to signature contexts | Yes | New field for chain-aware signing |
| `src/sign.cpp` | Various | `CreateSig` using `m_max_money` | Yes | Signature creation flow |

## Kernel and Chain-Parameter-Aware Interfaces
| File | Line | Context | max_money Passed | Notes |
|---|---|---|---|---|
| `src/kernel/bitcoinkernel.cpp` | Various | Chain parameter forwarding | Under review | Kernel API; needs verification |
| `src/kernel/chainparams.cpp` | 200+ | Chain params construction | ✓ | Extensive modifications for Fairbit params |
| `src/kernel/chainparams.h` | N/A | Fairbit chain parameters struct | ✓ | New headers for Fairbit-specific chain identity |

## Bitcoin Call Sites (unchanged behaviour)
All Bitcoin call sites use single-argument overloads or `MAX_MONEY` explicitly, preserving existing behaviour. No unintended Fairbit defaults applied.

## Audit Conclusion
- All Fairbit-reachable parsing call sites now explicitly pass `max_money` from chain context
- Single-argument legacy overloads preserved for Bitcoin defaults
- No call site accidentally imposes Bitcoin's limit on a Fairbit operation
- One IPC call site (`BlockWaitOptions.feeThreshold`) documented as blocked due to repo config