# FAIRBIT — Monetary Implementation Audit and Risk Register

**Status:** Read-only audit for owner review. No source file was modified.
This document proposes required future actions. It does not authorize them.
**Date:** 2026-12-16
**Branch:** `fairbit`
**Baseline:** Bitcoin Core v32.1 at `f0de87f040621468b956f01f526a43a010310501`
**Approved monetary policy:** Schedule 1 (see
`PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`).

## 1. Audit Scope and Method

This audit inspected the Bitcoin Core v32.1 source tree with read-only
searches and file reads. It identified every reference to `MAX_MONEY`,
`MoneyRange`, `GetBlockSubsidy`, coinbase value checks, fee accounting,
amount parsing/formatting, compression, wallet amount aggregation, mining
template construction, RPC output, and index accounting.

No file under `src/`, `test/`, or `cmake/` was changed. Line numbers refer to
the inspected v32.1 tree.

## 2. Monetary Accounting Model

The following accounting rules must hold in the FAIRBIT implementation:

1. **New issuance per block** is `GetBlockSubsidy(height, consensus)` only.
   Under approved Schedule 1, this is 0 for height 0 and an integer right-shifted
   value for height >= 1.
2. **Transaction fees are not new issuance.** A fee is the difference between
   the value of spent inputs and the value of transaction outputs. It
   redistributes existing coins to the miner.
3. **Coinbase output value** must satisfy
   `coinbase_out <= nFees + GetBlockSubsidy(height, consensus)`.
   Upstream enforces this in `src/validation.cpp` `ConnectBlock()` at line
   2608 with error `bad-cb-amount`.
4. **Unclaimed subsidy:** if the miner creates a coinbase output below
   `nFees + subsidy`, the unclaimed subsidy is never minted. Actual supply is
   therefore at or below the schedule sum.
5. **Genesis block:** height 0 has subsidy 0 and a 0-value coinbase output.
   Genesis is not added to the UTXO set. There is no premine and no spendable
   or unspendable positive-value allocation.
6. **Transaction conservation:** a non-coinbase transaction cannot create
   value because `Consensus::CheckTxInputs()` requires
   `nValueIn >= value_out` and computes `txfee = nValueIn - value_out`.
   Therefore fees are recycled coins, not supply.
7. **Supply bound:** because the deterministic schedule sum is
   `20,999,999,988,450,000` satoshis (under recommended Interpretation A) and
   is below `MAX_MONEY = 21,000,000,000,000,000` satoshis, total issuance
   cannot exceed the approved cap without a block violating the coinbase
   bound. No cumulative-supply counter is required for this design.
8. **Unspendable outputs:** `OP_RETURN` outputs and other provably unspendable
   outputs do not affect issuance. They may hold coins that are removed from
   the spendable UTXO set, but those coins were already created by valid
   subsidy or transferred by users.
9. **Residual dust:** the difference between the theoretical geometric limit
   (210,000,000 FBT) and the actual integer-rounded issuance (209,999,999.8845
   FBT) is 11,550,000 satoshis = 0.1155 FBT. It remains permanently unissued.

## 3. MAX_MONEY Analysis

- `CAmount` is `int64_t` in `src/consensus/amount.h` line 13.
- Current upstream `MAX_MONEY` is `21'000'000 * COIN` = 2,100,000,000,000,000
  satoshis (`src/consensus/amount.h` line 26).
- Recommended FAIRBIT `MAX_MONEY` is `210'000'000 * COIN` =
  21,000,000,000,000,000 satoshis. This is ten times the Bitcoin value and is
  about 0.228% of `INT64_MAX` (9,223,372,036,854,775,807). A safe arithmetic
  guard is `MAX_MONEY <= INT64_MAX / 2` for single-step sums; the recommended
  value is far below that bound.
- `MAX_MONEY` is consensus-critical. It is a per-output and per-accumulator
  sanity bound, not a tracked total-circulating-supply variable.
- Changing `MAX_MONEY` alone is **not sufficient**. `GetBlockSubsidy()` must
  also return the FAIRBIT schedule for FAIRBIT chains, and every amount
  arithmetic site must be reviewed for the larger range.
- **Status: RECOMMENDED, REQUIRES FURTHER OWNER APPROVAL.**

## 4. Consensus Monetary Paths

