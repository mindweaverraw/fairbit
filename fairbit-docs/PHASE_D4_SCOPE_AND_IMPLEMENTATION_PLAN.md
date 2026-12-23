# FAIRBIT — PHASE D.4: ROADMAP REVIEW, SCOPE DEFINITION & IMPLEMENTATION READINESS

Date: 2026-12-18
Mode: planning and inspection only. No implementation was performed.
Working directory: `/home/fairbitdev/projects/fairbit`

This report is the only file created or modified by this task.

## 1. Executive Summary

**Readiness decision: BLOCKED.**

The repository contains no official definition of Phase D.4. The authoritative
implementation roadmap (`fairbit-docs/PHASE_D0_IMPLEMENTATION_ROADMAP.md`) ends at
**Stage R7 — Independent Audit and Freeze**. The string "D.4" appears only in
earlier reports that say Phase D.4 was not started, and in the D.3.1A readiness
gate. No document states a D.4 title, objective, requirement list, deliverable or
acceptance criterion.

Because no mandatory D.4 requirements exist, a D.4 implementation plan cannot be
derived without inventing requirements. The roadmap forbids that: its Stage R7
and Section 6 list ASERT, genesis generation, network identity and activation as
work that needs separate owner authorization.

The verification evidence from D.3.1 and D.3.1A is consistent with the
repository. The monetary layer is implemented and tested. Ten owner decisions and
document conflicts remain open before any post-R7 work can be authorized.

This report records what the documents actually say, maps the candidate post-R7
work areas to source files for planning use, defines verification and safety
requirements, and lists the decisions the owner must make to define D.4.

## 2. Repository Identity

| Item | Verified value |
|---|---|
| `pwd -P` | `/home/fairbitdev/projects/fairbit` |
| `git rev-parse --show-toplevel` | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin remote | `https://github.com/mindweaverraw/fairbit.git` |
| Working-tree status | 137 entries: 82 modified tracked (` M`), 55 untracked (`??`), 0 staged |
| `git diff --stat` | 82 files changed, 678 insertions(+), 189 deletions(-) |
| `git diff --cached` | empty |
| `git diff --check` | exit 0 |
| Build binaries present | `test_bitcoin`, `bitcoind`, `bitcoin-cli`, `bitcoin-tx`, `bitcoin-wallet` |
| CMake config | `RelWithDebInfo`, `BUILD_TESTS=ON`, `ENABLE_WALLET=ON`, `ENABLE_IPC=OFF` |
| CTest entries configured now | 160 (per `ctest --test-dir build -N`) |
| Zero-byte root file `5` | present, untouched |

Identity matches the expected values. No file was changed except the creation of
this report.

## 3. Roadmap Documents Inspected

All files under `fairbit-docs/` were listed. The following were read or searched:

| Document | Relevant content |
|---|---|
| `fairbit-docs/PHASE_D0_IMPLEMENTATION_ROADMAP.md` | Stage sequence R0–R7, gates, file scope, test plan, safety gates, non-goals |
| `fairbit-docs/PHASE_D0_CHAIN_AWARE_MONETARY_ARCHITECTURE.md` | Sections 2, 7, 11, 12, 13, 14, 15: requirements, chain selection, risk register, owner decisions, non-goals |
| `fairbit-docs/PHASE_D0_ARCHITECTURE_OPTIONS.md` | Section 7 (Hybrid A+B), Section 9 (unresolved items) |
| `fairbit-docs/PHASE_D0_MONETARY_CALL_PATH_MAP.md` | Call-path map used for the file impact map |
| `fairbit-docs/PHASE_C_CONSENSUS_SPECIFICATION.md` | Approved and proposed consensus design |
| `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md` | Schedule 1 approval record (100 FBT / 1,050,000 / 60 s) |
| `fairbit-docs/PHASE_C_ASERT_ANALYSIS.md` | ASERT design, test vectors, Section 13 unresolved decisions |
| `fairbit-docs/PHASE_C_GENESIS_DESIGN.md` | Genesis proposal and Section 6/7 unfinalized items |
| `fairbit-docs/PHASE_C_NETWORK_PARAMETERS.md` | Proposed production identity and Section 6 owner approval list |
| `fairbit-docs/PHASE_C_TEST_STRATEGY.md` | Test matrix (referenced) |
| `fairbit-docs/PHASE_D1_MONETARY_IMPLEMENTATION_REPORT.md` | D.1 implementation and remaining identity blocker |
| `fairbit-docs/PHASE_D1_REMAINING_BLOCKERS.md` | Owner decisions needed for a FAIRBIT chain |
| `fairbit-docs/PHASE_D2_IMPLEMENTATION_REPORT.md`, `PHASE_D2_TEST_RESULTS.md`, `PHASE_D2_REMAINING_BLOCKERS.md` | Provisional testnet/regtest identities, genesis, 500 FBT schedule |
| `fairbit-docs/PHASE_D3_IMPLEMENTATION_REPORT.md`, `PHASE_D3_REMAINING_BLOCKERS.md` | Chain-aware parsing, signing, overflow fixes, IPC blocked |
| `fairbit-docs/PHASE_D3_1_IMPLEMENTATION_REPORT.md`, `PHASE_D3_1_FINAL_CLOSURE_REPORT.md` | Monetary closure evidence |
| `fairbit-docs/PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md` | Preserved baseline and D.4 readiness conditions |
| `fairbit-docs/PHASE_D3_2_*`, `PHASE_D3_3_*` | Superseded intermediate reports |
| `fairbit-docs/BASELINE.md` | Upstream baseline, build configuration |
| `fairbit-docs/PHASE_D21_INDEPENDENT_AUDIT.md` | Prior independent audit (searched) |

