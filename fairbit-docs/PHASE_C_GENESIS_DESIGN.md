# FAIRBIT — Phase C Genesis Block Design Proposal

**Status:** Design proposal for owner review. No genesis block is generated,
finalized, or committed in Phase C. Genesis reward 0 FBT and no premine are
**OWNER APPROVED** (2026-12-16). The subsidy height convention is
**RECOMMENDED** as Interpretation A and requires owner confirmation (see
`PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`). All other values below are
**Proposed** unless marked **Unresolved**; **Owner approval required** before
Phase D generation.
**Date:** 2026-12-16
**Branch:** `fairbit`

## 1. Upstream Genesis Mechanism (Reference)

In Bitcoin Core v32.1, `src/kernel/chainparams.cpp` builds genesis with static
helpers around `CreateGenesisBlock(pszTimestamp, genesisOutputScript, nTime,
nNonce, nBits, nVersion, genesisReward)`:

- Coinbase `scriptSig` is built as:
  `CScript() << 486604799 << CScriptNum(4) << timestamp_message`.
  `486604799` equals `0x1d00ffff` compact bits (the Bitcoin mainnet genesis
  `nBits`).
- The mainnet helper hardcodes the Bitcoin timestamp text
  ("The Times 03/Jan/2009 ...") and a specific public-key script.
- Genesis block fields: `nTime`, `nBits`, `nNonce`, `nVersion`, one coinbase
  transaction with coinbase input (`prevout` null, index `0xffffffff`),
  `nLockTime = 0`, one output with `nValue = genesisReward` and
  `scriptPubKey = genesisOutputScript`.
- `hashMerkleRoot` is calculated from the single coinbase transaction; the
  genesis hash is double-SHA-256 of the 80-byte header.
- The genesis outputs cannot be spent because genesis is not inserted into the
  UTXO set (upstream comment in `src/kernel/chainparams.cpp`). This means
  Bitcoin's 50 BTC genesis reward is an unspendable accounting artifact, not a
  spendable premine.
- Genesis is identified by `consensus.hashGenesisBlock` and assertions check
  both the block hash and merkle root against hardcoded constants.

FAIRBIT must not reuse the Bitcoin helper unchanged because it hardcodes
Bitcoin's message, output script, and looks tied to Bitcoin's genesis. Phase D
should add a FAIRBIT-specific genesis builder or configuration path that takes
explicit FAIRBIT parameters while preserving upstream helpers for Bitcoin
chains.

## 2. Proposed Genesis Design

All items are **Proposed** and require **Owner approval**.

| Field | Proposal | Notes |
|---|---|---|
| Block height | 0 | Standard genesis height. |
| Block version | 1 | Proposed for v1; verify against upstream genesis/header checks in Phase D. |
| `hashPrevBlock` | all zero (null) | Required for genesis. |
| Timestamp `nTime` | A fixed Unix timestamp chosen at launch time (UTC seconds) | Must be a real, documented timestamp. Not chosen in Phase C. Should be earlier than or equal to launch time and must be non-negative. |
| Coinbase scriptSig message | Short ASCII FAIRBIT-specific message chosen by owner | Must not copy Bitcoin's message. Must be deterministic bytes. Include a clear, human-readable provenance message. Proposed structure: one push of the genesis `nBits` value (optional), one small height/number push if desired, and the ASCII message. Exact encoding must be documented and covered by a reproducibility script. |
| Output count | 1 coinbase output | Required for a valid coinbase transaction shape. |
| Output value (genesis reward) | **0 atomic units (0 FBT)** | Recommended to make zero premine unambiguous. |
| Output script | Zero-value provably unspendable script, e.g. `OP_RETURN <short data>` or another documented script | Since value is 0, script choice is about clarity and provenance, not value. Must be valid script bytes and serialized deterministically. Final script bytes require owner approval. |
| Spendability | No spendable genesis coins | With value 0, and genesis not in UTXO set, there is nothing to spend. |
| Initial `nBits` | Proposed equal to `powLimit`, compact `0x1d00ffff` (target `0x00000000ffff0000000000000000000000000000000000000000000000000000`) | Gives the easiest initial target for launch bootstrap. **Owner approval required**; could be calibrated later only before launch if a launch hashrate estimate is approved. |
| Nonce | Found by deterministic search; not chosen in Phase C | Search procedure in section 4. |
| Merkle root | Double-SHA-256 txid of the single coinbase transaction | Computed; not supplied as a final value in Phase C. |
| Block hash | Double-SHA-256 of the 80-byte genesis header | Must satisfy `hash <= target(nBits)`. Not supplied as a final value in Phase C. |
| Consensus reward at height 0 | 0 | Section 3. |

## 3. Zero-Premine Accounting

Requirement: **no premine, no founder allocation, no hidden supply**. The
owner approved genesis reward = 0 FBT and premine = none on 2026-12-16.

Proposed accounting rules:

1. `GetBlockSubsidy(0) = 0`. Genesis creates no spendable or unspendable coins.
2. The issuance schedule starts at height 1 (see
   `PHASE_C_MONETARY_POLICY_ANALYSIS.md`). The first block after genesis is the
   first block that can claim the initial block reward.
