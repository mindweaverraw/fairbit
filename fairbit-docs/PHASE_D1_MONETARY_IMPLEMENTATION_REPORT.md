# FAIRBIT — Phase D.1 Monetary Consensus Implementation Report

**Status:** **BLOCKED** at the mandatory Phase 1 architecture safety gate.
No Bitcoin Core source file, test file, or build file was modified.
**Date:** 2026-12-16
**Branch:** `fairbit`
**Baseline commit:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Upstream baseline:** Bitcoin Core v32.1 `f0de87f040621468b956f01f526a43a010310501`
**Authorization:** Owner-approved Phase D.1 scope, monetary issuance and
monetary-range handling only.

## 1. Executive Summary

Phase D.1 did not change source code. The mandatory architecture safety gate
in Phase 1 failed for the monetary-range part of the authorized work, so the
authorization requires a stop before any source modification.

The owner-approved Schedule 1 parameters and Interpretation A are recorded.
The existing Bitcoin Core v32.1 architecture can pass chain consensus
parameters to `GetBlockSubsidy()` and `ConnectBlock()`, but it cannot safely
identify a FAIRBIT chain at the transaction monetary-range call sites:

- No FAIRBIT `ChainType` or FAIRBIT `CChainParams` exists.
- `MAX_MONEY`, `MoneyRange()`, and the `CAmount` limit are compile-time global
  values. `CheckTransaction()`, `Consensus::CheckTxInputs()`, and
  `CTransaction::GetValueOut()` have no chain context.
- The kernel API also calls `CheckTransaction()` with no chain parameters.
- Wallet, RPC, policy, compression, fee filter, and miner policy paths use the
  same global `MAX_MONEY`.

Creating a FAIRBIT chain identity or a global monetary-limit change is outside
the authorized scope. A full chain-aware monetary-range implementation needs a
wider architecture change. Per Phase 1 sections 5.2 and 5.4 and Phase 3, the
work stops and reports the blocker instead of improvising.

**Final status: BLOCKED.**

## 2. Initial Git Baseline

Recorded in WSL2 Ubuntu 24.04 at `/home/fairbitdev/projects/fairbit` before any
inspection or edit. All commands exited with status 0.

| Item | Value |
|---|---|
| Working directory | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` (tracks `origin/fairbit`) |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Tracked changes | None |
| Staged changes | None |
| Untracked files | Only `fairbit-docs/` Phase B, Phase C docs and `fairbit-docs/research/` |
| `origin` | `https://github.com/mindweaverraw/fairbit.git` |
| `upstream` | `https://github.com/bitcoin/bitcoin.git` |

Existing Phase B and Phase C work was preserved. No previous agent work was
overwritten.

Phase C monetary deliverables inspected:

- `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`
- `fairbit-docs/PHASE_C_MONETARY_POLICY_ANALYSIS.md`
- `fairbit-docs/PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md`
- `fairbit-docs/PHASE_C_CONSENSUS_SPECIFICATION.md`
- `fairbit-docs/PHASE_C_TEST_STRATEGY.md`
- `fairbit-docs/research/monetary_simulation.py`
- `fairbit-docs/research/monetary_verification.py`
- `fairbit-docs/research/monetary_vectors.json`

The vector file is schema `fairbit-monetary-vectors-v1`, contains 74 boundary
subsidy vectors and 34 era rows, and matches the Interpretation A values now
approved by the owner. Its status field still records the earlier Phase C
wording (`owner_confirmation` required); the current owner authorization
resolves the height convention to Interpretation A.

## 3. Architecture Safety Assessment

### 3.1 What the existing architecture supports

- `Consensus::Params` (`src/consensus/params.h`) already carries
  `nSubsidyHalvingInterval` and is passed to `GetBlockSubsidy()`.
- `GetBlockSubsidy(int nHeight, const Consensus::Params&)` is called by:
  - `ConnectBlock()` coinbase check (`src/validation.cpp` line 2608),
  - mining template construction (`src/node/miner.cpp` line 189),
  - `getblockstats` (`src/rpc/blockchain.cpp` line 2221),
  - `coinstatsindex` (`src/index/coinstatsindex.cpp` line 110),
  - unit, fuzz, and benchmark helpers.