Searches for `D.4`, `Phase D.4`, `stage R7`, `next stage` and `subsequent`
found no document that defines Phase D.4. The only matches are statements that
D.4 "has not started" or "was not started" in:
- `PHASE_D3_1_FINAL_CLOSURE_REPORT.md` (lines 29, 345, 385);
- `PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md` (lines 351–411);
- `PHASE_D3_2_IMPLEMENTATION_REPORT.md` (line 87);
- `PHASE_D3_3_IMPLEMENTATION_REPORT.md` (line 62);
- `PHASE_D3_3_REMAINING_BLOCKERS.md` (line 21).

## 4. Exact Official Phase D.4 Objectives

**No official Phase D.4 title, purpose, objective or acceptance criterion exists
in the repository.**

The authoritative roadmap, `fairbit-docs/PHASE_D0_IMPLEMENTATION_ROADMAP.md`,
defines these stages only:

| Stage | Heading |
|---|---|
| R0 | `### Stage R0 — Baseline and Approval Freeze` |
| R1 | `### Stage R1 — Monetary Rules Type and Bitcoin Defaults` |
| R2 | `### Stage R2 — Bitcoin-Preserving Subsidy Dispatch` |
| R3 | `### Stage R3 — Explicit Coin-Aware Messaging and Range APIs` |
| R4 | `### Stage R4 — FAIRBIT Chain Identity and Parameter Construction` |
| R5 | `### Stage R5 — Non-Consensus Monetary Consumers` |
| R6 | `### Stage R6 — Mining and Integration Validation` |
| R7 | `### Stage R7 — Independent Audit and Freeze` |

The roadmap stops after Stage R7. Stage R7 says:

> "Only after this gate should ASERT, genesis generation, network identity and
> activation work begin under separate authorization."

Section 5 (`## 5. Safety Gates and Stop Conditions`) and Section 6
(`## 6. Explicit Non-Goals for Monetary Implementation`) of the roadmap list
ASERT, genesis, network magic, ports, seeds, address prefixes, BIP44 coin type,
activation rules and default-chain changes as items that need separate approval.
Section 7 is titled `## 7. Completion Definition for a Future Phase D.1`.

The Stage sequence R0–R7 was delivered across the user's phases D.0–D.3.1.
The names do not map one-to-one. Stages R1–R6 correspond to D.1–D.3 work.
Stage R7 (independent audit, vector comparison, call-site audit, final git
state) was delivered by D.3.1 and D.3.1A.

**Missing information that must be supplied by the owner:**
1. The official Phase D.4 title and scope.
2. Whether D.4 is one of the post-R7 areas (ASERT, production genesis, network
   identity, activation, IPC, GUI, fuzz, wallet policy) or another subject.
3. Mandatory requirements and acceptance criteria for that scope.
4. Resolution of the open decisions and document conflicts in Section 15.

## 5. Mandatory Requirements

**No mandatory requirements are defined for Phase D.4.**

The only mandatory requirements that apply now are process requirements from the
existing roadmap and the user's standing rules:

| Source | Requirement |
|---|---|
| Roadmap Section 1 | Owner approval before any stage starts; preserve Phase B/C/D.0/D.1 documentation |
| Roadmap Stage R7 | Independent audit before post-R7 work |
| Roadmap Section 5 | Ten stop conditions, including no Bitcoin behaviour change, no Fairbit consensus path using global `MAX_MONEY`, no test weakening, no one-satoshi vector mismatch, no floating point in consensus math |
| Roadmap Section 6 | Explicit non-goals list |
| Architecture Section 13 | Owner decisions required before implementation |
| D.3.1A Section 6.5 | Working-tree preservation safeguards |

