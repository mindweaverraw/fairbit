# FAIRBIT — Phase C Consensus Specification

**Status:** Design specification. FAIRBIT monetary policy Schedule 1 is now
**OWNER APPROVED** (2026-12-16); see `PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`.
All other FAIRBIT consensus choices in this document remain proposals awaiting
owner approval. No Bitcoin Core source file was modified. Phase C is research
and design only.

**Date:** 2026-12-16
**Baseline:** Bitcoin Core v32.1 at `f0de87f040621468b956f01f526a43a010310501`
**Branch:** `fairbit`

**Status labels used in Phase C documents:**

- **OWNER APPROVED** — explicitly approved by the owner; do not change silently.
- **Proposed** — a concrete design choice awaiting owner approval.
- **Recommended** — the author's preferred choice, still awaiting owner approval.
- **Unresolved** — no choice has been made.
- **Owner approval required** — must be explicitly approved before Phase D code.

## 1. Purpose and Scope

This specification defines the complete FAIRBIT version 1 consensus design at
the design level. It links to five supporting Phase C documents:

| Document | Content |
|---|---|
| `PHASE_C_MONETARY_POLICY_ANALYSIS.md` | Three issuance schedules, exact integer simulation, comparison, recommendation |
| `PHASE_C_ASERT_ANALYSIS.md` | ASERT formula, integer math, anchor strategy, test vectors |
| `PHASE_C_GENESIS_DESIGN.md` | Genesis block design proposal and zero-premine accounting |
| `PHASE_C_NETWORK_PARAMETERS.md` | Chain layout comparison and proposed network identity values |
| `PHASE_C_TEST_STRATEGY.md` | Test matrix, edge cases, independent verification requirements |
| `PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md` | Owner approval record for Schedule 1, 2026-12-16 |
| `PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md` | Read-only monetary code audit, MAX_MONEY/overflow findings, risk register |

Research scripts are in `fairbit-docs/research/`:
`monetary_simulation.py` and `asert_reference.py`.

## 2. Owner-Provided Requirements

These come from the Phase C assignment and are treated as requirements subject
to formal specification and approval:

| Item | Requirement | Status |
|---|---|---|
| Name / ticker | FAIRBIT / FBT | Owner-provided |
| Maximum supply | 210,000,000 FBT | OWNER APPROVED 2026-12-16 |
| Premine | Zero | OWNER APPROVED 2026-12-16 |
| Proof of work | SHA-256, ASIC-compatible | Owner-provided |
| Target block interval | 60 seconds | Owner-provided |
| Difficulty algorithm | ASERT | Owner-provided |
| ASERT half-life | 7,200 seconds (proposed) | Proposed |
| Coinbase maturity | 100 blocks | Owner-provided / proposed |
| Signatures | Conventional Bitcoin-compatible for version 1 | Owner-provided |
| Unit precision | `COIN = 100,000,000` atomic units per FBT | Proposed (matches Bitcoin Core `src/consensus/amount.h`) |

## 3. Monetary Policy Summary

Full analysis, simulation, independent verification, audit and approval record:
see `PHASE_C_MONETARY_POLICY_ANALYSIS.md`,
`PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`, and
`PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md`.

**OWNER APPROVED (2026-12-16): Schedule 1 — Halving-based issuance.**

The originally suggested 100 FBT initial reward with a 4.32% reduction every
43,200 blocks has a theoretical total of exactly 100,000,000 FBT, not
210,000,000 FBT. It was not approved. The two geometric schedules 2 and 3 were
historical Phase C alternatives and were not approved.

Approved parameters:

| Parameter | Approved value | Status |
|---|---|---|
| Initial block subsidy | 100 FBT = 10,000,000,000 satoshis | OWNER APPROVED |
| Halving interval | 1,050,000 eligible blocks | OWNER APPROVED |
| Target block interval | 60 seconds | OWNER APPROVED |
| Theoretical maximum supply | 210,000,000 FBT | OWNER APPROVED |
| Genesis reward | 0 FBT | OWNER APPROVED |
| Premine | None | OWNER APPROVED |
| Subsidy calculation | Integer-only; right shift by one bit per era | OWNER APPROVED |
| Rounding | Downward to whole satoshis | OWNER APPROVED |
| Residual rounding dust | Remains unissued | OWNER APPROVED |

