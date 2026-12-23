# FAIRBIT — Phase C Test Strategy and Verification Matrix

**Status:** Test specification for owner review. Schedule 1 monetary policy is
**OWNER APPROVED** (2026-12-16); the recommended Interpretation A height
convention and final `MAX_MONEY` still **require further owner approval**. No
C++ FAIRBIT consensus test is implemented or run in Phase C. **Owner approval
required** before Phase D implementation.
**Date:** 2026-12-16
**Branch:** `fairbit`

**Phase C mathematics checks actually run (Python 3.12.3, integer-only):**

- `fairbit-docs/research/monetary_simulation.py`: complete Schedule 1 era table
  and boundary assertions passed; schedules 2 and 3 retained only as rejected
  historical alternatives; all below the cap.
- `fairbit-docs/research/monetary_verification.py`: independent closed-form,
  era-table, full height-by-height lifecycle (35,700,000 heights), high-height,
  and boundary checks passed for both height interpretations; emitted
  `fairbit-docs/research/monetary_vectors.json` (74 boundary subsidy vectors,
  34 era rows).
- `fairbit-docs/research/asert_reference.py`: BCH sampled official vectors
  29/29 pass with truncating division; floor division fails 18/29; FAIRBIT
  parameter vectors generated and neutral-timing invariants pass 9/9.
- These are research-script checks, not C++ consensus tests. No FAIRBIT
  consensus code exists yet.

## 1. Test Matrix

Status legend: `P` = Proposed test (Phase D); `C` = checked in Phase C
research script.