- The coinbase rule `coinbase_out <= nFees + GetBlockSubsidy(height, params)`
  needs no change for Schedule 1. Fees remain existing coins, not issuance.
- Chain-aware subsidy parameters could be added to `Consensus::Params` and
  read by `GetBlockSubsidy()` without changing Bitcoin defaults.

### 3.2 What the architecture cannot support safely

- **No FAIRBIT chain selection exists.** `ChainType` in
  `src/util/chaintype.h` contains only `MAIN`, `TESTNET`, `SIGNET`,
  `REGTEST`, and `TESTNET4`. `CreateChainParams()` in `src/chainparams.cpp`
  has no FAIRBIT branch. Creating a FAIRBIT `ChainType` or network identity is
  explicitly unauthorized in Phase D.1.
- **No chain-aware monetary range exists.** `src/consensus/amount.h` defines
  one global `constexpr MAX_MONEY = 21,000,000 * COIN` and one global
  `MoneyRange()` function. `Consensus::Params` has no maximum-money field.
- **Consensus value checks lack chain context.**
  - `CheckTransaction()` (`src/consensus/tx_check.cpp`) uses global
    `MAX_MONEY` and `MoneyRange()` directly and takes no chain parameter.
    `CheckBlock()` has `consensusParams` but calls `CheckTransaction()` without
    passing any monetary limit.
  - `Consensus::CheckTxInputs()` (`src/consensus/tx_verify.cpp`) uses global
    `MoneyRange()` and takes no chain parameter.
  - `CTransaction::GetValueOut()` (`src/primitives/transaction.cpp`) uses
    global `MoneyRange()` and is called by `ConnectBlock()` for the coinbase
    limit. A FAIRBIT output above 21,000,000 FBT would throw there even if the
    subsidy were correct.
  - The kernel wrapper `btck_Transaction` / `btck_block_check()` exposes
    context-free `CheckTransaction()` and takes no monetary-range parameter.
- **Non-consensus paths share the global constant.** Wallet (`src/wallet/`),
  RPC (`src/rpc/`, `src/core_io.cpp`, `src/util/moneystr.cpp`), fee rate and
  fee filter (`src/policy/`, `src/net_processing.cpp`), compression
  (`src/compressor.h`), mining fee threshold (`src/node/mining_types.h`), GUI,
  and IPC use the same global `MAX_MONEY`.
- **Upstream tests encode the global value.**
  `src/test/feerounder_tests.cpp` hardcodes `MAX_MONEY` rounding to `9170997`;
  `src/test/validation_tests.cpp` hardcodes 50 COIN and Bitcoin's total;
  functional framework constants also use 21,000,000 BTC.

### 3.3 Gate result

The gate fails because the architecture cannot safely identify a FAIRBIT chain
at the monetary-range validation call sites, and the only way to do it safely
is a wider architecture change that is not authorized. A subsidy-only change
would not produce valid FAIRBIT monetary validation: `CheckTransaction()` and
`GetValueOut()` would still enforce the Bitcoin 21,000,000 limit, and no
production chain could select FAIRBIT parameters.

## 4. Chain-Aware Monetary Design (Assessment Only, Not Implemented)

The minimum clean direction identified by inspection is:

1. Add explicit consensus monetary fields, preserving Bitcoin defaults:
   - initial subsidy (default 50 COIN),
   - halving interval (already exists),
   - maximum monetary range (default 21,000,000 COIN),
   - explicit subsidy height convention or schedule identifier.
2. Make `GetBlockSubsidy()` use the selected chain parameters.
3. Thread the selected chain's maximum monetary range into transaction value
   checking and fee/input accumulation.
4. Keep the upstream coinbase rule and fee treatment unchanged.
5. Keep Bitcoin chain definitions and defaults unchanged.
6. Select FAIRBIT parameters through an owner-approved FAIRBIT chain
   definition, which is not part of Phase D.1.

No such code was written because steps 1, 3, and 6 exceed the Phase D.1
authorization or require a wider architectural decision.

## 5. Files Modified and Reasons

No files under `src/`, `test/`, `cmake/`, or `CMakeLists.txt` were modified.

Documentation-only changes:

| File | Change | Reason |
|---|---|---|
| `fairbit-docs/PHASE_D1_MONETARY_IMPLEMENTATION_REPORT.md` | Created | Required Phase D.1 report and blocker record |
| `fairbit-docs/PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md` | Appended Phase D.1 gate status | Record which audit risks are resolved (none) and which remain open |

No source file, test file, build file, genesis file, network parameter, ASERT
file, or research script was modified, staged, or deleted.

## 6. Subsidy Implementation

NOT IMPLEMENTED — blocked by the Phase 1 gate.

Approved logical target, recorded but not coded:

```text
subsidy(0) = 0
for height >= 1:
    era = (height - 1) / 1,050,000
    if era >= 64: return 0
    return 10,000,000,000 >> era
```

The existing `GetBlockSubsidy()` remains the unmodified Bitcoin Core v32.1
function:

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

## 7. Height-Boundary Verification

No C++ subsidy code was implemented, so no C++ boundary test was added or run.

Approved reference targets from the Phase C independent scripts and
`monetary_vectors.json` (Interpretation A, exact satoshis):

| Height | Expected subsidy (satoshis) |
|---:|---:|
| 0 | 0 |
| 1 | 10,000,000,000 |
| 1,049,999 | 10,000,000,000 |
| 1,050,000 | 10,000,000,000 |
| 1,050,001 | 5,000,000,000 |
| 2,099,999 | 5,000,000,000 |
| 2,100,000 | 5,000,000,000 |
| 2,100,001 | 2,500,000,000 |
| 34,650,001 | 1 |
| 35,700,000 | 1 |
| 35,700,001 | 0 |

Reference totals:

- Actual issuance: `20,999,999,988,450,000` satoshis
  (`209,999,999.8845` FBT).
- Residual unissued dust: `11,550,000` satoshis (`0.1155` FBT).
- Theoretical maximum: `21,000,000,000,000,000` satoshis
  (`210,000,000` FBT).

## 8. MAX_MONEY Implementation

NOT IMPLEMENTED — blocked.

The existing global `MAX_MONEY = 21,000,000 * COIN` is unchanged. The approved
FAIRBIT target `MAX_MONEY = 210,000,000 * COIN = 21,000,000,000,000,000`
satoshis was not added anywhere. No chain-aware range function was added.

The global value was not replaced because that would change Bitcoin behavior
and is expressly forbidden. A chain-aware replacement was not improvised
because it requires the wider architecture change described in section 3.

## 9. Bitcoin Preservation Verification

No source changed, so Bitcoin behavior is preserved by construction. This is a
static fact from the unchanged source tree, not a test result.

- Bitcoin chain definitions are unchanged.
- `GetBlockSubsidy()` is unchanged.
- `MAX_MONEY` is unchanged.
- Coinbase validation is unchanged.
- Transaction and fee checks are unchanged.
- No upstream tests were modified, weakened, deleted, or skipped.

Build and regression tests were NOT RUN because there was no source change to
validate and the gate forbids source modification.

## 10. Coinbase and Mining Consistency

Analysis only; no code changed.

- `ConnectBlock()` uses `nFees + GetBlockSubsidy(height, params)` unchanged.
- `miner.cpp` uses `nFees + GetBlockSubsidy(height, chainparams.GetConsensus())`
  unchanged.
- Both would agree automatically for any chain whose parameters are selected
  through `Consensus::Params`.
- This consistency is not usable until a FAIRBIT chain exists and the
  monetary-range architecture is approved.

## 11. Arithmetic and Overflow Review

No arithmetic code was changed. Existing reviewed facts:

- `CAmount` is `int64_t` (`src/consensus/amount.h`).
- Approved FAIRBIT maximum `21,000,000,000,000,000` is about 0.2277% of
  `INT64_MAX` (`9,223,372,036,854,775,807`), below `INT64_MAX / 2`.
- `CTransaction::GetValueOut()` and transaction/input accumulators use global
  `MoneyRange()`; this is the core blocker for chain-aware FAIRBIT values above
  21,000,000 FBT.
- `ConnectBlock()`'s `nFees + subsidy` is not explicitly checked by
  `MoneyRange()`, but fits safely for the proposed values. This remains a
  documentation/test item for a later authorized implementation.

