# FAIRBIT — Phase D.2 Network Parameters

**Date:** 2026-12-17
**Branch:** `fairbit`
**Baseline HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Status:** Provisional, isolated FAIRBIT testnet and regtest identities implemented.
No production FAIRBIT mainnet identity is implemented or launched.

## 1. Chain Selection

| Item | FAIRBIT testnet | FAIRBIT regtest |
|---|---|---|
| `ChainType` | `FAIRBIT_TESTNET` | `FAIRBIT_REGTEST` |
| Chain string | `fairbit-testnet` | `fairbit-regtest` |
| Config section | `[fairbit-testnet]` | `[fairbit-regtest]` |
| Data directory | `fairbit-testnet` | `fairbit-regtest` |
| P2P default port | `19377` | `19444` |
| RPC default port | `19376` | `19443` |
| P2P message magic | `46 42 54 02` | `46 42 54 03` |
| Default chain | No | No |

The magic bytes are provisional: ASCII `FBT` followed by a version byte
(`0x02` for testnet, `0x03` for regtest). Bitcoin mainnet, testnet, signet,
testnet4, and regtest identities and defaults are unchanged.

## 2. Genesis Blocks

| Item | FAIRBIT testnet | FAIRBIT regtest |
|---|---|---|
| Version | 1 | 1 |
| Timestamp | `1767225600` (2026-01-01 00:00:00 UTC) | `1767225660` (2026-01-01 00:01:00 UTC) |
| Bits | `0x1e01ffff` | `0x207fffff` |
| Nonce | `253876` | `0` |
| Coinbase value | 0 satoshis | 0 satoshis |
| Coinbase scriptSig message | `Fairbit testnet genesis 2026-01-01` | `Fairbit regtest genesis 2026-01-01` |
| OP_RETURN message | `Fairbit testnet genesis: no premine` | `Fairbit regtest genesis: no premine` |
| Transaction ID / merkle root | `f836d1031998d283142ac9c896a60ead516f7ca198a8ea1d1512a005d4074372` | `bf6b804baa36a285ebc0e1f00b9538ba17b27b98dd1d2817f14efd8d1f9fc609` |
| Block hash | `00000130f4f65445640202435c1544e48d76d804fcf426b30c43a5b3743ec383` | `249829b004df19e9e9c404b1afe8d6e8e62448536e6e41921553d11afce0c4ba` |

Both genesis blocks have one coinbase input and one zero-value OP_RETURN
output. Neither genesis block creates spendable coins or a premine. Chain
parameter constructors assert the genesis hash and merkle root.

The testnet proof-of-work limit was lowered during verification from
`0000ffff...` to `000001ffff...` so that
`UintToArith256(powLimit) < targ_max` holds for the 14-day retarget timespan.
The genesis block was regenerated for the revised target; `pow_tests` passes.

## 3. Monetary Parameters

Both provisional FAIRBIT chains set explicit monetary fields:

| Parameter | Value |
|---|---:|
| Initial eligible-block subsidy | `500 FBT` = `50,000,000,000` satoshis |
| Halving interval | `210,000` blocks |
| Maximum money | `210,000,000 FBT` = `21,000,000,000,000,000` satoshis |
| Subsidy schedule | `FAIRBIT_ELIGIBLE_BLOCKS` |
| Genesis subsidy | `0` |
| Height formula | `era = (height - 1) / 210,000` for `height > 0` |

`MonetaryRules::IsValid()` and the chain constructors assert validity.
Bitcoin remains at 50 BTC initial subsidy, 210,000-block halving interval,
and 21,000,000 BTC maximum.

## 4. Proof-of-Work and Difficulty Parameters

| Parameter | FAIRBIT testnet | FAIRBIT regtest |
|---|---|---|
| `powLimit` | `000001ffff000000000000000000000000000000000000000000000000000000` | `7fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff` |
| Target timespan | 14 days (`1,209,600` s) | 1 day (`86,400` s) |
| Target spacing | 600 s | 600 s |
| Retarget interval | 2016 blocks | 144 blocks |
| Allow min-difficulty blocks | true | true |
| No retargeting | false | true |
| Mockable chain | false | true |
| Default consistency checks | false | true |
| BIP94 enforcement | false | regtest option (`enforce_bip94`) |

FAIRBIT testnet uses Bitcoin-style retargeting in this provisional phase.
ASERT is not implemented. FAIRBIT regtest keeps a constant target.

## 5. Activation Heights and Deployments

| Rule | FAIRBIT testnet | FAIRBIT regtest |
|---|---:|---:|
| BIP34 | 1 | 1 |
| BIP65 | 1 | 1 |
| BIP66 | 1 | 1 |
| CSV | 1 | 1 |
| Segwit | 1 | 0 |
| `DEPLOYMENT_TESTDUMMY` start | `NEVER_ACTIVE` | 0 |
| `DEPLOYMENT_TESTDUMMY` period | 2016 | 144 |
| `DEPLOYMENT_TESTDUMMY` threshold | 1512 | 108 |

`MinBIP9WarningHeight` is 0 on both chains. No production mainnet activation
schedule is defined.

## 6. Address, WIF, and Extended-Key Prefixes

| Parameter | FAIRBIT testnet | FAIRBIT regtest |
|---|---:|---:|
| P2PKH Base58 version | `90` (`0x5a`) | `91` (`0x5b`) |
| P2SH Base58 version | `124` (`0x7c`) | `125` (`0x7d`) |
| WIF secret-key version | `155` (`0x9b`) | `156` (`0x9c`) |
| Extended public key prefix | `04 46 42 56` | `04 46 42 58` |
| Extended private key prefix | `04 46 42 57` | `04 46 42 59` |
| Bech32 HRP | `tfbt` | `rfbt` |

Tests confirm that FAIRBIT addresses and WIF keys differ from Bitcoin
encodings and that Bitcoin addresses are rejected on both FAIRBIT chains.
No BIP44 coin type was assigned in this phase.

## 7. Seeds, Snapshots, and Chainwork

Both chains have:

- empty DNS seed list,
- empty fixed-seed list,
- empty `nMinimumChainWork`,
- empty `defaultAssumeValid`,
- no assumed UTXO snapshot entries,
- zeroed `chainTxData` time/count (regtest rate `0.001`).

No public bootstrap node or DNS seed was invented.

## 8. Implementation Locations

- `src/util/chaintype.h/.cpp`: chain-type enum values and strings.
- `src/common/args.cpp`: recognized chain config sections.
- `src/chainparams.cpp`: `CreateChainParams()` Fairbit cases.
- `src/chainparamsbase.cpp/.h`: data directories and RPC ports.
- `src/kernel/chainparams.h/.cpp`: `FairbitTestNetParams`,
  `FairbitRegTestParams`, genesis creation, magic mapping.
- `src/kernel/bitcoinkernel.h/.cpp` and wrapper: kernel chain-type values
  and creation mapping.
- `src/init.cpp`, `src/rpc/net.cpp`, `src/bitcoin-cli.cpp`, Qt chain switches:
  chain handling.
- `test/functional/test_framework/util.py`: test-framework chain support for
  `fairbit-testnet` and `fairbit-regtest`.
- `src/test/fairbit_tests.cpp`: chain identity, monetary, limit, and address
  tests.