| Consensus rule / component | Unit tests | Functional tests | Vectors | Boundary tests | Invalid-input tests | Reorg tests |
|---|---|---|---|---|---|---|
| Max supply schedule (Schedule 1, OWNER APPROVED) | `GetBlockSubsidy` per era, height 0, start heights (C) | Mine through era boundary; verify coinbase amounts; supply accumulation check | Exact integer table from simulation and `monetary_vectors.json` (C) | Height 0, 1, interval-1, interval, interval+1, last era, first zero era (C) | Coinbase 1 satoshi over `fees+subsidy` rejected | Reorg across era boundary keeps subsidy by height |
| Height convention (Interpretation A recommended; owner confirmation required) | Test height 1,050,000 = 100 FBT and 1,050,001 = 50 FBT (C) | Mine height 1,050,001 transition | Interpretation A and B comparison vectors (C) | 1,049,999 vs 1,050,000 vs 1,050,001 (C) | Wrong-era subsidy rejected | Reorg across boundary does not change height-based rule |
| `MAX_MONEY` | MoneyRange tests at old 21M and new 210M bounds | Create/accept outputs above 21M FBT; reject above MAX_MONEY | `MAX_MONEY` value and arithmetic | `MAX_MONEY`, `MAX_MONEY+1`, negative, sum overflow attempt | Output > MAX_MONEY, sum overflow attempts | Reorg preserves money-range checks |
| Coinbase maturity | Spend at depth 99/100 | Mine and spend coinbase at maturity boundary | Depth table | 99 vs 100 blocks | Spend before maturity rejected | Reorg reducing depth makes spend invalid |
| Genesis block | Genesis hash/merkle/target/serialization equality | Node starts from genesis; peer handshake | Independent reproducibility check | Single coinbase; 0-value output | Wrong hash/merkle/target/nonce rejected | Alternative genesis rejected |
| ASERT difficulty | Exact function vectors; cubic polynomial; bit conversions; overflow; min/max clamps | Difficulty changes on fast/slow blocks; template `nBits` matches validation | BCH 29/29 (C); FAIRBIT parameter table (C, needs cross-check) | Neutral timing, ±half-life, zero/negative time delta, anchors at min/mid/max, overflow | Wrong `nBits` rejected; target > powLimit rejected; overflow wraparound rejected | Competing branches with different timestamps/difficulty |
| ASERT division semantics | Explicit negative-numerator truncation tests | Blocks ahead of schedule accepted only with exact `nBits` | Run5-style vectors distinguishing trunc vs floor (C) | Numerator not divisible by half-life | Any floor-vs-trunc divergence rejected | — |
| ASERT anchor strategy | Genesis anchor, synthetic parent time; anchor constants verification | Chain from genesis to height 1 and onward | Anchor bits/time placeholders replaced after genesis | Height 1, height 2, large height | Missing/wrong anchor data rejected | Reorg to chain starting at genesis anchor |
| Timestamp rules | MTP check; future-time check | Reject timestamps <= MTP; reject > now+2h | MTP examples | 11-block MTP edge; exactly 2h; +2h+1s | Bad MTP/future timestamp rejected | Reorg with different timestamps |
| Testnet min-difficulty rule (if approved) | Reset threshold equality/inequality | Testnet reset blocks | Threshold vectors | Parent time + threshold vs +1 | Wrong reset bits rejected | Reorg around reset block |
| BIP34/65/66/CSV/SegWit/Taproot activation | Activation height checks; script flag tests | Blocks violating each rule rejected from activation height | Upstream standard vectors plus FAIRBIT heights | Height 1; pre/post activation if any | Invalid scripts/versions rejected | Reorg across activation boundary |
| Block/tx limits | Weight 4,000,000 and sigop 80,000 boundary tests | Block at limit accepted; over limit rejected | Upstream limit tests | Exactly 4,000,000 weight; +1 | Oversize/over-sigop rejected | Reorg with max-size blocks |
| Block version / deployments | Version 1 accepted; unsupported version rules | Miner template version accepted | Header version vectors | Version 1; unknown bits | Invalid version rejected per rule | — |
| Network identity | Magic/port/prefix/HRP unit tests | Two FAIRBIT nodes connect; FAIRBIT rejects Bitcoin magic | Magic byte equality/inequality; Base58/Bech32 vectors | Collision check against known networks | Wrong magic rejected; wrong address version rejected | — |
| Chainwork / assume-valid | Chainwork sum per block; no assumed-valid bypass | Headers sync validation | Chainwork calculations | Equal-work tie behavior | Invalid PoW rejected | Reorg deeper chain wins by chainwork |
| Wallet/key encoding | Address/P2PKH/P2SH/Bech32/WIF/ext-key round trips | Send/receive on FAIRBIT chain | Deterministic wallet vectors | Prefix edges, HRP length rules | Wrong-network address rejected | — |
| Relay policy vs consensus | N/A | Policy changes do not change block validity | N/A | Dust/min relay fee | Non-standard tx can still be mined if consensus-valid | Reorg with policy-different transactions |

## 2. Monetary Test Specification (Schedule 1, OWNER APPROVED)

All monetary expectations are exact integer satoshis. No tolerance-based
floating-point comparison is allowed. Unless the owner selects Interpretation
B, the expected heights below are for the **RECOMMENDED Interpretation A**
(genesis height 0 zero reward; era = `(height - 1) / 1,050,000` for height >= 1).

### A. Basic subsidy tests

1. Genesis height 0 subsidy equals 0 satoshis.
2. First eligible height 1 receives 100 FBT = 10,000,000,000 satoshis.
3. Subsidy remains constant within each era (test start, middle, end blocks).
4. First halving: height 1,050,001 receives 50 FBT = 5,000,000,000 satoshis.
5. Second halving: height 2,100,001 receives 25 FBT = 2,500,000,000 satoshis.
6. Every later era equals the preceding era right-shifted by one bit;
   era 3 = 1,250,000,000; era 4 = 625,000,000 satoshis; continue through
   era 33 = 1 satoshi.
7. Subsidy eventually reaches 0 permanently at era 34 (first zero height
   35,700,001 under Interpretation A).

### B. Boundary tests

Required boundary heights (for Interpretation A):