Subsidy formula under the **RECOMMENDED** Interpretation A height convention
(**REQUIRES FURTHER OWNER APPROVAL**; see
`PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md` section 4):

- Genesis height 0 subsidy = 0.
- For height `h >= 1`, with `era = (h - 1) / 1,050,000` and integer division:
  `GetBlockSubsidy(h) = 100 * COIN >> era` when `era <= 33`, otherwise 0.
- No floating point. Right shift on integer `CAmount` only.
- Theoretical maximum is exactly `210,000,000 * COIN` (21,000,000,000,000,000
  satoshis). Actual maximum under integer truncation is
  `20,999,999,988,450,000` satoshis (`209,999,999.8845 FBT`). Residual
  unissued dust is `11,550,000` satoshis (`0.1155 FBT`). Total is below, never
  above, the cap.
- Heights 1 through 1,050,000 form era 0 (100 FBT each). Era 33 starts at
  34,650,001 (1 satoshi per block) and ends at 35,700,000. Height 35,700,001 and
  all later heights receive 0.
- Interpretation B (`era = h / 1,050,000`, genesis special-cased) gives only
  1,049,999 eligible blocks in era 0 and issues exactly 100 FBT less
  (`20,999,989,988,450,000` satoshis = `209,999,899.8845 FBT`). It is not
  recommended. The height convention requires explicit owner confirmation.
- Consensus enforcement: `ConnectBlock` keeps the upstream rule that coinbase
  output value must not exceed `nFees + GetBlockSubsidy(height, consensus)`.
  Since every height's subsidy is deterministic and the infinite sum of
  subsidies is at most `210,000,000 * COIN`, cumulative issuance cannot exceed
  the cap. No cumulative-supply state is needed for this rule.
- Fees are not new issuance; fees are inputs minus outputs and are redistributed
  only through the coinbase limit.
- `MAX_MONEY` (`src/consensus/amount.h` line 26) must change from Bitcoin's
  `21,000,000 * COIN` for FAIRBIT consensus to `210,000,000 * COIN`
  (`21,000,000,000,000,000`), which fits in `int64_t`. **RECOMMENDED, REQUIRES
  FURTHER OWNER APPROVAL.** The full overflow audit is in
  `PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md`.
- Correction recorded: an earlier Phase C draft described the new `MAX_MONEY`
  as about 0.44% of `INT64_MAX`; the correct value is about 0.23% (0.2277%).
  See `PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md`.

## 4. Proof of Work and ASERT Summary

Detailed specification and vectors: `PHASE_C_ASERT_ANALYSIS.md`.

- Header hash: double SHA-256 of the 80-byte block header (unchanged from
  upstream Bitcoin Core).
- Target spacing: 60 seconds (**Proposed**).
- Half-life: 7,200 seconds (**Proposed**).
- Algorithm family: `aserti3-2d`, using the published BCH specification as a
  research reference, independently re-implemented in
  `fairbit-docs/research/asert_reference.py` and checked against sampled
  official BCH vectors: 29/29 pass with truncating signed division; floor
  division fails 18/29, so the division rule must be specified exactly.
- Formula:
  `next_target = anchor_target * 2^((time_delta - 60 * (height_delta + 1)) / 7200)`
- Fixed-point: 16 fractional bits (`RADIX = 65536`), cubic approximation of
  `2^x` for `x in [0,1)`, integer arithmetic only.
- Anchor strategy (**Recommended**): anchor block = genesis (height 0);
  anchor target = genesis `nBits`; synthetic anchor parent timestamp =
  genesis `nTime - 60`; anchor height = 0. This is deterministic and avoids
  inventing a future anchor height or hardcoded anchor values before genesis
  exists. Actual constants are placeholders until genesis is generated.