## 12. Unit Tests Added

None. No test files were modified or created.

## 13. Regression Tests Executed

None. No build or test command was run.

Reason: the architecture safety gate failed before source modification, and
no code changed. The recorded Phase A baseline (`ctest` 374 tests, 100% pass,
1 skipped) was not re-run.

No test is reported as passed.

## 14. Build Results

NOT RUN.

No build was configured, changed, or executed. Build configuration was not
modified.

## 15. Independent Reference Comparison

No C++ implementation exists to compare. The Phase C independent Python
results and the 74 vectors in `fairbit-docs/research/monetary_vectors.json`
were inspected and match the owner-approved Interpretation A and Schedule 1
targets. Exact-satoshi comparison against C++ is NOT RUN because the C++ work
is blocked.

## 16. Documentation Changes

- Created this Phase D.1 report with the blocker record.
- Appended a Phase D.1 status section to
  `fairbit-docs/PHASE_C_MONETARY_IMPLEMENTATION_AUDIT.md`:
  - previously identified risks: unchanged,
  - risks resolved: none,
  - risks still open: all audit risks,
  - risks requiring later work: chain-aware monetary-range architecture and
    FAIRBIT chain definition.

No ASERT, genesis, network, or activation specification was changed.

## 17. Remaining Risks and Blockers

### Blocker report

1. **Missing architecture:**
   - No FAIRBIT chain type or chain parameters exist, and creating one is
     unauthorized in Phase D.1.
   - No per-chain monetary-range parameter exists. The monetary limit is a
     compile-time global constant used by consensus, transaction primitives,
     the kernel API, wallet, RPC, policy, and compression.
   - Transaction validation APIs (`CheckTransaction()`,
     `Consensus::CheckTxInputs()`, `CTransaction::GetValueOut()`) have no chain
     context.

2. **Why the monetary implementation cannot safely connect:**
   - Changing the global `MAX_MONEY` would change Bitcoin behavior and upstream
     tests, which is forbidden.
   - A subsidy-only change cannot validate FAIRBIT transactions above
     21,000,000 FBT because `CheckTransaction()` and `GetValueOut()` still use
     the Bitcoin global limit.
   - Chain-aware range validation needs signature/API changes across consensus,
     primitives, kernel, wallet, RPC, policy, and tests. That is a wider
     architecture change and must not be improvised.

3. **Minimal prerequisite:**
   - Owner approval of a chain-aware monetary architecture, for example:
     - explicit monetary fields in `Consensus::Params` (initial subsidy,
       halving interval, maximum monetary range, height convention), with
       Bitcoin defaults preserved; and
     - an approved way to identify FAIRBIT chain parameters (such as an
       approved FAIRBIT `ChainType` and chain definition in a separate
       prerequisite phase); and
     - explicit threading of the chain monetary limit into transaction value
       validation, with a documented decision for wallet, RPC, policy, kernel,
       and compressor handling.

4. **Additional owner decision required:**
   - Authorize creating the FAIRBIT chain type/identity, or approve an
     alternative chain-selection architecture.
   - Define the scope of FAIRBIT monetary-range enforcement: consensus only
     versus full node/wallet/RPC/policy handling.
   - Decide how upstream tests tied to the global `MAX_MONEY` are handled
     without weakening Bitcoin coverage.
   - Re-authorize Phase D.1 after the prerequisite architecture exists.

### Unresolved issues

- No C++ subsidy or range implementation exists.
- No FAIRBIT chain exists.
- No FAIRBIT coins or transactions can be validated with a 210,000,000 FBT
  range.
- All Phase C monetary risks remain open.

## 18. Final Git Status

Expected final state checked after the architecture review and documentation
changes:

| Item | Value |
|---|---|
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Tracked modifications | None under `src/`, `test/`, `cmake/`, or `CMakeLists.txt` |
| Staged changes | None |
| Untracked | Existing Phase B/C docs and research files, plus this report |
| Commits or pushes | None |

Exact final check is recorded in the final response.

## 19. Acceptance Checklist