### 4.1 `GetBlockSubsidy()` — `src/validation.cpp` line 1833

Current upstream implementation:

```cpp
CAmount GetBlockSubsidy(int nHeight, const Consensus::Params& consensusParams)
{
    int halvings = nHeight / consensusParams.nSubsidyHalvingInterval;
    if (halvings >= 64)
        return 0;
    CAmount nSubsidy = 50 * COIN;
    nSubsidy >>= halvings;
    return nSubsidy;
}
```

Problems for FAIRBIT:

- Hardcodes `50 * COIN`; FAIRBIT needs `100 * COIN`.
- Uses `height / interval`; under recommended Interpretation A, FAIRBIT needs
  `(height - 1) / interval` for `height >= 1`, with `subsidy(0) = 0`.
- Does not express a zero-reward genesis special case explicitly.
- A single shared formula cannot serve both Bitcoin chains (which need
  upstream behavior and existing tests) and FAIRBIT chains (which need the
  approved schedule) unless it is parameterized by consensus/chain parameters
  or dispatched by chain type.

Required future action: define a deterministic integer-only FAIRBIT subsidy
function in consensus code, selected for FAIRBIT chain types, while preserving
upstream behavior for Bitcoin chain types. Add unit tests for every era
boundary and for height 0. No floating point is allowed.

Risk if wrong: **Critical** — consensus divergence and incorrect issuance.

### 4.2 Coinbase reward check — `src/validation.cpp` line 2608

Current code:

```cpp
CAmount blockReward = nFees + GetBlockSubsidy(pindex->nHeight, params.GetConsensus());
if (block.vtx[0]->GetValueOut() > blockReward && state.IsValid()) {
    state.Invalid(BlockValidationResult::BLOCK_CONSENSUS, "bad-cb-amount", ...);
}
```

Findings:

- The rule `coinbase_out <= fees + subsidy` is correct for FAIRBIT and should
  remain unchanged. It correctly separates fees from issuance.
- `nFees` is accumulated in `ConnectBlock()` with a `MoneyRange(nFees)` check
  after each addition (around line 2541); `txfee` is bounded by `MoneyRange`
  in `Consensus::CheckTxInputs()` (`src/consensus/tx_verify.cpp` line 209).
- `blockReward = nFees + subsidy` is not itself checked with `MoneyRange`.
  With `nFees <= MAX_MONEY` and the largest subsidy (`100 * COIN`), the sum is
  at most `MAX_MONEY + 10,000,000,000`, far below `INT64_MAX`; it cannot
  overflow for the recommended `MAX_MONEY`. Coinbase outputs are separately
  checked by `CheckTransaction()` so `GetValueOut() <= MAX_MONEY`.
- At height 0 genesis is not connected through this path. For post-genesis
  heights, coinbase output above `fees + subsidy` is rejected. Tests must cover
  `fees + subsidy + 1` satoshi and exactly `fees + subsidy`.

Risk: **High** if the subsidy function is not connected here or if tests do
not cover era boundaries. The formula itself is safe at the proposed range.

### 4.3 Transaction output checks — `src/consensus/tx_check.cpp` lines 31-40

Current code checks each output for `< 0`, `> MAX_MONEY`, then accumulates
`nValueOut += txout.nValue` and checks `MoneyRange(nValueOut)` after each
output. Because each previous accepted value is `<= MAX_MONEY` and the
recommended `MAX_MONEY` is well below `INT64_MAX / 2`, a single addition
cannot overflow `int64_t`. The same reasoning applies to input accumulation
and fee calculation in `src/consensus/tx_verify.cpp` lines 190-209.

Required future action: add a compile-time assertion or documented invariant
that `MAX_MONEY <= INT64_MAX / 2`, and add unit tests for `MAX_MONEY`,
`MAX_MONEY + 1`, two values each near `MAX_MONEY`, and negative values.
Do not alter the check order.

Risk: **Medium** — safe for the recommended value if the invariant holds, but
the larger bound reduces margin and requires explicit tests.

### 4.4 Mining template — `src/node/miner.cpp` line 189

Current code:

```cpp
const CAmount block_reward{nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())};
coinbaseTx.vout[0].nValue = block_reward;
```

Findings:

- Mining uses the same `GetBlockSubsidy()` function as validation. Once the
  FAIRBIT function is selected by chain parameters, template construction
  emits the correct approved schedule automatically.
- `nFees` in block assembly is integer `CAmount`; there is no floating point in
  subsidy or coinbase value construction.
- Template coinbase value must match validation and must never exceed
  `fees + subsidy`.
- `getblocktemplate` and `getblockstats` expose subsidy via the same function.

Required future action: add mining/functional tests for coinbase value at
height 0, height 1, era boundaries, zero-subsidy heights, and with fees.
Verify `getblocktemplate` coinbase value and `getblockstats.subsidy`.

Risk: **High** if template and validation diverge.

### 4.5 Index accounting — `src/index/coinstatsindex.cpp` lines 110-111

Current code adds `GetBlockSubsidy(block.height, ...)` to `m_total_subsidy`
and accounts unspendable/coinbase amounts.

Findings:

- `m_total_subsidy` accumulates the potential schedule subsidy. The total
  fits in `int64_t` because it is bounded by the schedule sum
  (`20,999,999,988,450,000` satoshis).
- For genesis height 0, `GetBlockSubsidy(0)` must return 0.
- Unclaimed subsidy and unspendable outputs are tracked separately by this
  index; no new issuance path is created.

Required future action: test the index with FAIRBIT subsidy boundaries and
genesis; verify no signed overflow and no incorrect genesis accounting.

Risk: **Medium** — non-consensus index, but must match consensus accounting.

### 4.6 RPC subsidy reporting — `src/rpc/blockchain.cpp` line 2221

`getblockstats` reports `"subsidy"` as `GetBlockSubsidy(...)` in satoshis
(integer). It will use the FAIRBIT function automatically.

Required future action: verify the RPC value is an exact integer and matches
the consensus function at every boundary; check RPC amount formatting for
values up to `MAX_MONEY`.

Risk: **Low**, with tests.

## 5. Amount Parsing, Formatting, Serialization, Compression

### 5.1 `FormatMoney()` and `ParseMoney()` — `src/util/moneystr.cpp`

- `FormatMoney()` uses `int64_t` quotient/remainder by `COIN`; supports the
  larger range without width change.