- Target clamp: minimum valid target is 1 (compact `0x01010000`); maximum target
  is `powLimit` (proposed `0x00000000ffffffffffffffffffffffffffffffffffffffffffffffffffffffff`,
  compact `0x1d00ffff`, matching the upstream constant shape). Target above
  `powLimit` clamps to `powLimit` compact bits; computed target 0 clamps to
  target 1.
- No min-difficulty rule on mainnet. Test-network behavior is **Unresolved**
  (see ASERT document; BCH-style testnet reset is a candidate, not approved).
- No periodic retarget, no 2016-block interval, no BIP94 periodic-retarget
  timewarp rule (`enforce_BIP94 = false`). All difficulty enforcement is per
  block by ASERT.

**Owner approval required:** spacing, half-life, powLimit, anchor strategy,
division semantics, clamp behavior, test-network rule, and genesis target.

## 5. Genesis Summary

Full proposal: `PHASE_C_GENESIS_DESIGN.md`.

- Genesis reward: **OWNER APPROVED 0 FBT** (2026-12-16). A zero-value genesis
  coinbase gives zero premine and avoids an unspendable phantom balance. The
  subsidy height convention is RECOMMENDED as Interpretation A and requires
  owner confirmation.
- Genesis output script: **Proposed** unspendable zero-value `OP_RETURN`
  output, or another documented unspendable script approved by the owner.
- Genesis coinbase scriptSig: **Proposed** FAIRBIT-specific message; must not
  reuse Bitcoin's hardcoded message or Bitcoin's coinbase construction helper.
- Timestamp, message, output script, `nBits`, nonce, merkle root, and block hash
  are **not generated or finalized** in Phase C. No final genesis parameters
  are committed.
- Initial `nBits`: **Proposed** equal to `powLimit` (`0x1d00ffff`) as a simple
  bootstrapping choice; **Owner approval required**.
- Nonce search procedure and verification steps are specified in the genesis
  document. The final nonce and hash must be produced by a reproducible tool in
  Phase D and independently verified.

## 6. Block and Transaction Consensus Rules

Unless explicitly changed below, FAIRBIT version 1 reuses Bitcoin Core v32.1
consensus rules and constants (**Proposed**, subject to owner approval).

| Rule | Proposed v1 value | Upstream location | Status |
|---|---|---|---|
| Block weight limit | `MAX_BLOCK_WEIGHT = 4,000,000` | `src/consensus/consensus.h` | Proposed keep |
| Serialized block buffer limit | `MAX_BLOCK_SERIALIZED_SIZE = 4,000,000` | `src/consensus/consensus.h` | Proposed keep |
| Sigop cost limit | `MAX_BLOCK_SIGOPS_COST = 80,000` | `src/consensus/consensus.h` | Proposed keep |
| Minimum transaction weight | `MIN_TRANSACTION_WEIGHT = 240` | `src/consensus/consensus.h` | Proposed keep |
| Coinbase maturity | 100 blocks | `COINBASE_MATURITY` in `src/consensus/consensus.h` | Proposed keep (equals upstream) |
| Transaction output value bound | `0 <= value <= MAX_MONEY` | `src/consensus/tx_check.cpp` | Proposed with new `MAX_MONEY` |
| Coinbase amount bound | `coinbase_out <= fees + subsidy` | `src/validation.cpp` line 2608 | Proposed keep |
| Maximum block timestamp | `block time <= now + MAX_FUTURE_BLOCK_TIME (2h)` | `src/chain.h` line 29, `src/validation.cpp` line 4116 | Proposed keep |
| Minimum timestamp | block time > median time past of last 11 blocks | upstream header validation | Proposed keep |
| BIP34 (height in coinbase) | active for all post-genesis blocks (**Proposed height 1**) | `src/consensus/params.h` | Proposed; exact activation off-by-one to verify in Phase D |
| BIP65 (CLTV) | active from height 1 (**Proposed**) | `src/consensus/params.h` | Proposed |
| BIP66 (strict DER) | active from height 1 (**Proposed**) | `src/consensus/params.h` | Proposed |
| CSV (BIP68/112/113) | active from height 1 (**Proposed**) | `src/consensus/params.h` | Proposed |
| SegWit (BIP141/143/147) | active from height 1 (**Proposed**) | `src/consensus/params.h` | Proposed |
| Taproot (BIP341/342) | enforced for all post-genesis blocks (**Proposed**; v32.1 has no Taproot activation height field, so this is the current script-verify behavior and must be confirmed in Phase D) | script verification path | Proposed; verify in Phase D |
| Block version / deployments | Block header version 1 is valid; no active BIP9 deployments in v1; miners must not signal unsupported bits as required rules | `src/consensus/params.h` `vDeployments` | Unresolved detail; verify Phase D |
| Chainwork minimum | `nMinimumChainWork = 0` at launch | `src/kernel/chainparams.cpp` | Proposed (no invented bootstrap value) |
| Assume-valid | empty / null at launch; never copy Bitcoin values | `src/kernel/chainparams.cpp` | Proposed |
| AssumeUTXO | empty at launch | `src/kernel/chainparams.cpp` | Proposed |
| Chain tx data | zero/placeholder until real chain history exists | `src/kernel/chainparams.cpp` | Proposed |