Until the owner defines D.4, these are preconditions, not D.4 requirements.

## 6. Dependency Analysis

### 6.1 Completed prerequisites
- Monetary rules type and Bitcoin defaults (`src/consensus/monetary.h`,
  `src/consensus/params.h`): implemented and tested (D.1, D.3.1).
- Bitcoin-preserving subsidy dispatch (`GetBlockSubsidy`): implemented and
  tested (D.1, D.3.1).
- Explicit coin-aware APIs (`CheckTransaction`, `CheckTxInputs`, `GetValueOut`):
  implemented and tested (D.1, D.2, D.3.1).
- Provisional Fairbit testnet and regtest chain identity and parameters:
  implemented (D.2).
- Chain-aware parsing, signing, overflow and fee-threshold work (D.3).
- Verified build artifacts and completed unit/consensus/functional runs for the
  provisional test chains (D.3.1).

### 6.2 Unresolved dependencies and decisions (not yet approved)
From `PHASE_C_*`, `PHASE_D1_REMAINING_BLOCKERS.md` and `PHASE_D2_REMAINING_BLOCKERS.md`:
1. Production genesis block fields, timestamp, message, output script, `nBits`,
   nonce rule, hash, and reproducibility procedure.
2. Production network identity: magic, P2P/RPC ports, datadir, config file,
   binary names, user agent, Base58/WIF/ext-key prefixes, Bech32 HRP, BIP44 coin
   type.
3. Production difficulty algorithm and parameters (ASERT proposed: 60 s spacing,
   7,200 s half-life, genesis anchor, division rule, clamps, test-net rule).
4. Production activation/deployment schedule.
5. Whether Fairbit becomes the default chain for branded binaries.
6. Seeds, checkpoints, assumevalid, minimum chainwork, assumeutxo metadata.
7. Security reporting channel and release policy.
8. Whether IPC, GUI and fuzz builds are in scope.
9. Whether the production subsidy schedule is 100 FBT / 1,050,000 (Phase C
   owner approval) or 500 FBT / 210,000 (D.2/D.3.1 provisional values). See
   Section 15.
10. Whether the production target spacing is 60 s (Phase C approval) or 600 s
    (D.3.1 locked phase values).

### 6.3 Verification dependencies
- IPC requires `capnp` tooling and a CMake configuration with `ENABLE_IPC=ON`.
  Neither exists now.
- GUI requires `BUILD_GUI=ON` and Qt; currently off.
- Fuzz targets require `BUILD_FUZZ_BINARY=ON`; currently off.
- Full CTest parity with D.2 requires building the auxiliary binaries listed in
  Section 14.

## 7. Technical Architecture Review

Current implemented state (verified by inspection):

| Area | State |
|---|---|
| Monetary rules | `src/consensus/monetary.h`: `SubsidySchedule`, `MonetaryRules`, `IsValid()`, `GetSubsidy()`, `BitcoinMonetaryRules()` |
| Consensus params | `src/consensus/params.h`: `nMaxMoney`, `nInitialSubsidy`, `subsidy_schedule`, `GetMonetaryRules()` |
| Chain types | `src/util/chaintype.h`: `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST`. No production `FAIRBIT` type |
| Fairbit chain params | `src/kernel/chainparams.cpp`: `FairbitTestNetParams` (line 692), `FairbitRegTestParams` (line 783); monetary fields at lines 698–701 and 791–794 |
| Fairbit monetary values | `nSubsidyHalvingInterval = 210'000`, `nMaxMoney = 210'000'000 * COIN`, `nInitialSubsidy = 500 * COIN`, `subsidy_schedule = FAIRBIT_ELIGIBLE_BLOCKS` |
| Fairbit difficulty | Testnet: Bitcoin-style retargeting, 14-day timespan, 600 s spacing, min-difficulty allowed. Regtest: 600 s spacing, 24 h timespan, no retargeting. No ASERT code exists (`grep -rn asert src/` finds none) |
| Genesis | Provisional testnet and regtest genesis blocks, coinbase value 0 |
| Consensus checks | `CheckTransaction`, `CheckTxInputs`, `GetValueOut(max_money)`, `ConnectBlock`, `CheckBlock` use chain rules |
| Non-consensus consumers | Wallet, RPC, PSBT, signing, miner, mempool, Qt source updated to chain rules or decoupled sentinels |
| Kernel API | Explicit consensus-parameter overload added; legacy overload documented as Bitcoin rules |
| IPC | `src/ipc/capnp/mining.capnp` and `src/ipc/test/ipc_tests.cpp` edited in source; `static_assert(ipc::capnp::messages::MAX_MONEY == MAX_MONEY)` still ties the schema to global `MAX_MONEY`; not built or run |
| Tests | `src/test/monetary_tests.cpp` (10 cases), `src/test/fairbit_tests.cpp` (5 cases), `feature_fairbit_regtest.py`, `feature_fairbit_testnet.py` |