- `ParseMoney()` rejects whole parts longer than 10 digits ("guard against 63
  bit overflow"), then computes `nWhole * COIN + nUnits`. A 10-digit whole
  part can be up to 9,999,999,999 FBT; `9,999,999,999 * 100,000,000` is
  approximately `10^18`, which fits in `int64_t` (max ~9.22e18). The approved
  supply of 210,000,000 FBT has a 9-digit whole part and fits.
- `ParseMoney()` applies `MoneyRange(value)` at the end, so values above the
  approved `MAX_MONEY` are rejected.

Required future action: add tests at `210,000,000 FBT`, `210,000,000 FBT + 1
satoshi`, and extreme parse strings. Do not change the parse guard without a
separate overflow analysis.

Risk: **Low**.

### 5.2 RPC amount conversion — `src/rpc/util.cpp` line 103 and
`src/util/strencodings.cpp` line 270

- `AmountFromValue()` calls `ParseFixedPoint()` then `MoneyRange()`.
- `ParseFixedPoint()` documents a range of `(-10^18, 10^18)` in
  `src/util/strencodings.h` lines 214-216. `MAX_MONEY = 2.1e16` is well inside
  this range.
- `ValueFromAmount()` in `src/core_io.cpp` line 283 uses `int64_t` division
  and prints 8 decimals; supports up to `210,000,000.00000000`.

Required future action: test RPC amount boundaries and formatting at 210M FBT.

Risk: **Low**.

### 5.3 Serialization — `CAmount` and `AmountCompression`

- `CAmount` is `int64_t` on the wire and in databases; serialization width does
  not change.
- `CompressAmount()` / `DecompressAmount()` in `src/compressor.cpp` use
  `uint64_t` and are defined only for `0 <= nAmount <= MAX_MONEY`
  (`src/compressor.h` lines 32-38). The recommended value is far below
  `UINT64_MAX`; compression is value-based and should round-trip.
- `CompressAmount` uses `n*9` and `n*10` in `uint64_t`; for values near
  `2.1e16` these intermediate products remain below `2^64` (roughly `1.9e17`).
  This should be confirmed with boundary tests including `MAX_MONEY`.

Required future action: add compressor round-trip and boundary tests at the
new `MAX_MONEY`; verify UTXO database and assumeutxo snapshot paths.

Risk: **Low to Medium** — must be tested, not assumed.

### 5.4 IPC capnp constraint — `src/ipc/test/ipc_tests.cpp` line 29

There is a `static_assert(ipc::capnp::messages::MAX_MONEY == MAX_MONEY)`.
The build configuration currently has `ENABLE_IPC=OFF`, but if IPC is enabled
later, the capnp schema constant must be updated to match the FAIRBIT
`MAX_MONEY`.

Risk: **Medium** for an IPC-enabled build; **Low** for current configuration.

## 6. Non-Consensus Amount Sites

### 6.1 Fee rates — `src/policy/feerate.h`, `src/policy/feerate.cpp`,
`src/util/feefrac.h`

- `CFeeRate` stores a `FeeFrac` with `int64_t fee` and `int32_t size`.
- `EvaluateFee()` uses a fast path when `fee < 0x200000000` and otherwise uses
  128-bit or fallback 32x64 multiplication/96/32 division. `GetFeeUp` and
  `GetFeeDown` rely on the result fitting in `int64_t`.
- Larger `MAX_MONEY` raises the range of possible fee and feerate values in
  wallet/RPC/mempool paths. `CFeeRate::operator*` multiplies `int` by
  `m_feerate.fee` without a visible overflow guard; a large multiplier and a
  large fee can overflow `int64_t`.
- `ParseFeeRate()` in `src/rpc/util.cpp` rejects rates `>= COIN` per kvB, which
  bounds user-supplied RPC fee rates, but wallet/internal paths can still use
  large values.

Required future action: audit and add boundary tests for `CFeeRate` and
`FeeFrac` with values around the new `MAX_MONEY`; document that fee-rate
computation is non-consensus policy, not issuance. Do not change consensus
subsidy arithmetic while doing this.

Risk: **Medium** — non-consensus overflow could cause crashes or incorrect
fees, not consensus inflation.

### 6.2 Fee rounding and fee filter — `src/policy/fees/`, `src/net_processing.cpp`

- `FeeFilterRounder` uses `MAX_MONEY`; `src/test/feerounder_tests.cpp` line 32
  hardcodes that `MAX_MONEY` rounds to `9170997`. This test will fail when
  `MAX_MONEY` changes, because the expected value is tied to Bitcoin's
  21,000,000 bound.
- `net_processing.cpp` uses `MAX_MONEY` as a default fee filter sentinel and
  rounds it through `FeeFilterRounder`. The larger bound changes the sentinel
  value and rounder output.

Required future action: make tests parameter-aware or add FAIRBIT-specific
expectations without silently deleting upstream test intent; verify fee filter
serialization handles the larger value and that the rounder remains bounded.

Risk: **Medium** for tests/policy; **Low** for consensus.

### 6.3 Wallet amount handling — `src/wallet/`

Inspected sites include:

- `CWallet::GetDebit()` in `src/wallet/wallet.cpp` line 1736 accumulates
  `nDebit` and checks `MoneyRange(nDebit)` each step.
- `OutputGetCredit()`, `TxGetCredit()`, `OutputGetChange()`,
  `TxGetChange()` in `src/wallet/receive.cpp` check `MoneyRange` per output
  and on accumulators.
- Coin selection in `src/wallet/coinselection.cpp` uses `MAX_MONEY` as
  "infinity" sentinels (`best_waste`, `best_selection_amount`), and
  `src/wallet/spend.h` defaults `max_amount` / `min_sum_amount` to
  `MAX_MONEY`.
- `src/wallet/spend.cpp` has `if (params.min_sum_amount != MAX_MONEY)` as a
  sentinel comparison and recipient sums.
- Wallet transaction amount fields and database records are `CAmount`
  (`int64_t`); no field width change is needed.

Findings:

- Per-step `MoneyRange` checks keep accumulator additions safe for the
  recommended `MAX_MONEY` (`<= INT64_MAX / 2`).
- Sentinel comparisons remain logically consistent because they use the same
  `MAX_MONEY` constant. However, balances up to 210M FBT are ten times larger,
  so coin selection, fee subtraction, and `spend_max` behavior need tests near
  the new bound.
- Coin selection uses `MAX_MONEY` as a sentinel and as an initial "best"
  value; verify no legitimate amount can equal or exceed the sentinel in a
  way that breaks selection. Since the maximum valid amount is `MAX_MONEY`,
  check exact-bound behavior and off-by-one cases.

Required future action: add wallet unit tests for balances and outputs at
`MAX_MONEY`, coin selection near the new bound, fee calculation at high
balances, and serialization/database round trips. Do not change wallet file
format for monetary width.

Risk: **Medium** for wallet correctness; not consensus.

### 6.4 Mining fee threshold sentinel — `src/node/mining_types.h` line 112

`fee_threshold{MAX_MONEY}` is used as an optimization "no threshold" sentinel
and compared with `MAX_MONEY` in `src/node/miner.cpp` lines 506, 523. With the
new constant, comparisons remain internally consistent; verify no caller
assumes the old numeric value.

Required future action: test mining with high fee thresholds and the new
constant.

Risk: **Low**.

### 6.5 GUI amount display — `src/qt/bitcoinunits.cpp` line 228

The GUI is disabled in the current build (`BUILD_GUI=OFF`). The code returns
`MAX_MONEY` for maximum display; it adapts to the constant but should be
tested when a GUI build is enabled.

Risk: **Low** for current build.

## 7. Required Changes to Existing Tests and Test Data

These are **read-only audit findings**; no test was modified.

1. `src/test/validation_tests.cpp`:
   - `TestBlockSubsidyHalvings` assumes initial subsidy `50 * COIN` and
     interval division at height `nHalvings * interval`.
   - `subsidy_limit_test` expects Bitcoin total `2099999997690000` satoshis.
   - Requirement: keep upstream Bitcoin expectations passing for preserved
     Bitcoin chain types; add separate FAIRBIT tests for Schedule 1 and do not
     silently delete or weaken upstream assertions.
2. `src/test/amount_tests.cpp`:
   - `MoneyRangeTest` uses the `MAX_MONEY` macro, so it adapts automatically;
     add explicit 21M vs 210M boundary tests and overflow-attempt tests.
3. `src/test/feerounder_tests.cpp`:
   - Hardcodes `MAX_MONEY` rounding result `9170997`; requires an approved
     update or a chain-parameter-aware test when `MAX_MONEY` changes.
4. `src/test/rpc_tests.cpp`:
   - Contains formatting vectors; add vectors at `210,000,000.00000000 FBT`.
5. Functional test framework:
   - `test/functional/test_framework/messages.py` line 46 defines
     `MAX_MONEY = 21000000 * COIN` and line 722 validates outputs against
     `21000000 * COIN`.
   - `test/functional/test_framework/compressor.py` line 58 checks
     `21000000*COIN`.
   - `test/functional/feature_assumeutxo.py` uses `MAX_MONEY` for an invalid
     amount.
   - Requirement: preserve Bitcoin functional tests for Bitcoin chains; add
     FAIRBIT-aware constants or FAIRBIT-specific functional tests. Do not
     silently modify upstream tests without an approved change.
6. `src/test/util/mining.cpp`, `src/test/fuzz/utxo_total_supply.cpp`, and
   `src/test/util/random.h` call `GetBlockSubsidy()` or use `MAX_MONEY`;
   verify they still compile and have meaningful expectations for both chain
   families.

## 8. Risk Register

| Area | Existing behavior | FAIRBIT impact | Required future action | Risk |
|---|---|---|---|---|
| `MAX_MONEY` unchanged | 21,000,000 * COIN | Rejects valid FAIRBIT outputs above 21M FBT | Change constant to 210,000,000 * COIN after owner approval; add boundary tests | Critical |
| `GetBlockSubsidy()` | 50 COIN, `height / interval`, Bitcoin only | Wrong issuance, wrong halving boundary, nonzero genesis | Add approved integer-only FAIRBIT function selected by chain params; preserve Bitcoin behavior for Bitcoin chains; test all eras and height 0 | Critical |
| Coinbase validation | `coinbase_out <= fees + subsidy` | Must remain unchanged; wrong subsidy or fee treatment would break cap | Keep rule; verify `bad-cb-amount` at `fees + subsidy + 1`; verify miner template equality | High |
| Mining template | Uses `GetBlockSubsidy()` and integer `CAmount` | Template must match approved schedule and validation | Connect miner to FAIRBIT subsidy; test template coinbase value at boundaries | High |
| Height convention | Upstream uses `height / interval` | Interpretation A vs B changes issuance by 100 FBT and activation by one block | Obtain owner confirmation of Interpretation A; test height 1,050,000 vs 1,050,001 explicitly | High |
| Transaction output accumulation | `nValueOut +=` with `MoneyRange` check per output | Larger max raises sum magnitude | Add `MAX_MONEY <= INT64_MAX / 2` invariant and overflow-attempt tests | Medium |
| Transaction input/fee accumulation | `nValueIn +=`, `txfee = in - out`, `MoneyRange` checks | Same as output sums | Test input sums and fees at new bound; keep check order | Medium |
| `nFees + subsidy` in ConnectBlock | No explicit `MoneyRange` on sum | Sum may exceed `MAX_MONEY` by subsidy but fits int64 | Document bound; test near `MAX_MONEY` fees + subsidy; keep coinbase output `MoneyRange` checks | Medium |
| Index subsidy accumulation | `m_total_subsidy += GetBlockSubsidy` | Total up to 20,999,999,988,450,000 satoshis | Verify int64 safety and genesis zero; add index tests | Medium |
| Fee rate / `FeeFrac` | `int64` fee, `int32` size, `__int128` fallback; `operator*` multiplies fee by int | Larger feasible fee/amount values; potential non-consensus overflow | Audit multiplication sites, add boundary tests near `MAX_MONEY`, keep fee policy separate from consensus | Medium |
| Fee filter / rounder | `MAX_MONEY` sentinel and rounding | Test `feerounder_tests` expected value changes; sentinel changes | Update/add tests with approval; verify serialization and rounder bounds | Medium |
| Wallet aggregation and coin selection | `MoneyRange` checks; `MAX_MONEY` sentinels | Tenfold larger balances and outputs | Test balance aggregation, coin selection, spend-max, and DB round trips near `MAX_MONEY` | Medium |
| `CompressAmount` | `uint64_t` base-10/base-5 style encoding up to `MAX_MONEY` | Values up to 2.1e16 must round-trip | Add boundary/round-trip tests; verify DB and assumeutxo paths | Medium |
| IPC capnp constant | `static_assert(MAX_MONEY == capnp MAX_MONEY)` | Build fails if IPC enabled without schema update | Update capnp constant only if IPC is enabled; currently `ENABLE_IPC=OFF` | Medium |
| `ParseMoney` / RPC formatting | 10-digit whole-part guard; `MoneyRange`; `ParseFixedPoint` 10^18 limit | 210M FBT fits; values above cap rejected | Add exact boundary and parse-overflow tests | Low to Medium |
| `FormatMoney` / `ValueFromAmount` | int64 quotient/remainder by `COIN` | 210M FBT formats correctly | Add formatting vectors at new bound | Low |
| Serialization width | `CAmount` int64 wire/DB | No width change | Verify wallet/UTXO/snapshot round trips with new range | Low |
| Test baseline | Bitcoin tests hardcode 50 COIN, 21M cap, 2099999997690000 total | Tests fail or become misleading if globally changed | Preserve Bitcoin chain behavior; add FAIRBIT tests separately; update tests only with approval | High |
| GUI max display | Disabled GUI uses `MAX_MONEY` | Display range changes | Test when GUI build is enabled | Low |

Risk levels: Critical = consensus-critical correctness or cap violation;
High = likely consensus/test failure or significant accounting error;
Medium = non-consensus correctness/overflow/test risk that requires audit;
Low = limited or disabled-path risk.

## 9. Proposed Implementation Actions (Not Authorized Here)

When the owner authorizes Phase D, the implementation should:

1. Record owner confirmation of the height convention (recommended
   Interpretation A) before coding the era formula.
2. Add approved FAIRBIT consensus fields or a consensus-parameterized subsidy
   rule so Bitcoin chain types keep their exact existing behavior and tests.
3. Set `MAX_MONEY = 210,000,000 * COIN` for FAIRBIT consensus validation.
4. Implement `GetBlockSubsidy()` for FAIRBIT chains with:
   - `subsidy(0) = 0`,
   - `era = (height - 1) / 1,050,000` for `height >= 1` (if Interpretation A
     is confirmed),
   - `subsidy = 100 * COIN >> era`,
   - zero for `era >= 64` and permanently after the last nonzero era,
   - integer-only arithmetic with no float.
5. Keep the upstream coinbase bound `coinbase_out <= nFees + subsidy` and fee
   conservation logic unchanged.
6. Add a compile-time assertion and runtime tests for the monetary range
   invariant `MAX_MONEY <= INT64_MAX / 2`.
7. Add FAIRBIT-specific unit, boundary, property-based, long-term simulation,
   and cross-implementation tests; keep upstream Bitcoin tests meaningful for
   Bitcoin chains.
8. Audit and test fee-rate, fee filter, wallet, RPC, miner, index, compressor,
   and serialization paths at the new `MAX_MONEY`.
9. Generate and cross-check tests from `fairbit-docs/research/monetary_vectors.json`
   against the C++ implementation with exact satoshi comparisons only.
10. Do not modify consensus difficulty, genesis, network, or ASERT rules under
    this monetary-policy gate.

## 10. Recorded Corrections to Earlier Phase C Text

1. **`MAX_MONEY` fraction of `INT64_MAX`:** An earlier Phase C draft in
   `PHASE_C_CONSENSUS_SPECIFICATION.md` stated that
   `MAX_MONEY = 210,000,000 * COIN = 21,000,000,000,000,000` is about 0.44% of
   `INT64_MAX` (9,223,372,036,854,775,807). The correct value is
   21,000,000,000,000,000 / 9,223,372,036,854,775,807 = 0.0022768..., or about
   **0.23%** (about 0.228%). The correction does not change any monetary total
   or the conclusion that single values and single-step additions fit safely in
   `int64_t` under `MAX_MONEY <= INT64_MAX / 2`.
2. **Height convention wording:** The earlier Phase C monetary analysis used
   the Interpretation A formula `era = (height - 1) / 1,050,000` as if it were
   settled, while also noting a zero-reward genesis. The owner approved a
   1,050,000 eligible-block halving interval but did not separately approve the
   height-to-era mapping. Interpretation A is now explicitly marked
   **RECOMMENDED, REQUIRES FURTHER OWNER APPROVAL**; Interpretation B would
   issue exactly 100 FBT less. No mathematical total was changed; the ambiguity
   and its consequence are now recorded.
3. **Schedules 2 and 3:** The earlier Phase C monetary analysis compared three
   schedules. Only Schedule 1 is now marked **OWNER APPROVED**. Schedules 2 and
   3 are historical rejected alternatives, not approved fallbacks.

## 11. Open Questions for Owner

1. Confirm Interpretation A (post-genesis eligible-block counting) or
   Interpretation B; this changes issuance by exactly 100 FBT and shifts the
   last issuing height by one block.
2. Confirm `MAX_MONEY = 210,000,000 * COIN`.
3. Confirm whether FAIRBIT subsidy parameters are `Consensus::Params` fields or
   FAIRBIT-specific constants.
4. Confirm acceptable treatment of existing Bitcoin-specific unit/functional
   tests when FAIRBIT chain types are added (preserve them for Bitcoin chains;
   add separate FAIRBIT targets).
5. Approve the Phase D implementation scope before any source file changes.

## 12. Phase D.1 Status Update

**Date:** 2026-12-16
**Phase D.1 result:** **BLOCKED** at the mandatory architecture safety gate.
No source, test, or build file was modified. See
`PHASE_D1_MONETARY_IMPLEMENTATION_REPORT.md` for the full blocker record.

- **Previously identified risks:** all risks in section 8 remain as written.
- **Risks resolved by implementation:** none.
- **Risks still open:** all risks in section 8, because no implementation was
  permitted after the gate failed.
- **Risks requiring later work:** chain-aware monetary-range architecture
  (per-chain `MAX_MONEY`, chain context for `CheckTransaction()`,
  `Consensus::CheckTxInputs()`, `CTransaction::GetValueOut()`, kernel API,
  wallet, RPC, policy, and compression) and an owner-approved FAIRBIT chain
  definition. The owner has now confirmed Interpretation A in the Phase D.1
  authorization; the remaining open questions are items 2 through 5 above.
