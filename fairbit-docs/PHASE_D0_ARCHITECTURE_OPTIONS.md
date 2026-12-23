# FAIRBIT — Phase D.0 Architecture Options Comparison

**Status:** Read-only evaluation and recommendation for owner review. No option is
implemented or approved.
**Date:** 2026-12-16
**Branch:** `fairbit` at `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Related architecture:** `PHASE_D0_CHAIN_AWARE_MONETARY_ARCHITECTURE.md`

## 1. Evaluation Basis

FAIRBIT must satisfy all of these at the same time:

- Bitcoin keeps its `21,000,000 * COIN` limit, `50 * COIN` initial subsidy,
  `210,000` halving interval and current validation behavior.
- FAIRBIT uses its owner-approved Schedule 1 and Interpretation A with
  `210,000,000 * COIN` maximum.
- A FAIRBIT transaction with an output above 21,000,000 FBT is valid on
  FAIRBIT and invalid on Bitcoin.
- Bitcoind and the kernel API must not silently use one chain's rules for
  another chain.
- The change should remain reviewable and mergeable with future Bitcoin Core
  updates.

The inspected tree has one global `MAX_MONEY`, one global `MoneyRange()`, and
context-free `CheckTransaction()`, `CTransaction::GetValueOut()` and
`CheckTxInputs()` call paths. This is the core constraint.

## 2. Option A — Dedicated FAIRBIT ChainType and Explicit Monetary Parameters

**Description:** Add a separate FAIRBIT chain type and chain parameters, with
explicit subsidy and maximum-money fields in `Consensus::Params`. Bitcoin chain
types keep their Bitcoin values. Chain-aware call sites read the selected
chain's parameters.

**Strengths:**

- Clear consensus isolation: one selected chain has one set of monetary rules.
- Bitcoin behavior can remain unchanged by preserving Bitcoin defaults.
- Chain parameters are already the natural place for consensus data.
- Testable: one test can construct Bitcoin and FAIRBIT parameter sets and compare
  acceptance boundaries.
- Scales to future FAIRBIT test chains without conditional logic scattered in
  validation.

**Weaknesses and open work:**

- Does not by itself solve APIs that do not receive chain context.
- Requires adding a chain type to the closed enum and every switch.
- Production FAIRBIT chain parameters cannot be finalized until genesis and
  network identity values are approved.

**Assessment:** Necessary foundation. Not sufficient alone.

## 3. Option B — Context-Aware Monetary Validation APIs

**Description:** Pass a lightweight monetary value or explicit maximum into
functions that currently use global `MAX_MONEY`:

- `CheckTransaction(tx, state, monetary_rules)`
- `Consensus::CheckTxInputs(..., monetary_rules, txfee)`
- `CTransaction::GetValueOut(CAmount max_money)`
- chain-aware `MoneyRange(value, rules)` or `rules.MoneyRange(value)`

**Strengths:**

- Makes the dependency explicit and reviewable.
- No dependency on the full `CChainParams` in low-level transaction primitives.
- Compiler catches callers that omit the required argument.
- Keeps the global Bitcoin constant available for legacy tests and tools.
- Can be tested per chain without process-global state.

**Weaknesses and open work:**

- Touches many call sites across consensus, mempool, wallet, RPC, kernel and
  tests.
- Requires careful handling of context-free signing and non-consensus sentinels.
- Some RPC/wallet helpers currently lack chain context and need a boundary
  parameter or accessor.

**Assessment:** Necessary companion to Option A. Recommended as a hybrid.

## 4. Option C — Shared Infrastructure with a Broader Universal Monetary Ceiling

**Description:** Raise a global internal representational ceiling to cover both
chains while requiring each chain's consensus validation to enforce its own
21,000,000 or 210,000,000 limit.

**Strengths:**

- Fewer parameter-threading changes.
- One constant could cover all internal arithmetic.
- Existing arithmetic range checks remain simple.

**Critical weaknesses:**

- `MAX_MONEY` is currently a consensus bound, not merely a type width.
  Raising it changes every context-free check unless every Bitcoin consensus
  path is also updated to a chain limit. A single missed path could accept a
  Bitcoin output above 21,000,000 BTC.
- It changes Bitcoin behavior in tests and NON-consensus consumers that assume
  `MAX_MONEY` is the consensus limit.
- It conflates two different concepts: what `int64_t` can represent and what a
  chain's consensus accepts.
- A global value cannot select 21M for Bitcoin and 210M for FAIRBIT.
- Existing Bitcoin tests and sentinel comparisons tied to `MAX_MONEY` would
  change meaning.

**Assessment:** Reject for consensus limits. A documented representational width
or a local arithmetic check may be used where a context-free helper only needs to
know whether an amount fits in the serialization width, but the global
`MAX_MONEY` must not be repurposed as the FAIRBIT consensus limit.

## 5. Option D — Separate FAIRBIT Monetary Validation Layer

**Description:** Keep Bitcoin's existing monetary functions unchanged and add a
parallel FAIRBIT-specific set of validation and subsidy functions.

**Strengths:**

- Bitcoin code is almost untouched.
- FAIRBIT rules can be written independently.

**Critical weaknesses:**

- Duplicates consensus logic for transaction checks, input checks, fee
  calculation, coinbase checks, mining and block validation.
- Two implementations can diverge on edge cases, error handling or ordering.
- Every upstream consensus fix would need to be copied to the FAIRBIT layer.
- Testing becomes harder because the same invalid transaction can follow
  different code paths.

**Assessment:** Reject. Duplicated consensus logic is a long-term divergence and
security risk.

## 6. Comparison Table

| Criterion | Option A | Option B | Option C | Option D |
|---|---|---|---|---|
| Consensus isolation | Strong: one chain, one param set | Strong when every path receives rules | Weak: global ceiling can leak | Weak to medium: separate code can diverge |
| Bitcoin compatibility | Strong if Bitcoin definitions stay unchanged | Strong if Bitcoin callers pass Bitcoin rules | Poor: global change affects context-free code/tests | Strong for untouched Bitcoin code, but maintenance risk |
| Code complexity | Medium: chain type plus switches | Medium: explicit parameters and callers | Low locally, high risk globally | High: duplicate validation |
| API changes | Adds chain fields/constructors | Changes central validation and primitive APIs | Changes one global constant and many tests | Adds parallel API surface |
| Testability | Good per chain | Good; explicit rules are easy to test | Poor for isolation; hidden leakage | Good only if both layers are tested against each other |
| Maintenance cost | Low to medium | Medium | High risk of subtle regressions | High duplication |
| Risk | Medium, manageable | Medium, manageable with required args | Unacceptable Bitcoin regression risk | High consensus divergence risk |
| Recommended | Yes, as foundation | Yes, as companion | No | No |

## 7. Selected Architecture: Hybrid A+B

**RECOMMENDED.**

Use Option A for chain identity and parameter selection, and Option B for
validation interfaces. Specifically:

1. Add explicit monetary fields to `Consensus::Params` with Bitcoin defaults.
2. Add a lightweight `Consensus::MonetaryRules` value created from those fields.
3. Add FAIRBIT as a separate chain type with its own chain parameters (identity
   values require separate approval).
4. Pass `MonetaryRules` to consensus validators and chain-aware consumers.
5. Pass only `CAmount max_money` to `CTransaction::GetValueOut()`.
6. Keep global `MAX_MONEY`/`MoneyRange()` unchanged for Bitcoin and legacy
   context-free code, and do not use them in FAIRBIT consensus paths.
7. Decouple non-consensus sentinels from the monetary maximum.
8. Keep the kernel API chain-aware by adding an explicit consensus-parameter
   transaction-check entry point; the existing block check already receives
   consensus parameters.

This is the least invasive design that still gives a clear consensus boundary.
It is not chosen because it has the fewest changed lines; it is chosen because
it keeps Bitcoin's behavior and FAIRBIT's rules independently selectable and
testable.

## 8. Why the Hybrid Is Safe Enough to Recommend

- The two limits remain separate values. No chain has to trust a global ceiling.
- Low-level primitives do not depend on the full chain parameter class.
- A missed argument in a consensus validation function is a compile error when
  the explicit argument is required.
- FAIRBIT production parameters are explicit, not derived from Bitcoin defaults
  by accident.
- Bitcoin tests can continue to pass Bitcoin rules explicitly, preserving their
  original assertions.
- Cross-chain isolation can be tested directly: the same transaction is checked
  with Bitcoin rules and with FAIRBIT rules.

## 9. Items Not Resolved by This Comparison

- Exact FAIRBIT `ChainType` names and whether a FAIRBIT testnet is included.
- Whether the new kernel C API is additive or a versioned breaking change.
- Whether IPC and GUI monetary handling are in the next implementation scope.
- All network identity, genesis, address, seed and activation decisions.
- Whether production FAIRBIT chain parameters can be developed before final
  genesis values, or only a test chain can be built first.

These remain **UNRESOLVED** and require owner decisions.
