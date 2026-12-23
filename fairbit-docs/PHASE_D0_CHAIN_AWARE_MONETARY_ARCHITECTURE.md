# FAIRBIT — Phase D.0 Chain-Aware Monetary Architecture

**Status:** Architecture proposal for owner review. No implementation is authorized
or performed by this document.
**Date:** 2026-12-16
**Branch:** `fairbit`
**Baseline HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Upstream baseline:** Bitcoin Core v32.1 `f0de87f040621468b956f01f526a43a010310501`
**Scope:** Read-only investigation, architecture design and implementation planning.

**Status labels used in Phase D.0 documents:**

- **OWNER APPROVED** — explicitly approved by the owner; do not change silently.
- **RECOMMENDED** — the author's preferred design; still requires owner approval.
- **PROPOSED** — a concrete design choice awaiting owner approval.
- **UNRESOLVED** — no choice has been made.
- **NOT AUTHORIZED** — outside this phase; implementation is forbidden now.

## 1. Executive Summary

Bitcoin Core v32.1 has one compile-time monetary limit, `MAX_MONEY =
21,000,000 * COIN`, and several validation functions run without chain context.
FAIRBIT needs `210,000,000 * COIN` and a different subsidy schedule while Bitcoin
must keep its current behavior. Replacing the global constant or changing only
the subsidy function is unsafe.

The recommended architecture is a hybrid of **Option A** (a separate FAIRBIT
chain identity with explicit monetary parameters) and **Option B** (explicit
monetary validation arguments). Its key rules are:

1. Keep the global `MAX_MONEY = 21,000,000 * COIN` and `MoneyRange()` unchanged
   as Bitcoin's legacy limit and default.
2. Add explicit monetary fields to `Consensus::Params`, with Bitcoin defaults.
3. Expose a small immutable value type, `Consensus::MonetaryRules`, that carries
   the selected chain's subsidy schedule and maximum amount.
4. Require chain-aware validation functions to receive `MonetaryRules` (or an
   explicit maximum amount for low-level transaction primitives). Do not pass
   `CChainParams` into transaction primitives.
5. Pass the selected chain's rules at every consensus, mempool, mining, wallet,
   RPC and kernel boundary.
6. Select FAIRBIT through a new `ChainType`; do not change Bitcoin chain
   definitions, defaults, genesis or tests.
7. Decouple non-consensus "infinity" and "missing" sentinels from `MAX_MONEY`.

This removes the Phase D.1 blocker without changing Bitcoin's monetary rules.
It does not implement anything.

## 2. Owner-Approved Monetary Requirements

These values are **OWNER APPROVED** by the Phase D.1 authorization
(2026-12-16). They must not change silently.

| Parameter | Bitcoin (preserve) | FAIRBIT (approved) |
|---|---:|---:|
| Initial subsidy | 50 BTC = 5,000,000,000 satoshis | 100 FBT = 10,000,000,000 satoshis |
| Halving interval | 210,000 blocks | 1,050,000 eligible blocks |
| Maximum monetary range | 21,000,000 BTC = 2,100,000,000,000,000 satoshis | 210,000,000 FBT = 21,000,000,000,000,000 satoshis |
| Genesis subsidy | 50 BTC in upstream data | 0 FBT |
| Height convention | `height / interval` | Interpretation A |
| Halving arithmetic | integer right shift | integer right shift |
| Rounding | downward | downward |
| Premine | upstream unchanged | none |
| Residual dust | not applicable | unissued |

FAIRBIT subsidy formula under **OWNER APPROVED Interpretation A**:

```text
subsidy(0) = 0
for height >= 1:
    era = (height - 1) / 1,050,000
    if era >= 64: return 0
    return 10,000,000,000 >> era
```

Verified reference results (**OWNER APPROVED targets**):

- Actual issuance: `20,999,999,988,450,000` satoshis
  (`209,999,999.8845` FBT).
- Residual unissued dust: `11,550,000` satoshis (`0.1155` FBT).
- Last nonzero subsidy height: `35,700,000` (1 satoshi).
- First zero-subsidy height: `35,700,001`.
- 34 nonzero eras.

Bitcoin's original monetary rules, including height-0 subsidy, totals and tests,
remain unchanged (**OWNER APPROVED requirement**).

## 3. Why the D.1 Gate Failed

The Phase D.1 gate failed for these facts in the unmodified v32.1 tree:

- `MAX_MONEY` is a global compile-time constant in `src/consensus/amount.h`.
- `MoneyRange()` takes no chain parameter.
- `CheckTransaction()` and `Consensus::CheckTxInputs()` use the global limit.
- `CTransaction::GetValueOut()` uses the global limit and throws above it.
- `ChainType` has no FAIRBIT value and `CreateChainParams()` has no FAIRBIT
  branch.