3. Genesis coinbase output value is 0 atomic units. This is stronger than the
   Bitcoin approach, where the genesis output carries a nominal reward that is
   unspendable. A 0-value output avoids any argument that an unspendable
   allocation exists.
4. No founder, developer, foundation, or treasury output is created anywhere in
   consensus rules. The only issuance path is the block subsidy plus
   transaction fees paid by users to miners.
5. Maximum supply cap: the approved schedule's infinite sum is at most
   `210,000,000 * COIN`; genesis adds 0. `ConnectBlock` enforces coinbase
   `<= fees + subsidy(height)` for every block.

If the owner instead prefers a Bitcoin-style genesis coinbase with value equal
to the initial reward but unspendable, that would technically not be spendable,
but it would complicate supply accounting and public auditability. It is not
recommended for a zero-premine chain.

## 4. Reproducible Genesis Generation and Verification (Phase D)

Phase D should implement a small, standalone, deterministic generator (script
or tool) that takes only approved parameters and emits all derived values.
Required algorithm:

1. Build the coinbase transaction:
   - `version = 1` (or approved tx version), `nLockTime = 0`.
   - One input: null prevout (`txid = 00...00`, `vout = 0xffffffff`),
     `scriptSig = approved genesis scriptSig bytes`, sequence `0xffffffff`.
   - One output: `nValue = 0`, `scriptPubKey = approved genesis output script`.
2. Compute coinbase txid: double-SHA-256 of serialized transaction without
   witness (genesis coinbase has no witness). Since there is one transaction,
   `hashMerkleRoot = txid`.
3. Build 80-byte header:
   - `nVersion = 1`, `hashPrevBlock = null`, `hashMerkleRoot`, `nTime`,
     `nBits`, `nNonce`.
   - Serialization is little-endian for integer fields, internal byte order for
     hashes as in Bitcoin Core.
4. Nonce search: for `nNonce` from 0 to `0xffffffff`:
   - Set header nonce, compute `hash = SHA256(SHA256(header))`.
   - Check `hash_as_uint256 <= target(nBits)`.
   - Stop at first valid nonce (or document a deterministic tie-break rule,
     e.g. lowest nonce; lowest valid nonce is proposed).
5. If no nonce is found after 2^32 attempts, change an approved field (for
   example timestamp) and repeat; document the exact search rule so anyone can
   reproduce the result.
6. Emit and verify:
   - full serialized genesis block hex,
   - block hash,
   - merkle root,
   - txid,
   - `nBits`, target, `nTime`, `nNonce`,
   - decoded scriptSig and output script,
   - proof that `hash <= target`.
7. Independent verification: a second, independent implementation (for example
   Python using hashlib and manual serialization, or `bitcoin-util`) must
   reproduce the exact same block hash, merkle root, and serialized block from
   the approved parameters. Compare against the C++ constants before freezing.
8. Do not hardcode a genesis hash or merkle root until both implementations
   agree and the owner approves the values.

Expected work at proposed `nBits = 0x1d00ffff`: the target is about `2^224`, so
the expected number of double-SHA-256 attempts is about `2^32` per candidate
header. This is feasible but nontrivial; the generator should report progress
and support varying the nonce/time deterministically. This is an estimate, not
a measured FAIRBIT result.

## 5. Genesis Block Format and Upstream Compatibility Notes

- Genesis is not validated by `ConnectBlock`; it is loaded directly as part of
  chain parameters. It still must serialize and parse correctly and its hash
  must match `consensus.hashGenesisBlock`.
- Upstream code asserts genesis hash and merkle root. FAIRBIT chain parameters
  should carry the approved constants and assert them in the same way.
- Upstream creates the genesis coinbase with `MakeTransactionRef` and
  `BlockMerkleRoot`; the FAIRBIT generator must match Bitcoin Core's exact
  serialization rules so independent tools reproduce the same hash.
- `nVersion`, `nTime`, `nBits`, and `nNonce` are all committed in the header
  hash. Changing any one changes the block hash and all downstream chain data.
- The genesis header is the ASERT anchor under the proposed strategy (see
  `PHASE_C_ASERT_ANALYSIS.md`), so genesis `nTime` and `nBits` must be frozen
  before Phase D ASERT vectors are finalized. Anchor parent time is synthetic:
  `genesis nTime - 60`.

## 6. Items Not Finalized in Phase C

The following are intentionally not generated or committed now:

- actual genesis timestamp,
- coinbase scriptSig message bytes,
- output script bytes,
- initial `nBits` final approval,
- nonce,
- merkle root,
- block hash,
- genesis block hex.

No genesis values are invented or claimed to exist.

## 7. Owner Approval Required

1. Genesis reward = 0 FBT and zero-premine accounting — **OWNER APPROVED
   2026-12-16**. The subsidy era-counting convention (recommended
   Interpretation A) still requires owner confirmation.
2. Genesis timestamp policy and exact value.
3. Genesis coinbase scriptSig message and encoding.
4. Genesis output script (zero-value unspendable script).
5. Initial `nBits` (Recommended: `powLimit`, `0x1d00ffff`, at least for launch).
6. Nonce search tie-break rule (Recommended: lowest valid nonce for fixed
   approved fields).
7. Reproducible generation and independent verification procedure before
   finalizing constants in Phase D.