### 6.1 Consensus vs Relay Policy vs Wallet

**Consensus rules** (changeable only by a chain-rule change approved by the
owner) include: block weight/sigop limits, subsidy schedule, `MAX_MONEY`,
coinbase maturity, ASERT difficulty, timestamp rules, script activation rules,
transaction validity (`CheckTransaction`), block merkle/UTXO checks, and the
proof-of-work check.

**Relay policy** (node-local, not consensus; can differ between nodes) includes:
minimum relay fee, dust threshold, standardness rules, mempool size and
ancestor/descendant limits, package relay rules, fee filter, peer ban rules, and
default RPC/mining template policy. FAIRBIT v1 should keep conservative Bitcoin
Core defaults unless the owner approves a change. These are not consensus and
do not affect block validity.

**Wallet behavior** (user-facing, not consensus) includes: address prefixes,
Bech32 HRP, extended key version bytes, coin selection, fee estimation, wallet
database format, wallet dump magic, and labels. Keys and signatures remain
Bitcoin-compatible secp256k1/ECDSA/Schnorr for v1, as required. Wallet files
should not be silently treated as Bitcoin Core wallets unless the owner
approves compatibility behavior.

**Owner approval required:** confirm the keep-upstream choices above, the
activation heights, and that relay/wallet defaults stay separate from consensus.

## 7. Maximum Money and Integer Overflow Safety

- `CAmount` is `int64_t` in `src/consensus/amount.h`.
- Recommended `MAX_MONEY = 210,000,000 * COIN = 21,000,000,000,000,000`
  satoshis. This is about 0.23% of `INT64_MAX` (9,223,372,036,854,775,807)
  (exact ratio about 0.2277%), so single values and single-step sums are safe
  under the invariant `MAX_MONEY <= INT64_MAX / 2`.
- Correction recorded: an earlier draft said 0.44%; the correct value is 0.23%.
- **Read-only audit complete:** `PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md`
  records the affected consensus and non-consensus paths, risk levels, and
  required future actions. Key sites include `GetBlockSubsidy()`
  (`src/validation.cpp` line 1833), the coinbase bound (line 2608), transaction
  and fee accumulation (`src/consensus/tx_check.cpp`, `src/consensus/tx_verify.cpp`),
  mining (`src/node/miner.cpp`), index accounting (`src/index/coinstatsindex.cpp`),
  fee rates (`src/policy/feerate.h`, `src/util/feefrac.h`), wallet aggregation,
  RPC amount conversion, amount compression, and upstream tests tied to the old
  `MAX_MONEY`.
- Changing `MAX_MONEY` alone is not sufficient. The FAIRBIT subsidy function
  and chain-parameter wiring must also be implemented in Phase D under owner
  approval. Every non-consensus multiplication-heavy path must be tested at the
  new bound.
- No consensus calculation may use floating point. Monetary subsidy and
  difficulty are integer-only. Non-consensus fee estimation may use existing
  upstream code, but must not change consensus results.