- Wallet, RPC, policy, compression, kernel and tests assume the global value.
- Several APIs also use `MAX_MONEY` as a "missing" or "infinity" sentinel.

A subsidy-only change would still reject valid FAIRBIT outputs above 21,000,000
FBT in `CheckTransaction()`, `ConnectBlock()` and wallet code. A global limit
change would alter Bitcoin and break upstream tests and context-free callers.

## 4. Recommended Architecture

**RECOMMENDED.**

```text
                       selected at startup (-chain=fairbit or test chain)
                                        |
                                        v
                              CChainParams
                    +-------------------+-------------------+
                    |                                       |
                    v                                       v
          Consensus::Params                      network / datadir / RPC
          includes monetary fields
                    |
                    v
          Consensus::MonetaryRules  (small immutable value)
          +-------------------+-------------------+
          |                   |                   |
          v                   v                   v
   consensus checks      mining template      wallet / RPC / policy
   CheckTransaction      GetBlockSubsidy      amount parsing/formatting
   CheckTxInputs         coinbase reward      coin selection / fees
   CheckBlock            transaction totals    indexes / kernel / IPC
   ConnectBlock

Low-level primitives (CTransaction::GetValueOut):
    receive an explicit CAmount maximum, not CChainParams.
```

### 4.1 Dependency direction

- `src/consensus/monetary.h` defines the lightweight monetary types. It depends
  only on `consensus/amount.h` and standard integer headers.
- `Consensus::Params` includes the monetary fields and exposes
  `GetMonetaryRules()`.
- Consensus validators take `const Consensus::MonetaryRules&`.
- `CTransaction::GetValueOut(CAmount max_money)` takes only a numeric maximum.
  Transaction primitives must not include `kernel/chainparams.h` or
  `chainparams.h`.
- Chain parameters are read once at startup and passed to components. New code
  should not use the process-global `Params()` inside low-level primitives.

### 4.2 Two separate ideas: representation and consensus limit

`CAmount` is an `int64_t`. That is the representational width. `MAX_MONEY` is a
consensus sanity bound, not the width of the type. The approved FAIRBIT value is
about 0.2277% of `INT64_MAX`, below `INT64_MAX / 2`; it cannot overflow a single
addition under the same per-step checks used today.

Do not treat this as permission to raise the global `MAX_MONEY`. A universal
higher limit would let a missed Bitcoin validation path accept an amount above
21,000,000 BTC. Consensus limits remain per chain.

## 5. Proposed Monetary Interface

**PROPOSED C++ pseudocode. Not implemented.**

Create `src/consensus/monetary.h` (and optionally `monetary.cpp`):

```cpp
namespace Consensus {

enum class SubsidySchedule : uint8_t {
    BITCOIN_HALVING,            // 50 COIN, height / interval
    FAIRBIT_ELIGIBLE_BLOCKS,    // 100 COIN, (height - 1) / interval, height 0 = 0
};

struct MonetaryRules {
    CAmount max_money{21'000'000 * COIN};
    CAmount initial_subsidy{50 * COIN};
    int halving_interval{210'000};
    SubsidySchedule schedule{SubsidySchedule::BITCOIN_HALVING};

    constexpr bool MoneyRange(CAmount value) const {
        return value >= 0 && value <= max_money;
    }

    CAmount GetSubsidy(int height) const;
};

constexpr MonetaryRules BitcoinMonetaryRules() {
    return MonetaryRules{}; // exact Bitcoin defaults
}

} // namespace Consensus
```

Add fields to `Consensus::Params` in `src/consensus/params.h`:

```cpp
CAmount nMaxMoney{21'000'000 * COIN};
CAmount nInitialSubsidy{50 * COIN};
SubsidySchedule subsidy_schedule{SubsidySchedule::BITCOIN_HALVING};
// Existing int nSubsidyHalvingInterval stays the single canonical interval.

MonetaryRules GetMonetaryRules() const {
    return MonetaryRules{nMaxMoney, nInitialSubsidy,
                         nSubsidyHalvingInterval, subsidy_schedule};
}
```

Important details:

- Add the new fields with Bitcoin default member initializers so existing
  test code that constructs `Consensus::Params` and sets only
  `nSubsidyHalvingInterval` keeps Bitcoin behavior.
- Do not duplicate the halving interval. Keep `nSubsidyHalvingInterval` and copy
  it into `MonetaryRules` when needed.
- `GetBlockSubsidy(nHeight, consensusParams)` becomes a thin wrapper around
  `consensusParams.GetMonetaryRules().GetSubsidy(nHeight)`.
- Require `max_money <= INT64_MAX / 2` and `halving_interval > 0` in chain
  parameter checks. Mark the default with a compile-time check.