| Height | Expected subsidy (satoshis) | Expected subsidy (FBT) | Note |
|---:|---:|---:|---|
| 0 | 0 | 0.00000000 | Genesis; zero reward |
| 1 | 10,000,000,000 | 100.00000000 | First eligible block |
| 2 | 10,000,000,000 | 100.00000000 | Era 0 |
| 1,049,999 | 10,000,000,000 | 100.00000000 | Last block before boundary |
| 1,050,000 | 10,000,000,000 | 100.00000000 | Last block of era 0 |
| 1,050,001 | 5,000,000,000 | 50.00000000 | First block of era 1 |
| 2,099,999 | 5,000,000,000 | 50.00000000 | Era 1 |
| 2,100,000 | 5,000,000,000 | 50.00000000 | Last block of era 1 |
| 2,100,001 | 2,500,000,000 | 25.00000000 | First block of era 2 |
| 34,650,001 | 1 | 0.00000001 | First block of era 33 |
| 35,700,000 | 1 | 0.00000001 | Final nonzero subsidy block |
| 35,700,001 | 0 | 0.00000000 | First zero-subsidy block |
| 35,700,002 | 0 | 0.00000000 | Zero remains zero |

Also test every later halving boundary for all eras 0..33 (start and end of
every era) and very large heights such as `2,147,483,647` (int32 max),
`2,147,483,648`, `4,294,967,296`, and `INT64_MAX`. All must return 0 without
overflow, negative value, undefined shift, or subsidy resurrection.

If the owner selects Interpretation B instead, preserve the original test
comparison and adjust expectations: height 1,050,000 becomes 50 FBT, era 0
ends at 1,049,999, final nonzero height is 35,699,999, first zero height is
35,700,000, and total issuance is 20,999,989,988,450,000 satoshis.

### C. Monetary validation tests

1. Exact maximum allowed output: `MAX_MONEY = 21,000,000,000,000,000` satoshis
   (210,000,000 FBT) is accepted by `MoneyRange` and transaction checks.
2. `MAX_MONEY + 1` satoshi is rejected (`bad-txns-vout-toolarge` or RPC
   out-of-range error).
3. Negative amount is rejected (`bad-txns-vout-negative`).
4. Zero-value output is valid when present in an output list; test zero
   genesis/OP_RETURN output separately.
5. Valid transaction fee: `fee = nValueIn - value_out`, with `nValueIn` and
   `value_out` both in range, is accepted and is not counted as issuance.
6. Excessive coinbase reward: coinbase value `fees + subsidy + 1` satoshi is
   rejected with `bad-cb-amount`.
7. Subsidy plus fees: coinbase at exactly `fees + subsidy` is accepted; below
   it is accepted and leaves unclaimed subsidy unminted; above it is rejected.
8. Incorrect subsidy: a block claiming the next era's subsidy at the last block
   of the current era, or claiming the current era's subsidy at the first
   block of the next era, is rejected.
9. Integer overflow attempts: multiple outputs each near `MAX_MONEY` whose sum
   exceeds `MAX_MONEY` are rejected by `CheckTransaction`; input sums and
   accumulated fees use `MoneyRange` and must not overflow. Test values near
   `INT64_MAX` and `MAX_MONEY * 2`.
10. Invalid cumulative monetary amount: transaction input value below output
    value (`bad-txns-in-belowout`); accumulated block fee outside `MoneyRange`
    (`bad-txns-accumulated-fee-outofrange`); output total outside `MoneyRange`
    (`bad-txns-txouttotal-toolarge`).
11. Test subsidy + huge fees near `MAX_MONEY`: sum fits in int64 and coinbase
    output still obeys `MoneyRange`; no wraparound.
12. Test wallet/RPC parse and format at `210,000,000 FBT`,
    `210,000,000 FBT + 1 satoshi`, `MAX_MONEY + 1`, negative values, and
    scientific/decimal strings.

### D. Long-term simulation tests

1. Simulate the entire issuance lifecycle from height 0 through the first zero
   height plus a safety margin; compare cumulative issuance at every era
   boundary against the independent expected values.
2. Assert exact actual total under Interpretation A:
   `20,999,999,988,450,000` satoshis = `209,999,999.8845 FBT`.
3. Assert exact residual unissued dust:
   `11,550,000` satoshis = `0.1155 FBT`.