- [ ] Repository baseline verified — PASS (recorded in section 2)
- [ ] Architecture safety gate passed — **FAIL (BLOCKED)**
- [ ] FAIRBIT chain-specific subsidy parameters implemented — NOT IMPLEMENTED (blocked)
- [ ] Interpretation A implemented exactly — NOT IMPLEMENTED (blocked)
- [ ] Genesis subsidy is zero — NOT IMPLEMENTED (blocked)
- [ ] First eligible block receives 100 FBT — NOT IMPLEMENTED (blocked)
- [ ] All halving boundaries correct — NOT IMPLEMENTED (blocked)
- [ ] Final nonzero subsidy equals one satoshi — NOT IMPLEMENTED (blocked)
- [ ] First zero-subsidy block correct — NOT IMPLEMENTED (blocked)
- [ ] Subsidy remains zero thereafter — NOT IMPLEMENTED (blocked)
- [ ] FAIRBIT monetary range implemented safely — NOT IMPLEMENTED (blocked)
- [x] Bitcoin monetary limit unchanged — PASS (source unchanged)
- [x] Bitcoin subsidy behavior unchanged — PASS (source unchanged)
- [ ] Coinbase validation agrees with subsidy calculation — NOT IMPLEMENTED (blocked)
- [ ] Mining reward agrees with consensus validation — NOT IMPLEMENTED (blocked)
- [x] Transaction fees are not counted as issuance — PASS (existing rule unchanged)
- [ ] Overflow-sensitive arithmetic reviewed for new range — NOT IMPLEMENTED (blocked)
- [ ] Monetary unit tests pass — NOT RUN (no implementation)
- [ ] Bitcoin monetary regression tests pass — NOT RUN (no source change)
- [ ] Independent Python comparison passes — NOT RUN (no C++ implementation)
- [ ] Relevant builds succeed — NOT RUN (no source change)
- [x] No test failures concealed — PASS (no tests run)
- [x] Documentation updated — PASS (report and audit status)
- [x] Independent second-pass review completed — PASS (self-review of gate decision; no code changes)
- [x] No unauthorized changes made — PASS
- [x] No commits or pushes made — PASS

## 20. Recommendation for Phase D.2

Do not start ASERT, genesis, network identity, activation rules, or any other
Phase D.2 work.

Before any further consensus coding, the owner should approve one of these
paths:

1. Authorize a prerequisite chain-selection and chain-aware monetary-range
   architecture (FAIRBIT chain definition plus per-chain monetary limit and
   signed API changes), then re-run Phase D.1.
2. Or narrow Phase D.1 to a subsidy-only deliverable with an explicit owner
   decision that FAIRBIT monetary-range enforcement remains blocked and that
   the deliverable is not a complete monetary policy implementation until the
   range architecture is approved.

The current authorization does not permit either prerequisite without a new
owner decision. Phase D.1 remains **BLOCKED**.

## 21. Phase D.0 Blocker-Resolution Reference (Added 2026-12-16)

This section is an additive reference. It does not rewrite or remove any
original Phase D.1 finding above. Phase D.1 remains **BLOCKED** until the owner
approves the architecture and issues a new implementation authorization.

The Phase D.0 read-only architecture work addresses the prerequisite in
section 20:

- `fairbit-docs/PHASE_D0_CHAIN_AWARE_MONETARY_ARCHITECTURE.md` — recommended
  chain-aware monetary architecture, proposed interfaces, security risks and
  Bitcoin preservation strategy.
- `fairbit-docs/PHASE_D0_ARCHITECTURE_OPTIONS.md` — comparison of Options A–D
  and the recommended hybrid Option A+B design.
- `fairbit-docs/PHASE_D0_MONETARY_CALL_PATH_MAP.md` — inspected source call
  paths, chain context, global-limit use and proposed changes.
- `fairbit-docs/PHASE_D0_IMPLEMENTATION_ROADMAP.md` — staged implementation
  plan, file scope, tests and safety gates.

No source file, test file, build file or consensus rule was changed by Phase
D.0. The original blocker remains in force until the owner reviews these
documents and authorizes a new, narrowly scoped implementation phase.

## 22. Phase D.1 Implementation Results (Added 2026-12-17)

This section is additive. Sections 1–21 remain the original blocker record.
The owner approved the hybrid Option A+B architecture and authorized controlled
monetary implementation. Phase D.1 monetary foundations are implemented and
tested; production FAIRBIT chain selection is still blocked at the explicit
network-identity boundary required by the authorization.