- FAIRBIT chain parameters MUST set every monetary field explicitly. They must
  not rely on inherited Bitcoin defaults for subsidy or range.

### 5.1 Subsidy pseudocode

```cpp
CAmount MonetaryRules::GetSubsidy(int height) const {
    if (schedule == SubsidySchedule::BITCOIN_HALVING) {
        // Preserve upstream Bitcoin result for all non-negative heights.
        int halvings = height / halving_interval;
        if (halvings >= 64) return 0;
        CAmount subsidy = initial_subsidy;
        subsidy >>= halvings;
        return subsidy;
    }

    // FAIRBIT Interpretation A, OWNER APPROVED.
    if (height <= 0) return 0;
    const int64_t h = height;
    const int64_t era = (h - 1) / static_cast<int64_t>(halving_interval);
    if (era >= 64) return 0;
    CAmount subsidy = initial_subsidy;
    subsidy >>= static_cast<int>(era);
    return subsidy;
}
```

All arithmetic is integer-only. No floating point is allowed. The FAIRBIT branch
checks `height <= 0` and `era >= 64` before shifting. Chain parameter checks must
also reject zero or negative halving intervals before any division.

### 5.2 Bitcoin and FAIRBIT parameter values

| Field | Bitcoin (all existing chains) | FAIRBIT mainnet |
|---|---:|---:|
| `nInitialSubsidy` | `50 * COIN` | `100 * COIN` |
| `nSubsidyHalvingInterval` | `210000` (regtest `150`) | `1050000` |
| `nMaxMoney` | `21'000'000 * COIN` | `210'000'000 * COIN` |
| `subsidy_schedule` | `BITCOIN_HALVING` | `FAIRBIT_ELIGIBLE_BLOCKS` |

Existing Bitcoin regtest/testnet/signet/testnet4 chains keep the Bitcoin
schedule and range. FAIRBIT test chains must state their schedule and range
explicitly; they must not accidentally inherit Bitcoin mainnet behavior.

## 6. Context-Free API Solution

### 6.1 `CTransaction::GetValueOut()`

**RECOMMENDED:** replace the no-argument method with an explicit maximum:

```cpp
CAmount GetValueOut(CAmount max_money) const;
```

The implementation sums outputs and checks each value and each running sum
against `max_money`, using the same non-negative and upper-bound rules as today.
It throws `std::runtime_error("GetValueOut: value out of range")` on failure,
preserving the existing error behavior for an invalid transaction.

Update every caller:

- `Consensus::CheckTxInputs()` passes `money.max_money`.
- `ConnectBlock()` coinbase check passes `money.max_money`.
- Wallet fee calculations pass the wallet chain's maximum.
- Qt callers (when GUI is enabled) pass the chain maximum.
- Tests pass `MAX_MONEY` for the existing Bitcoin test and the FAIRBIT value for
  new tests.

Do not add `CChainParams` to `primitives/transaction.h`. A numeric maximum is
sufficient for the arithmetic/range check. Do not keep an implicit no-argument
default in chain-aware code; a required argument lets the compiler find missed
call sites.

`CalculateOutputValue()` in `primitives/transaction.h` is an unchecked raw sum
used for display or helper code. It must not replace validation checks unless a
checked wrapper is added. Keep validation checks explicit.

### 6.2 `CheckTransaction()`

**RECOMMENDED:** require monetary rules:

```cpp
bool CheckTransaction(const CTransaction& tx,
                      TxValidationState& state,
                      const Consensus::MonetaryRules& money);
```

Inside it:

- Reject negative outputs with `bad-txns-vout-negative`.
- Reject outputs above `money.max_money` with `bad-txns-vout-toolarge`.
- Reject an output total outside `money.MoneyRange()` with
  `bad-txns-txouttotal-toolarge`.
- Keep check order, error strings, duplicate-input checks and coinbase rules
  unchanged.

Callers:

- `MemPoolAccept::PreChecks()` uses the active chainstate's consensus rules.
- `CheckBlock()` derives rules from its existing `consensusParams`.
- Kernel block validation derives rules from the `btck_ConsensusParams` it
  already receives.
- Tests pass explicit Bitcoin or FAIRBIT rules.

Do not leave a two-argument overload in production consensus code. A convenience
two-argument overload is allowed only if clearly named as Bitcoin-only; the
recommended design updates callers explicitly so a missed FAIRBIT site cannot
silently enforce 21 million.

### 6.3 `Consensus::CheckTxInputs()`

**RECOMMENDED:** add `const Consensus::MonetaryRules& money` and use it for:

- each input coin value check,
- the running input-value sum,
- `tx.GetValueOut(money.max_money)`,
- fee range validation.