4. Assert theoretical cap: `21,000,000,000,000,000` satoshis =
   `210,000,000 FBT`, and assert `actual_total <= MAX_SUPPLY` at every era.
5. Test very large block heights (int32/int64 boundaries) for no overflow,
   negative value, or subsidy resurrection.
6. Cross-check the full height-by-height sum against the closed form
   `(2 * INITIAL_SUBSIDY - popcount(INITIAL_SUBSIDY)) * HALVING_INTERVAL`.
7. Python Phase C scripts already run items 2, 3, 4, 5, and 6:
   `monetary_verification.py` loops over all 35,700,000 issuing heights and
   asserts equality; C++ tests must repeat the same checks.

### E. Property-based tests

Where practical, add property tests with a deterministic seed recorded in the
test source. Required properties for any sampled height `h` and era `e`:

1. `0 <= subsidy(h) <= INITIAL_SUBSIDY`.
2. `subsidy(h)` is an integer number of satoshis and never negative.
3. For `h >= 1`, `subsidy(h) == INITIAL_SUBSIDY >> ((h - 1) / 1,050,000)` with
   the shift defined as 0 for era >= 64.
4. `subsidy(h + 1) <= subsidy(h)` always; it is strictly less only at era
   boundaries; it is equal within an era.
5. Once `subsidy(h) == 0`, `subsidy(h + k) == 0` for all `k >= 0`.
6. `era` counts exactly 1,050,000 blocks for every full era.
7. Random valid/invalid height inputs, including negative heights and 64-bit
   extremes, never cause undefined behaviour.
8. If fuzzing is enabled in Phase D, add a subsidy fuzz target with the same
   properties and deterministic reproduction recipe.

### F. Cross-implementation tests

1. The Python reference implementation (`monetary_simulation.py` and
   `monetary_verification.py`) and the eventual C++ consensus implementation
   must agree **exactly in integer satoshis** for every vector.
2. Use `fairbit-docs/research/monetary_vectors.json` as the machine-readable
   vector source (schema `fairbit-monetary-vectors-v1`). It contains 74
   boundary subsidy vectors and the complete 34-era table.
3. No floating-point or tolerance-based comparison is acceptable.
4. Add a C++ unit test that reads or embeds the same vectors and asserts exact
   equality, including height 0, first eligible block, every era start/end,
   final nonzero block, and first zero block.
5. Before freezing consensus expectations, a second independent implementation
   (or independent reviewer calculation) must reproduce the vectors. The Phase C
   verification script currently acts as the independent Python path.
6. Regenerate vectors only from approved parameters and the owner-confirmed
   height convention; record the generator command and Python version in the
   test documentation.

## 3. Additional Monetary Edge Cases

Required Phase D tests:

1. `GetBlockSubsidy(0) == 0` for FAIRBIT chains; preserve Bitcoin chain
   behavior for Bitcoin chain types.
2. First issuing height reward equals approved initial reward.
3. Reward at last block of each era equals reward at first block of that era;
   next height uses next era.
4. `ConnectBlock` rejects coinbase value `fees + subsidy + 1`.
5. `ConnectBlock` accepts coinbase value below `fees + subsidy` (unclaimed
   subsidy leaves coins unminted).
6. `MAX_MONEY` boundary: output exactly `MAX_MONEY` accepted; `MAX_MONEY+1`
   rejected; sums that overflow `int64_t` rejected or handled safely.
7. All `MAX_MONEY` multiplication sites audited; add unit tests for `CFeeRate`,
   wallet coin selection, RPC amount conversion, fee filter rounding, amount
   compression, and index subsidy accumulation at the new bound.
8. Verify no floating-point type appears in subsidy or difficulty code paths
   (code review plus build warnings/static check).
9. Verify `GetBlockSubsidy` guard for large era values avoids undefined C++
   shift behaviour (`era >= 64` returns 0).
10. Verify genesis is not connected through `ConnectBlock`, its output is 0,
    and no UTXO is created at genesis.

## 4. ASERT Edge Cases

Required Phase D tests:

1. Official BCH aserti3-2d vector files (all runs) pass in C++ and Python.
2. FAIRBIT vectors with spacing 60 and half-life 7,200 pass in both
   independent implementations.
3. Neutral timing returns anchor bits across heights and anchors.
4. Fast blocks reduce target; slow blocks increase target; maximum clamp at
   `powLimit`; minimum clamp at target 1 (`0x01010000`).
5. Exponent division with negative numerator truncates toward zero.
6. Unsigned 64-bit cubic polynomial matches Python unlimited precision for all
   `frac` in `[0, 65535]`; polynomial does not overflow.
7. 256-bit target multiplication and shift overflow clamps to `powLimit`
   (including cases where compact bits would hide overflow).
8. `nBits` compact conversion truncation cases and round-trip.
9. ASERT anchor genesis with synthetic parent time; payload for height 1.
10. Timestamp ranges: before anchor, equal to anchor, ±half-life, very large
    height without time, very large time (clamps).
11. Header sync accepts valid ASERT chain; rejects wrong per-block `nBits`.
12. Reorg test: two branches with different timestamp histories; each block
    validated against its own ancestor chain and fixed anchor.

## 5. Genesis and Network Verification

1. Reproducible genesis generator output matches C++ chain params constants
   exactly (hash, merkle root, header serialization, block hex).
2. Independent implementation reproduces the same values.
3. Genesis coinbase output is 0 value; `GetBlockSubsidy(0) == 0`; no UTXO
   created at genesis.
4. Network magic tests assert FAIRBIT magic differs from Bitcoin mainnet,
   testnet3, testnet4, signet, regtest and any other shipped chain.
5. Address/key prefix tests verify FAIRBIT P2PKH/P2SH/Bech32/WIF/xpub/xprv
   encode/decode round trips and reject Bitcoin prefixes.
6. Seed lists are empty at launch unless approved; no upstream Bitcoin seed
   data is referenced by FAIRBIT chain params.

## 6. Independent Verification Requirements

Before Phase D consensus code is considered complete or any values are frozen:

1. **Two independent implementations:** the C++ consensus code and an
   independent Python (or other language) reference must produce identical
   results for every ASERT vector, subsidy table, and genesis hash/merkle root.
2. **Vector provenance:** official BCH ASERT vector files must be obtained from
   an authoritative source and archived with checksums; FAIRBIT-specific test
   vectors must be generated from two implementations, not copied from one.
3. **Integer-only audit:** review all consensus arithmetic for float, overflow,
   signed/unsigned conversion, and implementation-defined shifts. Require
   deterministic behavior across compilers/platforms (C++20 arithmetic shift
   semantics or explicit helper).
4. **Documentation-to-code traceability:** each approved consensus rule has a
   named test and a reference in `fairbit-docs/`.
5. **Owner approval gate:** no consensus parameter or genesis constant becomes
   active before owner sign-off. Changes after sign-off require new review.
   The height convention and `MAX_MONEY` approval are still pending.
6. **Upstream tests:** separate Bitcoin-specific tests from FAIRBIT-specific
   tests; do not silently delete upstream assertions. Make sure shared tests
   still pass for preserved Bitcoin chain types. Existing tests tied to the old
   `MAX_MONEY` (for example `feerounder_tests`) need an approved update.
7. **Fuzzing and sanitizers (Phase D):** add fuzz targets for ASERT inputs and
   subsidy height boundaries; run unit tests with sanitizers where practical.

## 7. Unresolved Testing Decisions

- Owner confirmation of Interpretation A or Interpretation B height convention
  (changes expected boundary values by one height and total by 100 FBT).
- Owner approval of `MAX_MONEY = 210,000,000 * COIN`.
- Which test chain layout (new FAIRBIT regtest/testnet vs existing test types)
  is approved.
- Whether a testnet min-difficulty reset rule exists and its threshold.
- How wallet dump compatibility and wallet magic are handled in tests.
- Exact names and locations of new Phase D unit/functional test files.
- How to update Bitcoin-specific tests tied to old `MAX_MONEY` values without
  weakening Bitcoin chain coverage.