**Status:** PARTIALLY IMPLEMENTED — MONETARY FOUNDATION COMPLETE; FAIRBIT CHAIN
IDENTITY NOT ADDED. This is not yet a runnable FAIRBIT node.

### 22.1 Authorization and baseline

- Branch: `fairbit`
- Baseline HEAD: `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
- Baseline tracked files clean before edits; only expected untracked Phase
  B/C/D documents were present.
- No staging, commit, amend, rebase or push was performed.
- No production genesis, network magic, ports, address prefixes, seeds, BIP44
  coin type, default chain, activation rules or ASERT changes were made.

### 22.2 Implemented architecture

- Added `src/consensus/monetary.h` with `SubsidySchedule`, `MonetaryRules`,
  `MoneyRange()`, `IsValid()`, `GetSubsidy()`, and `BitcoinMonetaryRules()`.
- Added `nMaxMoney`, `nInitialSubsidy`, `subsidy_schedule` and
  `GetMonetaryRules()` to `Consensus::Params`, keeping Bitcoin defaults.
- Preserved global `MAX_MONEY = 21,000,000 * COIN` and global `MoneyRange()`.
- Routed `GetBlockSubsidy()` through chain monetary rules while preserving the
  Bitcoin schedule.
- Made `CheckTransaction()`, `Consensus::CheckTxInputs()` and
  `CTransaction::GetValueOut()` require explicit monetary rules/maximum.
- Updated mempool, block connection, fee accumulation, coinbase checks,
  snapshot coin-value validation, mempool self-check, wallet debit/credit,
  PSBT analysis, signing sentinels, coin-selection sentinels and chain-aware
  RPC amount parsing to use selected-chain rules or non-consensus sentinels.
- Added additive kernel C API
  `btck_transaction_check_with_consensus_params()` and C++ wrapper overload;
  legacy `btck_transaction_check()` explicitly applies Bitcoin rules.
- Implemented FAIRBIT Interpretation A subsidy in the monetary value type:
  subsidy(0) = 0; for height >= 1, era = (height - 1) / 1,050,000;
  subsidy = 100 * COIN >> era; zero for era >= 64. No floating point.
- Added `src/test/monetary_tests.cpp` and registered it in
  `src/test/CMakeLists.txt`; added explicit consensus-parameter kernel test.

Detailed signatures and callers: `PHASE_D1_MONETARY_API_CHANGES.md`.

### 22.3 Verification summary

- Built `test_bitcoin` successfully.
- Built `bitcoin-tx` successfully.
- Built `bitcoinkernel` and `test_kernel` successfully in an isolated temporary
  build with `BUILD_KERNEL_LIB=ON` and `BUILD_KERNEL_TEST=ON`.
- Passed focused suites: `monetary_tests`, `validation_tests`, `amount_tests`,
  `transaction_tests`, `rpc_tests`, `wallet_tests`, `mempool_tests`,
  `psbt_tests`, `script_tests`, `coinstatsindex_tests`, and `test_kernel`.
- Two initial failures were test-code defects (wrong 12.5 BTC literal and an
  invalid `CheckTxInputs()` precondition). Both were corrected; final runs
  passed. No production check was skipped or weakened.
- Full configured `ctest` result is recorded in `PHASE_D1_TEST_RESULTS.md`.

### 22.4 Remaining blockers

Production FAIRBIT chain creation remains blocked by unapproved owner
identity decisions listed in `PHASE_D1_REMAINING_BLOCKERS.md`. Because of the
Phase 4 stop condition, no FAIRBIT `ChainType`, chain parameters, genesis,
network constants or FAIRBIT integration tests were added. The code provides
and tests the chain-aware monetary layer without inventing production identity.

### 22.5 Final repository state

- Tracked changes are uncommitted modifications under `src/` only.
- New tracked-candidate source file: `src/consensus/monetary.h`.
- New test source: `src/test/monetary_tests.cpp`.
- Required Phase D.1 documents created/updated under `fairbit-docs/`.
- Nothing staged, committed or pushed.
- Exact final diff/status is recorded in the delivery response and
  `PHASE_D1_TEST_RESULTS.md`.