Update every caller to pass the selected chain's rules:

- mempool transaction checks use the active chainstate's rules;
- `ConnectBlock()` uses the block's chain rules;
- `CTxMemPool::check()` receives rules from its caller instead of reading a
  global constant.

Preserve the check order and reject reasons. Amount conservation and the coinbase
upper bound `coinbase_out <= fees + subsidy` stay unchanged.

### 6.4 Kernel API

`btck_ChainParameters` already wraps the same `Consensus::Params` and
`btck_block_check` already receives `btck_ConsensusParams`. Once `Params` carries
the monetary fields, block check can use the correct chain rules without a new
parameter.

`btck_transaction_check(const btck_Transaction*, btck_TxValidationState*)` has no
consensus parameter. **PROPOSED:** add an additive C API:

```c
int btck_transaction_check_with_consensus_params(
    const btck_Transaction* tx,
    const btck_ConsensusParams* consensus_params,
    btck_TxValidationState* validation_state);
```

Keep the old function as a documented Bitcoin-default compatibility entry point,
or version it if the owner prefers an ABI break. Update the C++ wrapper with an
explicit overload taking `ConsensusParamsView`. Document that FAIRBIT kernel
consumers must pass consensus parameters. Do not make the old function silently
apply FAIRBIT rules to Bitcoin data.

### 6.5 `MoneyRange()` and `MAX_MONEY`

**RECOMMENDED:** keep the existing global definitions unchanged in
`src/consensus/amount.h`:

```cpp
inline constexpr CAmount MAX_MONEY{21'000'000 * COIN};
inline bool MoneyRange(const CAmount& nValue) { ... }
```

They remain Bitcoin defaults and compatibility helpers. Chain-aware code uses
`money.MoneyRange(value)` or `money.max_money`. A source review and test rule
must confirm that no FAIRBIT consensus path calls the global helpers.

Do not change the global value to `210'000'000 * COIN`.

### 6.6 Missing-value and infinity sentinels

Several non-consensus sites use `MAX_MONEY` as a sentinel, not as a money limit.
These sites must be decoupled so a valid FAIRBIT amount is not confused with a
missing value:

- `src/script/sign.cpp` uses `amount == MAX_MONEY` to detect a missing input
  amount and calls global `MoneyRange(amount)` for SegWit signing.
- `src/wallet/coinselection.cpp`, `src/wallet/spend.h` and
  `src/wallet/spend.cpp` use `MAX_MONEY` as an "infinity" or default bound.
- `src/rpc/blockchain.cpp` uses `MAX_MONEY` as an unset min-fee sentinel.
- `src/node/mining_types.h` uses `MAX_MONEY` as a disabled fee-threshold sentinel.
- `src/net_processing.cpp` uses `MAX_MONEY` for fee-filter defaults.
- `src/rpc/rawtransaction_util.cpp` and `src/bitcoin-tx.cpp` use `MAX_MONEY` as a
  special signing amount.

**PROPOSED:** use `std::optional<CAmount>`, an explicit boolean, or
`std::numeric_limits<CAmount>::max()` for non-monetary sentinels. For
context-free signing, check only that the amount is non-negative and safely
representable; enforce the chain's consensus maximum at chain-aware validation
boundaries. A valid 21,000,000 FBT input must not look like "missing".

## 7. Chain Selection Design

**PROPOSED, subject to owner approval. No identity values are chosen here.**

### 7.1 Chain identity separation

Keep these layers separate:

| Layer | Examples | Status |
|---|---|---|
| Chain identity | `ChainType` enum and string name | PROPOSED names |
| Consensus parameters | `Consensus::Params` including monetary fields | Architecture proposed; values for FAIRBIT monetary fields approved |
| Monetary parameters | `MonetaryRules` view of consensus fields | Architecture recommended |
| Network transport | P2P magic, ports, seeds, user agent | UNRESOLVED; not chosen here |
| Genesis | timestamp, message, script, nonce, hash | UNRESOLVED; not chosen here |
| Address encoding | Base58 prefixes, Bech32 HRP, BIP44 coin type | UNRESOLVED; not chosen here |
| Wallet identity | datadir, config, wallet strings, key derivation | UNRESOLVED; not chosen here |

### 7.2 Proposed chain type

Add at least:

```cpp
enum class ChainType {
    MAIN, TESTNET, SIGNET, REGTEST, TESTNET4,
    FAIRBIT,          // PROPOSED production chain identity
    FAIRBIT_REGTEST,  // PROPOSED deterministic test chain
};
```

The exact names and whether a FAIRBIT testnet is needed are **UNRESOLVED**.
Creating these source changes is **NOT AUTHORIZED** in Phase D.0.

### 7.3 Startup selection

**PROPOSED:**