**Owner approval required:** exact `MAX_MONEY` value and acceptance of the
required implementation actions in the audit.

## 8. Network Architecture Summary

Full comparison and proposed values: `PHASE_C_NETWORK_PARAMETERS.md`.

**Recommended:** add FAIRBIT as a new `ChainType` while preserving upstream
Bitcoin chain definitions for shared tests and upstream history, and make
FAIRBIT the default production network for FAIRBIT binaries after owner
approval. Replacing Bitcoin's `main` parameters is not recommended because it
breaks upstream tests and makes maintenance harder. A fully separate fork
layout is an alternative if the owner wants no Bitcoin networks in the binary.

Proposed values (all **Proposed**, none final, never reuse Bitcoin production
values):

| Parameter | Proposed value |
|---|---|
| Chain type string | `fairbit` |
| P2P magic | `0x46 0x42 0x54 0x01` ("FBT\x01") |
| Default P2P port | 9377 |
| Default RPC port | 9376 |
| Data directory | `fairbit` |
| Config file | `fairbit.conf` |
| Binaries | `fairbitd`, `fairbit-cli`, `fairbit-tx`, `fairbit-util`, `fairbit-wallet`, `fairbit` |
| User agent | `/FAIRBIT:0.1.0/` (version string to be confirmed) |
| Base58 P2PKH prefix | `0xE5` (address text typically begins with `F`) |
| Base58 P2SH prefix | `0xB1` (address text typically begins with `B`) |
| Base58 WIF prefix | `0xE6` |
| Extended public key prefix | `0x04 0x46 0x42 0x54` |
| Extended private key prefix | `0x04 0x46 0x42 0x55` |
| Bech32 HRP | `fbt` |
| DNS seeds / fixed seeds | empty at launch; no fabricated operators or hosts |

## 9. Open Decisions Requiring Owner Approval

1. Monetary policy: Schedule 1, 100 FBT halving with 1,050,000 eligible blocks,
   zero genesis reward, no premine, and residual dust unissued are **OWNER
   APPROVED** (2026-12-16). The height convention (recommended Interpretation A)
   and the final `MAX_MONEY` value **still require owner approval**.
2. ASERT parameters (60 s spacing, 7,200 s half-life), `powLimit`, anchor
   strategy, exact division semantics, clamp behavior, and test-network rule.
3. Genesis reward 0 FBT is OWNER APPROVED; message, timestamp policy, output
   script, initial `nBits`, and final genesis generation/verification procedure
   still require owner approval.
4. Network architecture option and every proposed network identity value
   (magic, ports, datadir, config name, binaries, user agent, prefixes, HRP,
   seed strategy).
5. Activation rules for BIP34/65/66/CSV/SegWit/Taproot and block version /
   deployment policy.
6. Chainwork/assume-valid/assume-UTXO launch values.
7. Confirmation that relay policy and wallet defaults remain separate from
   consensus and keep upstream default behavior unless separately approved.

## 10. References

- Bitcoin Core v32.1 source locations cited above:
  `src/consensus/amount.h`, `src/consensus/consensus.h`,
  `src/consensus/params.h`, `src/validation.cpp`, `src/pow.cpp`,
  `src/kernel/chainparams.cpp`, `src/chainparamsbase.cpp`,
  `src/util/chaintype.h`, `src/util/chaintype.cpp`, `src/chain.h`.
- Bitcoin ABC ASERT specification (`doc/standards/asert.md`):
  <https://github.com/Bitcoin-ABC/bitcoin-abc/blob/master/doc/standards/asert.md>
- Bitcoin Cash ASERT upgrade specification:
  <https://upgradespecs.bitcoincashnode.org/2020-11-15-asert>
- BCHN ASERT reference Python validator (`validate_nbits_aserti3_2d.py`):
  <https://github.com/bitcoin-cash-node/bitcoin-cash-node/blob/master/contrib/testgen/validate_nbits_aserti3_2d.py>
- BCHN QA ASERT test vectors (directory):
  <https://gitlab.com/bitcoin-cash-node/bchn-sw/qa-assets/-/tree/master/test_vectors/aserti3-2d>