Existing components that future work must reuse:
- `MonetaryRules` and `Consensus::Params::GetMonetaryRules()`.
- `GetBlockSubsidy()` delegation.
- Explicit-argument consensus APIs.
- `CChainParams::FairbitTestNet()` / `FairbitRegTest()` factories and
  `GetNetworkForMagic()` mapping in `src/kernel/chainparams.cpp`.
- Existing chain-selection plumbing in `src/util/chaintype.*`,
  `src/common/args.cpp`, `src/chainparamsbase.*`, `src/chainparams.cpp`,
  `src/init.cpp`, `src/bitcoin-cli.cpp`, `src/qt/*`, kernel chain params.

Existing code that must stay unchanged:
- Global `MAX_MONEY` and `MoneyRange()` in `src/consensus/amount.h`.
- Bitcoin chain parameters and Bitcoin schedule branch.
- Bitcoin genesis values and network identity.
- Existing Fairbit testnet/regtest monetary rules unless the owner approves a
  change.

## 8. Source-File Impact Map

No D.4 requirements exist, so this map is **planning reference only**. It maps
the candidate post-R7 roadmap areas to the files the roadmap, call-path map and
Phase C designs already identify. No file below is authorized for change.

### 8.1 ASERT difficulty (roadmap Section 6; `PHASE_C_ASERT_ANALYSIS.md`)
- Inspect: `src/pow.cpp`, `src/pow.h`, `src/validation.cpp` (`GetNextWorkRequired`
  path), `src/node/miner.cpp`, `src/rpc/mining.cpp`, `src/kernel/chainparams.*`,
  `src/consensus/params.h`, `fairbit-docs/research/asert_reference.py`.
- Likely modify (if authorized): difficulty calculation and chain parameters;
  new test file proposed in Phase C as `src/test/fairbit_asert_tests.cpp`.
- Must remain unchanged: Bitcoin retarget algorithm and Bitcoin chain params.

### 8.2 Production genesis and network identity (roadmap R4/R7 Section 6)
- Inspect: `src/kernel/chainparams.cpp`, `src/kernel/chainparams.h`,
  `src/util/chaintype.h/.cpp`, `src/common/args.cpp`, `src/chainparamsbase.*`,
  `src/chainparams.cpp`, `src/init.cpp`, `src/bitcoin-cli.cpp`,
  `src/kernel/bitcoinkernel.*`, `src/qt/*`, `src/test/util/setup_common.*`,
  `test/functional/test_framework/util.py`, `test/functional/test_runner.py`.
- Likely create/modify (if authorized): production `ChainType::FAIRBIT` and
  chain parameters, genesis builder, tests, reproducible genesis script.

### 8.3 Activation/deployment rules (roadmap Section 6)
- Inspect: `src/consensus/params.h`, `src/kernel/chainparams.cpp`,
  `src/deploymentstatus.*`, `src/versionbits.*`, `src/test/versionbits_tests.cpp`.

### 8.4 IPC (conditional, only if IPC is in scope)
- Inspect: `src/ipc/capnp/mining.capnp`, `src/ipc/test/ipc_tests.cpp`,
  `src/node/miner.cpp`, `src/node/interfaces.cpp`, `src/ipc/capnp/*.capnp`.
- Dependency: `capnp` compiler and `ENABLE_IPC=ON` build.

### 8.5 Non-consensus hardening candidates noted in prior reports
- Fee policy/networking: `src/net_processing.cpp`, `src/policy/feerate.*`,
  `src/util/feefrac.h`, wallet fee-config parsing.
- GUI (disabled build): `src/qt/*`.
- Fuzz: `src/test/fuzz/*` (`BUILD_FUZZ_BINARY=OFF`).
- Offline tool: `src/bitcoin-tx.cpp` (documented Bitcoin-limit default).

### 8.6 Files that must not change for any D.4 scope
- `src/consensus/amount.h` (global `MAX_MONEY`, `MoneyRange()`).
- Bitcoin sections of `src/kernel/chainparams.cpp` and Bitcoin chain types.
- Existing verified monetary code unless a defect is proven.