- Add `-chain=fairbit` support and document it in `LIST_CHAIN_NAMES`.
- `ChainTypeFromString()` and `ChainTypeToString()` map the new names.
- `CreateChainParams()` constructs FAIRBIT params.
- `CreateBaseChainParams()` supplies FAIRBIT datadir and RPC port after those
  values are owner-approved.
- `GetNetworkForMagic()` maps the approved FAIRBIT magic to `ChainType::FAIRBIT`.
- Add the new chain to argument parsing, config sections, `init.cpp` prebuilt
  parameter lists, CLI/utility switches, chainstate selection, kernel chain
  type mapping and tests.

Do not set FAIRBIT as the default chain for existing Bitcoin binaries in this
step. Changing the default production network for FAIRBIT-branded binaries is a
separate owner decision. Until then, `main` stays the default.

### 7.4 Test and development selection

**PROPOSED:** provide a distinct deterministic FAIRBIT test chain
(`ChainType::FAIRBIT_REGTEST`) with its own identity and test-only parameters.
It must not reuse Bitcoin regtest magic, ports, prefixes or genesis. Use it for
unit/functional tests that need cheap blocks and a known genesis.

Existing Bitcoin unit and functional tests continue to select Bitcoin chain
types. FAIRBIT tests select a FAIRBIT chain explicitly. Tests must not depend on
the process default or on mutating the global `MAX_MONEY`.

A production `ChainType::FAIRBIT` cannot be finalized until genesis and network
identity values are approved. A test-only chain can be used earlier, but creating
it still requires separate implementation authorization.

## 8. Consensus Call-Path Changes

Detailed map: `PHASE_D0_MONETARY_CALL_PATH_MAP.md`.

Summary of required changes:

| Location | Current issue | Proposed change |
|---|---|---|
| `src/consensus/amount.h` | Global `MAX_MONEY` used everywhere | Keep unchanged for Bitcoin; add `MonetaryRules` in new header |
| `src/consensus/params.h` | No range/subsidy fields | Add `nMaxMoney`, `nInitialSubsidy`, `subsidy_schedule`; keep interval; add `GetMonetaryRules()` |
| `src/validation.cpp` `GetBlockSubsidy()` | Hardcodes 50 COIN and Bitcoin height formula | Read `MonetaryRules::GetSubsidy()` with Bitcoin default preserving behavior |
| `src/consensus/tx_check.cpp` | Global range, no chain context | Require `MonetaryRules`; use its range |
| `src/consensus/tx_verify.cpp` | Global range, no chain context | Require `MonetaryRules`; pass max to `GetValueOut` |
| `src/primitives/transaction.cpp` | `GetValueOut()` uses global limit | Add explicit `max_money` argument |
| `src/validation.cpp` `CheckBlock()` | Calls context-free `CheckTransaction()` | Pass rules derived from existing `consensusParams` |
| `src/validation.cpp` `MemPoolAccept::PreChecks()` | Calls context-free check and `CheckTxInputs()` | Pass active chainstate's rules |
| `src/validation.cpp` `ConnectBlock()` | Calls `CheckTxInputs()`, global fee check, no-arg `GetValueOut()` | Pass chain rules to all three |
| `src/validation.cpp` snapshot load | Global `MoneyRange` on loaded UTXO values | Use selected chain's rules |
| `src/txmempool.cpp` `check()` | Calls `CheckTxInputs()` without chain context | Pass rules from caller |
| `src/node/miner.cpp` | Calls `GetBlockSubsidy()` | Same function becomes chain-aware; verify coinbase value |
| `src/kernel/bitcoinkernel.cpp` | Transaction check has no chain params | Add consensus-parameter transaction check API; block check already has params |
| `src/index/coinstatsindex.cpp` | Uses `Params()` and `GetBlockSubsidy()` | Confirm selected chain rules and exact integer accounting |

The coinbase rule `coinbase_out <= fees + subsidy` stays unchanged. `ConnectBlock()`
continues to accumulate fees with a range check. `nFees + subsidy` remains bounded
because `nFees <= max_money` and the largest subsidy is 100 FBT; it cannot
overflow `int64_t` under the approved limits. The coinbase output itself must
still pass `CheckTransaction()` with the chain maximum.

## 9. Non-Consensus Monetary Consumers

These paths do not define consensus, but they must handle FAIRBIT values
correctly and must not inherit Bitcoin's 21,000,000 limit by accident.

- **Mempool:** use the active chainstate's rules for standardness, fee checks and
  acceptance. A transaction valid on FAIRBIT must not be rejected by an implicit
  Bitcoin range check.
- **Wallet:** pass the selected chain's `MonetaryRules` through
  `interfaces::Chain` or the wallet constructor. `CWallet` currently has a chain
  interface; add a small accessor rather than a global `Params()` call.
  Wallet receive/debit/change checks, fee calculations and coin selection must
  use the chain maximum or decoupled sentinels.
- **RPC:** handlers have chain context. `AmountFromValue()` and similar parsers
  should take an explicit `MonetaryRules` (or maximum) at the RPC boundary.
  `ValueFromAmount()` already uses integer division and 8 decimals and supports
  210,000,000.00000000. Parse syntax separately from chain-range checks where
  arguments are read before chain selection.
- **Fee policy and fee filter:** fee rates are non-consensus. Audit 64-bit
  multiplication and sentinel use at the new range. Do not tie fee-filter
  defaults to whether the chain is Bitcoin or FAIRBIT unless required.
- **Compression:** `CompressAmount()`/`DecompressAmount()` work on `uint64_t`
  values. Update the documented precondition to the selected chain maximum and
  test round trips at both 21,000,000 and 210,000,000 FBT boundaries.
- **PSBT:** `AnalyzePSBT()` has no chain parameter today. Add an explicit
  monetary-rules argument or a chain-aware wrapper; do not leave the global
  limit in a FAIRBIT path.
- **Decode/transaction tools:** `core_io.cpp`, `rpc/rawtransaction.cpp` and
  `bitcoin-tx.cpp` must either receive chain rules or clearly document Bitcoin
  default behavior. Avoid silent truncation or rejection of FAIRBIT amounts.
- **Signing:** `script/sign.cpp` must not use the consensus maximum as a
  missing-amount sentinel. Use an explicit optional amount and a representable
  arithmetic check.
- **Database, serialization and IPC:** `CAmount` stays `int64_t`, so database
  width does not change. UTXO/undo data and snapshot loading must use chain
  rules. IPC capnp assertions must be audited if IPC is enabled; keeping the
  global constant unchanged avoids an accidental Bitcoin change.
- **GUI:** disabled in the current build. It uses `MAX_MONEY` for display range;
  audit when GUI builds are enabled.
- **ABI/API:** no change to CAmount width, transaction wire format, block wire
  format or cryptocurrency unit precision.

## 10. Bitcoin Preservation Strategy

**RECOMMENDED.**

1. Keep all existing Bitcoin chain parameter definitions unchanged.
2. Keep `MAX_MONEY = 21,000,000 * COIN` and global `MoneyRange()` semantics
   unchanged.
3. Keep the Bitcoin branch of `GetBlockSubsidy()` mathematically identical to
   upstream, including height 0 = 50 COIN and halving at `height / interval`.
4. Add new `Consensus::Params` fields with Bitcoin defaults so existing tests
   that build a `Params` object and set only the interval still get Bitcoin
   behavior.
5. Keep upstream Bitcoin unit/functional tests on Bitcoin chain types. Update
   call sites only where a new explicit parameter is required; do not weaken
   assertions. For example, `transaction_tests` still checks that `GetValueOut`
   throws above the Bitcoin limit by passing `MAX_MONEY` explicitly.
6. Add FAIRBIT tests separately. Do not make shared tests pass by relaxing
   Bitcoin coverage.
7. Keep Bitcoin-specific values (50 BTC, 210,000, 21,000,000, Bitcoin genesis,
   Bitcoin magic) out of FAIRBIT chain definitions.
8. Avoid broad renames or global replacement. Prefer small explicit interfaces:
   `MonetaryRules` at validation boundaries and `CAmount max_money` in
   transaction primitives.
9. Future upstream merges should be manageable because the diff is concentrated
   in monetary fields, explicit parameters and new tests, not a rewrite of
   Bitcoin consensus code.

### 10.1 Upstream merge risk controls

- Do not pass `CChainParams` into `primitives/transaction.*`.
- Keep the existing Bitcoin formula in a clearly named Bitcoin schedule branch.
- Keep upstream test intent; add direct `MAX_MONEY` arguments where needed.
- Avoid changing unrelated policy constants or global `MAX_MONEY`.
- Document every changed upstream function in the implementation audit before
  merging.

## 11. Security and Failure Risk Register