## 9. Work Packages in Execution Order

Because D.4 is undefined, every package below is **conditional or preparatory**.
No implementation package is authorized by this report.

### WP-0 — Scope definition and owner decision record (mandatory first step)
1. **Objective:** fix the official D.4 title, scope, mandatory requirements and
   acceptance criteria.
2. **Requirement:** roadmap Section 1 ("Each stage requires explicit owner
   authorization before it starts"); architecture Section 13.
3. **Inspect:** this report, `PHASE_D0_IMPLEMENTATION_ROADMAP.md`,
   `PHASE_D0_ARCHITECTURE_OPTIONS.md` Section 9.
4. **Create (later, by owner):** an approval record or phase prompt.
5. **Dependencies:** none.
6. **Approach:** owner selects one or more candidate areas and resolves the open
   questions in Section 15.
7. **Tests:** none.
8. **Completion criteria:** a written scope with measurable acceptance criteria
   exists. Until then, no code work starts.

### WP-1 — Pre-implementation baseline and toolchain check (conditional)
1. **Objective:** confirm the starting state and required tools.
2. **Requirement:** D.3.1A safeguards; roadmap R7 final git state.
3. **Inspect:** `git status --short`, `git diff --stat`, `git diff --check`,
   `build/CMakeCache.txt`, available binaries (`capnp`, Qt if needed).
4. **Modify:** none.
5. **Completion criteria:** baseline matches the record; each required tool is
   present or its absence is recorded as a blocker.

### WP-2 — ASERT difficulty implementation (conditional on owner approval)
1. **Objective:** implement the approved ASERT rule for Fairbit production
   chain, per `PHASE_C_ASERT_ANALYSIS.md`.
2. **Requirement:** Phase C proposal only; all ASERT parameters remain
   "Owner approval required" (Section 13 of that document).
3. **Inspect:** files in Section 8.1.
4. **Expected modify/create:** `src/pow.*`, `src/validation.cpp` difficulty
   path, `src/kernel/chainparams.cpp`, `src/consensus/params.h`, new ASERT
   tests. Exact list to be fixed in the D.4 authorization.
5. **Dependencies:** owner confirmation of spacing, half-life, `powLimit`,
   anchor convention, division rule, clamp rule, test-net rule; full official
   BCH vector files downloaded and cross-checked with a second implementation.
6. **Approach:** integer-only aserti3-2d matching the reference script; no
   floating point; preserve Bitcoin retarget path.
7. **Unit tests:** official BCH vectors (all runs); Fairbit vectors; target/bits
   round-trip; rounding and signed division toward zero; clamps; monotonicity;
   invalid headers.
8. **Functional tests:** wrong-`nBits` block rejection; fast/slow adjustment;
   reorg across difficulty branches; timestamp bounds; template `nBits`;
   testnet/regtest behavior.
9. **Regression tests:** Bitcoin `pow_tests`, validation and mining suites;
   full CTest.
10. **Security/consensus:** consensus-critical; any mismatch splits the chain.
    Stop if vectors differ by one bit or if a test is weakened.
11. **Completion:** owner-approved vectors pass exactly; Bitcoin unchanged;
    report with evidence.

### WP-3 — Production genesis and network identity (conditional)
1. **Objective:** add the approved production `ChainType::FAIRBIT` and params.
2. **Requirement:** roadmap R4/R7 Section 6; `PHASE_C_GENESIS_DESIGN.md` and
   `PHASE_C_NETWORK_PARAMETERS.md` sections "Owner Approval Required".
3. **Inspect:** files in Section 8.2.
4. **Expected modify/create:** chain type enum and switches, production chain
   params, genesis builder and reproducibility script, tests.
5. **Dependencies:** every identity value approved; genesis fields approved;
   schedule conflict resolved.
6. **Approach:** additive chain type; Bitcoin defaults unchanged; keep Bitcoin
   mainnet as default unless separately approved.
7. **Unit tests:** chain selection, genesis hash and merkle assertions,
   zero-value coinbase, magic/port/prefix/HRP round trips, kernel handle.
8. **Functional tests:** node startup at production genesis, address rejection
   across chains, magic rejection.
9. **Regression tests:** all Bitcoin unit tests and functional tests unchanged.
10. **Security:** invented identity values are a stop condition; magic/port
    collisions and wrong-chain selection are high risks.
11. **Completion:** approved values are documented, tests pass, no Bitcoin
    value changes.

### WP-4 — Activation and deployment rules (conditional)
1. **Objective:** implement owner-approved activation/deployment rules.
2. **Requirement:** roadmap Section 6; currently none approved.
3. **Inspect:** files in Section 8.3.
4. **Completion:** tests for each deployment state; Bitcoin deployments
   unchanged.

### WP-5 — Separate verification items (conditional or independent)
1. **IPC:** enable `capnp`, build and run IPC tests; approve a chain-aware
   schema decision for `MAX_MONEY` if Fairbit values cross IPC.
2. **Auxiliary CTest binaries:** build univalue test, fuzz discovery and
   secp256k1 exhaustive targets to restore full CTest parity.
3. **GUI/fuzz:** build and test only if in scope.
4. **Policy audit:** fee-rate arithmetic and wallet fee-config parsing at
   210,000,000 FBT, if in scope.

## 10. Build and Test Strategy

### 10.1 Build configuration sufficiency
The current build (`RelWithDebInfo`, `BUILD_TESTS=ON`, `ENABLE_WALLET=ON`,
`BUILD_GUI=OFF`, `ENABLE_IPC=OFF`) is sufficient for consensus, wallet, RPC and
mining work on Fairbit testnet/regtest. It is not sufficient for IPC, GUI or
fuzz work. It is also not sufficient for a fully green CTest run because five
auxiliary test binaries are not built.

### 10.2 Incremental targets
- After header or consensus edits: `make -j$(nproc) test_bitcoin`.
- Before functional tests: `make -j$(nproc) bitcoind bitcoin-cli`.
- After CLI/RPC/tool edits: also `bitcoin-tx` and `bitcoin-wallet`.
- Run from `build/`. Use the existing build directory; do not delete it.

### 10.3 Required test layers (per authorized work package)
1. **Unit:** affected Boost suites plus `monetary_tests` and `fairbit_tests`.
2. **Consensus regression:** `amount_tests`, `transaction_tests`,
   `validation_tests`, `validation_block_tests`, `validation_chainstate_tests`,
   `miner_tests`, `pow_tests`, `versionbits_tests`, `sighash_tests`.
3. **Bitcoin compatibility:** same suites with Bitcoin chain fixtures; Bitcoin
   subsidy/gensis/limit checks must pass unchanged.
4. **Functional:** `feature_fairbit_regtest.py` and `feature_fairbit_testnet.py`
   with `--configfile=build/test/config.ini`; add only tests for the authorized
   scope.
5. **Negative and boundary cases:** for monetary work, 21M and 210M, +1 satoshi,
   height 0/1, era boundaries, negative and extreme heights; for ASERT, the
   vectors and clamps in `PHASE_C_ASERT_ANALYSIS.md` Section 12; for identity,
   cross-chain rejection.
6. **Full CTest:** run `ctest --test-dir build -j8 --output-on-failure` when the
   package touches shared code. Record exact totals, including skipped and
   not-run entries. Do not report not-run or skipped tests as passed.

### 10.4 IPC plan (separate, only if D.4 requires it)
- Dependency: `capnp` compiler and headers not present in WSL; current
  `ENABLE_IPC=OFF`.
- Plan: in a separate build directory (not the existing `build/`), configure
  with `-DENABLE_IPC=ON`, build IPC targets and run `ipc_tests`. Do not change
  the existing build configuration during planning or without approval.
- If D.4 does not require IPC, record it as an outstanding verification item.

### 10.5 Evidence to retain
- Exact commands with exit codes.
- Build log, test logs, CTest summary counts.
- Directory for functional test temp data, removed after the run.
- `git status --short`, `git diff --stat`, `git diff --check` before and after.

## 11. Security and Consensus Risk Assessment

Only risks relevant to candidate post-R7 scopes are listed.

| Risk | Scope | Severity | Mitigation |
|---|---|---|---|
| ASERT formula mismatch (division rule, rounding, clamps) | Difficulty | Critical | Use the integer reference; official BCH vectors; independent second implementation; stop on any mismatch |
| Wrong spacing/half-life/anchor parameters | Difficulty | Critical | Owner approval record; constants in one place; vector tests |
| Test vectors unverified (Phase C notes full BCH files were not downloaded) | Difficulty | High | Download full official vector files and cross-check before freezing |
| Genesis constants invented or wrong | Identity | High | Owner-approved values only; reproducible script; hash and merkle assertions |
| Magic/port/prefix collisions with Bitcoin | Identity | High | Distinct values checked against Bitcoin; round-trip address tests |
| Production schedule conflict (100 vs 500 FBT; 1,050,000 vs 210,000; 60 s vs 600 s) | Monetary/identity | Critical | Owner must reconcile before any production param is coded |
| Bitcoin behaviour changed by new chain type or default switch | All | Critical | Keep Bitcoin chain types and defaults; full Bitcoin regression suite |
| `MAX_MONEY` / `MoneyRange()` changed or leaked into Fairbit consensus | Monetary | Critical | Roadmap stop condition; source audit and boundary tests |
| IPC schema static assert tied to `MAX_MONEY` | IPC | Medium | Keep global unchanged; decide chain-aware schema before enabling IPC |
| Existing uncommitted work overwritten or lost | Process | High | Working-tree safeguards in Section 12 |
| Build configuration drift (deleting or reconfiguring `build/`) | Process | Medium | Use the existing build directory; separate directory for any IPC build |
| Test coverage gap from 5 not-run CTest entries | Verification | Medium | Build auxiliary targets before claiming a full green suite |
| Fee arithmetic overflow at 210M FBT | Policy | Medium | Audit and boundary tests only if policy is in scope |

## 12. Working-Tree Protection Strategy

1. Preserve HEAD `f0ab1465925dae3a0bac3953e0a67793571cd4d0` and branch `fairbit`.
2. Never run `git reset`, `git clean`, `git stash`, `git checkout`, branch
   switch, rebase, cherry-pick, amend, commit, push, stage or unstage.
3. Do not delete, rename or overwrite existing files, including the zero-byte
   root file `5`, `fairbit-docs/` reports and `build/`.
4. Before any later phase: record `git status --short`, `git diff --stat`,
   `git diff --check`, `git diff --cached` and the list of untracked entries.
5. Record the exact files each phase creates or modifies; keep a list separate
   from the 82 pre-existing modified files.
6. Use `git diff --check` at the end of the phase; exit must be 0.
7. Retain build and test logs; report skipped and not-run tests honestly.
8. Document any departure from the approved plan in the phase report.
9. Do not create a backup, commit or stash in this planning task.
10. If a later change must touch a file from the existing modified set, identify
    that file explicitly in the authorization.

## 13. Objective Acceptance Criteria

No D.4 implementation acceptance criteria can be set until D.4 scope is defined.
The following measurable criteria apply to this planning gate and to any future
D.4 authorization:

| # | Requirement | Verification | Expected result | Evidence |
|---|---|---|---|---|
| AC-1 | Official D.4 scope exists | Read owner authorization or approval record | Title, scope, requirements and acceptance criteria are stated | File path or prompt record |
| AC-2 | Open questions resolved | Check Section 15 items against approval record | Each item is decided or explicitly deferred | Approval record |
| AC-3 | Baseline preserved | `git status --short`, `git diff --stat`, `git diff --cached`, `git diff --check` | 82 modified, 55 untracked before phase plus only authorized new files; nothing staged; diff check exit 0 | Command output |
| AC-4 | Scoped build passes | `make -j$(nproc) <targets>` | Exit 0 | Build log |
| AC-5 | Scoped unit tests pass | `./build/bin/test_bitcoin --run_test=<suites>` | Exit 0; all listed cases run | Test log |
| AC-6 | Bitcoin regression passes | Bitcoin suites and Bitcoin functional checks | Exit 0; Bitcoin genesis, subsidy and limit unchanged | Test log |
| AC-7 | Fairbit functional tests pass | `feature_fairbit_regtest.py`, `feature_fairbit_testnet.py` | Exit 0 and "Tests successful" | Test log |
| AC-8 | Consensus boundaries covered | Boundary and vector tests for the authorized scope | Exact matches; 0 mismatches | Test log |
| AC-9 | No test weakened | Diff review of test files | No deleted test, no weakened assertion | Diff excerpt |
| AC-10 | Global Bitcoin constants unchanged | `git diff src/consensus/amount.h`; source audit | No change to `MAX_MONEY` or `MoneyRange()` | Diff output |
| AC-11 | Full CTest result recorded | `ctest --test-dir build -j8 --output-on-failure` | Exact passed/failed/skipped/not-run counts reported | CTest log |
| AC-12 | No unauthorized changes | Compare phase file list with authorization | Only approved files changed or created | Status and diff |

## 14. Outstanding Limitations

1. **IPC not built or tested.** `ENABLE_IPC=OFF`; no `capnp` binary in WSL.
   `src/ipc/capnp/mining.capnp` and `src/ipc/test/ipc_tests.cpp` contain source
   edits that were never compiled. `static_assert(ipc::capnp::messages::MAX_MONEY
   == MAX_MONEY)` remains in `src/ipc/test/ipc_tests.cpp:29`.
2. **Five auxiliary CTest entries not run** in D.3.1: `univalue_test`,
   `univalue_object_test`, `noverify_tests_DISCOVERY_FAILURE`,
   `tests_DISCOVERY_FAILURE`, `secp256k1.exhaustive_tests`. The current CTest
   configuration lists 160 tests. D.2 reported 376 configured tests. The drop
   was not explained in D.3.1 or D.3.1A.
3. **`script_assets_tests` skipped** by the suite itself.
4. **Offline `bitcoin-tx`** keeps the Bitcoin monetary limit because it has no
   chain context. Documented limitation.
5. **GUI not built or tested.** `BUILD_GUI=OFF`.
6. **Fuzz targets not built or run.** `BUILD_FUZZ_BINARY=OFF`.
7. **No public network testing.** Fairbit testnet and regtest are isolated and
   have no public seeds.
8. **No production mainnet.** Only `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST`
   exist in `src/util/chaintype.h`. No production `FAIRBIT` chain type exists.
9. **No ASERT code.** `src/` contains no ASERT implementation.
10. **No functional test crosses a 210,000-block halving boundary** (D.2
    report).
11. **No external security audit** and no security reporting channel exists.
12. **Build environment limitation from D.3.3 is no longer present.** D.3.1
    built `test_bitcoin` with exit 0. Older D.3.2/D.3.3 reports that say the
    build could not complete are superseded.

## 15. Open Questions

1. What is the official Phase D.4 title and scope?
2. **Subsidy schedule conflict:** `PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`
   records owner approval of 100 FBT initial subsidy, 1,050,000-block halving,
   60 s target spacing, 34 nonzero eras, total 20,999,999,988,450,000 satoshis.
   D.2, D.3.1 and the D.3.1 locked parameters use 500 FBT, 210,000 blocks,
   600 s spacing, 36 nonzero eras, total 20,999,999,996,850,000 satoshis and
   call that schedule "provisional test-network configuration". Which applies
   to production, and which to testnet/regtest?
3. Which difficulty rule applies to production (ASERT vs Bitcoin retargeting)
   and with which parameters, anchor, clamps and test-network rule?
4. Is production genesis generation and network identity in D.4 scope?
5. Are IPC, GUI and fuzz in D.4 scope?
6. Should any production identity value use the Phase C proposals, or will the
   owner supply different values?
7. Will Fairbit become the default chain for branded binaries?
8. Should the 5 auxiliary CTest entries be built to restore full CTest parity?
9. Is the D.1–D.3.1 work to be committed before D.4? This report does not
   authorize a commit.
10. What is the disposition of the zero-byte root file `5`?
11. Which problem should be resolved first: the D.2 (376 tests) versus D.3.1
    (160 tests) difference in configured CTest entries?

## 16. Explicit Out-of-Scope Items

For this planning task:
- Any source, test, build-file or existing-report modification.
- Any commit, push, staging, reset, clean, stash, checkout, branch switch,
  rebase, cherry-pick or amend.
- Installing `capnp`, Qt or other tools.
- Changing CMake configuration.
- Starting D.4 implementation.

For any future D.4 unless the owner authorizes it explicitly:
- Raising or changing global `MAX_MONEY` or `MoneyRange()`.
- Changing Bitcoin consensus, chain parameters, genesis or default chain.
- Inventing network identity, genesis, difficulty or activation values.
- Reorganizing `fairbit-docs/`.
- Refactoring unrelated code.
- Deleting the zero-byte file `5`.

## 17. Final Readiness Recommendation

**BLOCKED.**

Reasons:
1. No official Phase D.4 definition exists in the repository. The
   authoritative roadmap ends at Stage R7 and requires separate authorization
   for ASERT, genesis, network identity and activation work.
2. Mandatory requirements, deliverables and acceptance criteria for D.4 cannot
   be derived without inventing them.
3. Multiple owner decisions are unresolved (Section 15), including a direct
   conflict between the Phase C approved monetary/difficulty values and the
   D.2/D.3.1 provisional values.
4. IPC is not a proven D.4 dependency, so it is recorded as an outstanding
   verification item rather than a blocker by itself. The same applies to the
   5 auxiliary CTest entries and the offline `bitcoin-tx` limit.

To change this decision to READY WITH CONDITIONS or READY:
- The owner must issue a D.4 scope with measurable acceptance criteria.
- The owner must resolve or explicitly defer the open questions in Section 15.
- The working-tree safeguards in Section 12 must remain in force.

This is a planning-only task. Phase D.4 was not implemented. No source code,
tests, build files or existing reports were changed. Work stops pending
explicit owner authorization.