| Risk | Severity | Trigger | Consequence | Mitigation | Verification |
|---|---|---|---|---|---|
| Wrong chain rules used | Critical | Global `Params()` or default rules in a context with multiple chainstates/tests | One chain validates with another chain's monetary limit | Pass rules explicitly; no default in consensus APIs; no global in primitives | Unit tests switching chains; review of call sites |
| Global `MAX_MONEY` leaks into FAIRBIT consensus | Critical | Missed context-free call in `CheckTransaction`, `CheckTxInputs`, `GetValueOut`, snapshot or mempool check | FAIRBIT outputs above 21M FBT rejected or other chains accept too much if global changed | Keep global at Bitcoin value; require explicit rules in consensus paths; source audit | Boundary tests at 21M/210M; grep/static audit; cross-chain tests |
| Silent default hides a missed call | High | Optional/default monetary argument compiled into consensus code | Bitcoin limit silently applied to FAIRBIT | Require explicit arguments; legacy Bitcoin-only helpers must be clearly named | Build plus code review; test with FAIRBIT max value |
| Subsidy era off-by-one | Critical | Wrong height convention or negative height handling | Issuance differs by 100 FBT or more; consensus split | Exact Interpretation A pseudocode; test every era boundary and height 0/negative | 74 vectors and independent Python comparison |
| Undefined shift or division | High | Negative height, interval <= 0, era >= 64 | Crash or undefined issuance | Check interval before division; check `height <= 0`; check `era >= 64` | Unit tests at 0, negative, INT_MAX, INT64_MAX |
| Integer overflow/underflow | High | Unchecked sums, signed/unsigned conversion, fee arithmetic at 210M | Wrong acceptance or crash | Enforce `max_money <= INT64_MAX/2`; check each addition; use existing checked patterns | Fuzz/boundary tests at `max_money`, `max_money+1`, two near-max outputs |
| Validation ordering or exception | High | `GetValueOut()` called before range checks on malformed transaction | Throw instead of clean validation state, or missed consensus rejection | Keep `CheckTransaction` before value extraction; explicit max argument; test invalid inputs | `transaction_tests`, `CheckTxInputs` tests with malformed tx |
| Mining/consensus disagreement | High | Miner uses different rules or stale global | Invalid coinbase or lost subsidy | Both use `GetBlockSubsidy` and chain rules; template tests | Functional mining tests at era boundaries |
| Wallet/consensus disagreement | High | Wallet uses 21M while node uses 210M | Wallet refuses balances or creates invalid outputs | Wallet chain interface supplies rules; sentinels decoupled | Wallet unit/integration tests at both bounds |
| Sentinel collision | Medium/High | Valid amount equals `MAX_MONEY`/sentinel in signing, coin selection or RPC | Amount misread as missing or fee boundary wrong | Use optional/boolean/numeric-limit sentinels | Unit tests around exact 21M and 210M values |
| Fee/fee-rate overflow | Medium | Large FAIRBIT fee multiplied by size in 64-bit code | Wrong fee policy or crash; non-consensus | Audit `CFeeRate`/`FeeFrac`; test at new maximum | `amount_tests`, policy/fee tests |
| Compression round-trip failure | Medium | Compressor precondition or algorithm over 210M range | UTXO/undo data corruption | Verify uint64 bounds; update precondition/comment; test boundaries | Compressor unit tests, UTXO/snapshot tests |
| Kernel API uses wrong/default rules | High | External consumer calls legacy transaction check on FAIRBIT data | Rejects/accepts with Bitcoin limit | Add explicit consensus-parameter API; document legacy as Bitcoin-only | Kernel tests with both chain types |
| Snapshot accepts out-of-range coin | High | Snapshot loader uses global `MoneyRange` | Invalid FAIRBIT UTXOs rejected or Bitcoin snapshot rule changed | Use selected chain rules in snapshot loader | AssumeUTXO/snapshot tests per chain |
| RPC amount parse/format mismatch | Medium | RPC uses global limit or truncates 210M string | User cannot create or see valid FAIRBIT amounts | Explicit rules at RPC boundary; integer formatting; parse tests | RPC tests at 210,000,000 and +1 satoshi |
| Bitcoin behavior changes accidentally | Critical | Global `MAX_MONEY` raised; Bitcoin chain uses FAIRBIT fields; default changed | Bitcoin consensus/tests change | Keep global and Bitcoin chain definitions unchanged; explicit chain selection | Full Bitcoin regression suite; diff review |
| Chain identity/network values invented | High | Developer fills placeholder magic/ports/genesis | Unusable or conflicting chain | No values chosen in D.0; separate owner approval gate | Architecture review before implementation |
| IPC/schema mismatch when enabled | Medium | Capnp schema/static assert tied to old global | IPC build failure or incompatible values | Keep global unchanged; audit schema; add chain-aware API if needed | IPC-enabled build/test later |
| Wrong-chain magic/params selection | High | New `ChainType` missing from a switch | Startup crash, wrong datadir/RPC, wrong consensus | Exhaustive enum switches; add new chain to all lookup tables; startup tests | Switch review, node startup tests, magic rejection tests |

No risk in this register is marked "accepted." Implementation must verify each
applicable row before activation.

## 12. Independent Architecture Review

Answers to the Phase D.0 review questions:

1. **Can FAIRBIT validate 210M FBT without changing Bitcoin's 21M BTC limit?**
   Yes, by keeping global `MAX_MONEY` unchanged and passing `MonetaryRules` with
   FAIRBIT's maximum to consensus validation. This is a design conclusion, not
   an implemented test result.
2. **Can every relevant validation path obtain the correct policy?** Yes, the
   identified consensus paths have chain context except the kernel transaction
   shorthand, which needs an explicit consensus-parameter API. The design covers
   every production `CheckTransaction`, `CheckTxInputs`, `GetValueOut`,
   `MoneyRange` and `GetBlockSubsidy` call found in the tree.
3. **Can context-free APIs operate safely?** Yes: pass an explicit numeric
   maximum to `GetValueOut`, keep raw arithmetic helpers separate from range
   validation, and use representational checks for context-free signing.
4. **Can Bitcoin retain its original behavior?** Yes, if the global constant,
   Bitcoin chain definitions, Bitcoin schedule branch and upstream tests remain
   intact. This must be verified in the later implementation.
5. **Can FAIRBIT mining and consensus agree exactly?** Yes, both call the same
   chain-aware `GetBlockSubsidy`; coinbase construction and `ConnectBlock` then
   use the same `nFees + subsidy` rule. This is not yet tested.
6. **Can wallets and RPC handle FAIRBIT monetary values?** Yes, if they receive
   chain rules and decouple non-consensus sentinels. Wallet and RPC work is not
   implemented here.
7. **Are all call sites accounted for?** The call-path map lists all production
   references found in the inspected tree, plus test sites that encode Bitcoin
   values. Some non-consensus helpers need explicit wrappers before they are
   complete.
8. **Are there hidden global constants?** Yes: `MAX_MONEY` is also used as a
   sentinel in several places, and the capnp static assert is tied to it. These
   are listed as risks, not assumed safe.
9. **Does the design create unnecessary dependencies?** No: `MonetaryRules` is a
   lightweight consensus value type; transaction primitives receive only a
   numeric maximum.
10. **Can future upstream merges remain manageable?** Yes, if changes remain
    narrowly scoped and upstream Bitcoin behavior and tests are preserved.

Uncertainties that remain for owner decision: exact new `ChainType` names, test
chain layout, whether the FAIRBIT production chain can be finalized before
genesis/network values are approved, IPv6/other enabled interfaces, and whether
the kernel C API should be additive or versioned.

## 13. Owner Decisions Required

The following are **UNRESOLVED** and must be approved before implementation:

1. Approve this architecture and the Option A+B hybrid recommendation.
2. Approve the `MonetaryRules` interface and explicit-parameter policy.
3. Approve the chain identity design: proposed `ChainType::FAIRBIT` and
   `ChainType::FAIRBIT_REGTEST` (or alternative names), and whether to add a
   FAIRBIT testnet.
4. Decide whether the FAIRBIT production chain can be developed with a
   test-only chain before final genesis/network identity values are approved.
5. Confirm that final production genesis, magic, ports, address prefixes, seeds
   and default-network selection remain separate approval gates.
6. Confirm the kernel API approach and whether IPC/GUI are in scope for the
   later monetary implementation.
7. Re-authorize Phase D.1 with a revised, narrow scope after this approval.

## 14. Non-Goals and Not Authorized in Phase D.0

No implementation was performed. This phase did **not**:

- modify `src/`, `test/`, `cmake/` or `CMakeLists.txt`;
- add `ChainType::FAIRBIT` or any FAIRBIT chain parameters;
- change `MAX_MONEY`, `MoneyRange()`, `GetBlockSubsidy()`, `CheckTransaction()`,
  `CheckTxInputs()`, `GetValueOut()` or any wallet/RPC/mining code;
- implement ASERT, genesis, network magic, ports, address prefixes, BIP44 coin
  type, seeds, activation rules, serialization or proof-of-work changes;
- run builds or tests (no source changed);
- commit, stage, push, rebase, reset, clean or delete files.

## 15. References

- `fairbit-docs/PHASE_D0_ARCHITECTURE_OPTIONS.md`
- `fairbit-docs/PHASE_D0_MONETARY_CALL_PATH_MAP.md`
- `fairbit-docs/PHASE_D0_IMPLEMENTATION_ROADMAP.md`
- `fairbit-docs/PHASE_C_CONSENSUS_SPECIFICATION.md`
- `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`
- `fairbit-docs/PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md`
- `fairbit-docs/PHASE_D1_MONETARY_IMPLEMENTATION_REPORT.md`
- Source baseline: Bitcoin Core v32.1 `f0de87f040621468b956f01f526a43a010310501`
  on branch `fairbit` at `f0ab1465925dae3a0bac3953e0a67793571cd4d0`.
