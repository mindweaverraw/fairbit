# FAIRBIT — PHASE D.4A: CONSENSUS SPECIFICATION CONFLICT RESOLUTION & OWNER DECISION REGISTER

Date: 2026-12-18
Mode: documentation only. No source, test, build or existing report was changed.
Working directory: `/home/fairbitdev/projects/fairbit`

**Final implementation authorization status: BLOCKED.**

This register records facts from the repository. Recommendations are marked
"Recommendation". No value is approved by this document.

## 1. Executive Summary

Phase D.4 cannot be defined or implemented until the owner decides the open
protocol and scope questions recorded in this register.

Key findings:

1. **Monetary conflict.** The Phase C owner approval record approves 100 FBT
   initial subsidy, 1,050,000-block halving and 60-second spacing. The
   implemented and verified D.2/D.3.1 Fairbit testnet and regtest use 500 FBT,
   210,000 blocks and 600-second spacing, and the D.2 report calls that schedule
   "provisional test-network configuration". Both sets of values exist in the
   repository. No document reconciles them.
2. **Difficulty.** No ASERT code exists in `src/`. Fairbit testnet uses
   Bitcoin-style retargeting. ASERT parameters are still proposals.
3. **Production identity.** No production `ChainType::FAIRBIT` exists. Only
   `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST` exist. No production genesis and no
   production activation schedule exist.
4. **Build scope.** IPC is disabled and `capnp` is missing. GUI is off. Fuzz is
   off. Five auxiliary CTest binaries are not built.
5. **Decision register.** Nine decisions (D4-DEC-001 to D4-DEC-009) are recorded
   in Section 5 with the evidence, dependencies and owner approval required.

No winner is chosen for the monetary conflict. Implementation stays BLOCKED.

## 2. Repository Identity

| Item | Verified value |
|---|---|
| `pwd -P` | `/home/fairbitdev/projects/fairbit` |
| Git repository root | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin remote | `https://github.com/mindweaverraw/fairbit.git` |
| Working tree before this report | 82 modified tracked files, 56 untracked entries, 0 staged |
| `git diff --stat` | 82 files changed, 678 insertions(+), 189 deletions(-) |
| `git diff --cached` | empty |
| `git diff --check` | exit 0 |
| Zero-byte root file `5` | present, untouched |

After this report, untracked entries are 57. This report is the only new file.

## 3. Source Documents Inspected

| Document | Used for |
|---|---|
| `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md` | Owner approval of 100 FBT / 1,050,000 / 60 s; remaining unapproved items |
| `fairbit-docs/PHASE_C_MONETARY_POLICY_ANALYSIS.md` | Schedule 1 analysis, 60-second scaling |
| `fairbit-docs/PHASE_C_CONSENSUS_SPECIFICATION.md` | Master specification, approved and proposed items |
| `fairbit-docs/PHASE_C_ASERT_ANALYSIS.md` | ASERT proposal, test vectors, unresolved decisions |
| `fairbit-docs/PHASE_C_GENESIS_DESIGN.md` | Genesis proposal and owner approval list |
| `fairbit-docs/PHASE_C_NETWORK_PARAMETERS.md` | Production identity proposal and approval list |
| `fairbit-docs/PHASE_C_TEST_STRATEGY.md` | Test strategy (referenced) |
| `fairbit-docs/PHASE_D0_IMPLEMENTATION_ROADMAP.md` | Stage gates, non-goals, safety gates |
| `fairbit-docs/PHASE_D0_CHAIN_AWARE_MONETARY_ARCHITECTURE.md` | Owner decisions, risk register, non-goals |
| `fairbit-docs/PHASE_D1_REMAINING_BLOCKERS.md` | Owner decisions needed for a Fairbit chain |
| `fairbit-docs/PHASE_D2_IMPLEMENTATION_REPORT.md` | Provisional testnet/regtest implementation and 500 FBT schedule |
| `fairbit-docs/PHASE_D2_NETWORK_PARAMETERS.md` | Provisional magic, ports, genesis, prefixes, difficulty, activations |
| `fairbit-docs/PHASE_D2_MONETARY_VERIFICATION.md` | Provisional schedule verification |
| `fairbit-docs/PHASE_D2_REMAINING_BLOCKERS.md` | Open production decisions and non-consensus gaps |
| `fairbit-docs/PHASE_D3_IMPLEMENTATION_REPORT.md` | Chain-aware parsing, signing, overflow work; IPC blocked |
| `fairbit-docs/PHASE_D3_1_FINAL_CLOSURE_REPORT.md` | Verified D.3.1 monetary state and test results |
| `fairbit-docs/PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md` | Baseline preservation and limitations |
| `fairbit-docs/PHASE_D4_SCOPE_AND_IMPLEMENTATION_PLAN.md` | Planning record for D.4 |
| `src/util/chaintype.h` | Existing chain types |
| `src/kernel/chainparams.cpp` | Existing Fairbit chain parameters and genesis |
| `build/CMakeCache.txt` | Current build options |

## 4. Monetary Specification Conflict

### 4.1 The two positions

| Parameter | Phase C approved values | D.2 / D.3.1 implemented values |
|---|---|---|
| Initial subsidy | 100 FBT = 10,000,000,000 satoshis | 500 FBT = 50,000,000,000 satoshis |
| Halving interval | 1,050,000 eligible blocks | 210,000 eligible blocks |
| Target block spacing | 60 seconds | 600 seconds |
| Nonzero eras | 34 (eras 0–33) | 36 (eras 0–35) |
| Last nonzero subsidy block | 35,700,000 (1 satoshi) | 7,560,000 (1 satoshi) |
| First zero-subsidy block | 35,700,001 | 7,560,001 |
| Actual issuance (Interpretation A) | 20,999,999,988,450,000 satoshis | 20,999,999,996,850,000 satoshis |
| Residual dust | 11,550,000 satoshis | 3,150,000 satoshis |
| Maximum supply | 210,000,000 FBT | 210,000,000 FBT |
| Height convention | Interpretation A: `era = (height - 1) / interval`, recommended, requires further owner approval | `FAIRBIT_ELIGIBLE_BLOCKS`: `era = (height - 1) / 210,000` |
| Genesis subsidy | 0 FBT | 0 FBT |

### 4.2 Evidence for the Phase C values

- `fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`:
  - Section 1 `## 1. Owner Approval`: owner approved "Schedule 1 — Halving-based
    issuance" on 2026-12-16.
  - Section 2 `## 2. OWNER APPROVED Monetary Parameters and Rules`: lines 32–35
    list `100 FBT`, `1,050,000 eligible blocks` and `60 seconds` as
    `OWNER APPROVED`.
  - Section 4 `## 4. Height Convention — RECOMMENDED, Requires Further Owner
    Approval`: Interpretation A is recommended but "not settled consensus until
    the owner explicitly confirms it".
  - Section 5 lists Interpretation A and the final `MAX_MONEY` value as
    "RECOMMENDED, NOT YET APPROVED".
- `fairbit-docs/PHASE_C_CONSENSUS_SPECIFICATION.md`:
  - Section 3 `## 3. Monetary Policy Summary`: lines 75–77 list 100 FBT,
    1,050,000 blocks and 60 seconds as `OWNER APPROVED`.
  - Section 2 lists `Target block interval | 60 seconds | Owner-provided`.
- `fairbit-docs/PHASE_C_MONETARY_POLICY_ANALYSIS.md`:
  - Section 3 `## 3. Schedule 1 — Scaled Halving (OWNER APPROVED 2026-12-16)`:
    "Bitcoin-style halving with a 60-second-block-scaled era length."

### 4.3 Evidence for the D.2 / D.3.1 values

- `fairbit-docs/PHASE_D2_IMPLEMENTATION_REPORT.md`:
  - Section E `## E. Provisional Monetary Schedule`: lines 92–97 set `500 FBT`,
    `210,000 eligible blocks`, max money `210,000,000 FBT`, formula
    `era = (height - 1) / 210,000`.
  - Lines 102–103: "This is a provisional test-network schedule, not an approved
    production schedule."
  - Section F: testnet uses Bitcoin-style retargeting with `600-second spacing`;
    regtest uses `600-second spacing`.
- `fairbit-docs/PHASE_D2_NETWORK_PARAMETERS.md`:
  - Section 3 `## 3. Monetary Parameters`: 500 FBT, 210,000 blocks, formula
    with 210,000.
  - Section 4 `## 4. Proof-of-Work and Difficulty Parameters`: target spacing
    600 s for both chains; "FAIRBIT testnet uses Bitcoin-style retargeting in
    this provisional phase. ASERT is not implemented."
- `fairbit-docs/PHASE_D2_MONETARY_VERIFICATION.md`: line 137 states "The
  provisional 500 FBT schedule applies only to `fairbit-testnet` and" the
  regtest chain.
- Source: `src/kernel/chainparams.cpp` lines 698–701 (testnet) and 791–794
  (regtest) set `nSubsidyHalvingInterval = 210'000`,
  `nMaxMoney = 210'000'000 * COIN`, `nInitialSubsidy = 500 * COIN`,
  `subsidy_schedule = FAIRBIT_ELIGIBLE_BLOCKS`.
- `fairbit-docs/PHASE_D3_1_FINAL_CLOSURE_REPORT.md` Section 4 item 2 and
  Section 5 record and verify the 500 FBT / 210,000 schedule, and Section 4
  item 2 records target spacing 600 s.
- The Phase D.3.1 authorization locked: 210,000,000 FBT maximum, 500 FBT
  initial subsidy, 210,000 halving interval, 600 s target spacing.

### 4.4 Nature of the conflict

- Phase C records an owner approval dated 2026-12-16 for 100 FBT, 1,050,000
  and 60 s.
- D.2 was implemented on 2026-12-17 with 500 FBT, 210,000 and 600 s, and
  labels it provisional test-network configuration, not approved production
  configuration.
- No document shows an owner decision that replaced, superseded or limited the
  Phase C approval.
- No document states which schedule is authoritative for a production Fairbit
  chain.

### 4.5 Consequences of each choice

If the production chain uses the **Phase C values** (100 FBT, 1,050,000, 60 s):
- The production chain matches the recorded owner approval record.
- The verified testnet/regtest parameters differ from production. Test chains
  would need new monetary values, new tests and new expected totals, or a
  documented test-only exception.
- Target spacing of 60 s requires the difficulty design (ASERT proposal uses
  60 s) and changes block timing and emissions per unit time.
- Existing D.2/D.3.1 vectors and summaries (500 FBT, 36 eras, totals) apply only
  to the current test chains and would not describe production.

If the production chain uses the **D.2/D.3.1 values** (500 FBT, 210,000, 600 s):
- The production chain matches the implemented and tested parameter values.
- The Phase C owner approval record would conflict with production unless the
  owner formally changes or narrows it.
- Testnet and production would share the same monetary rules, so verification
  evidence would transfer directly.
- The 600 s spacing matches the current retargeting timespan assumptions in
  D.2 and differs from the 60 s Phase C spacing and ASERT proposal.

Either choice changes supply timing, the number of eras, total issuance,
residual dust, test vectors, functional test expectations and the difficulty
schedule. Choosing neither leaves production undefined.

## 5. Decision Register

The entries below distinguish **Documented facts** (in the repository) from
**Recommendations** (not approved). "Blocks production" means the decision
prevents a production chain from being defined and implemented.

---

### D4-DEC-001: Authoritative monetary schedule

- **Current documented position:**
  - Phase C owner approval record approves 100 FBT, 1,050,000 blocks, 60 s
    (`PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`, Section 2).
  - D.2/D.3.1 implement 500 FBT, 210,000 blocks, 600 s for
    `fairbit-testnet` and `fairbit-regtest` as provisional test-network
    configuration (`PHASE_D2_IMPLEMENTATION_REPORT.md`, Section E;
    `src/kernel/chainparams.cpp` lines 698–701, 791–794).
  - Both agree on 210,000,000 FBT maximum, zero genesis subsidy, no premine,
    integer right shift and downward rounding. The Phase C record also leaves
    Interpretation A and the final `MAX_MONEY` value as "requires further owner
    approval".
- **Conflicting evidence:** Section 4 of this register. The two parameter sets
  cannot both describe the production chain.
- **Technical consequences:** changes era count (34 vs 36), issue height
  (35,700,000 vs 7,560,000), totals, residual dust, vectors and tests.
- **Security and consensus implications:** consensus-critical. A mismatch
  between code, tests and node operators splits the chain or causes invalid
  blocks. `MonetaryRules::IsValid()` and Bitcoin preservation rules do not
  resolve which Fairbit values are correct.
- **Dependencies:** D4-DEC-006 (target spacing) and D4-DEC-002 (difficulty
  parameters depend on spacing).
- **Exact owner approval required:** state the production Fairbit monetary
  schedule: initial subsidy, halving interval, height convention (A or B),
  maximum supply, and whether testnet/regtest keep separate values. State
  whether the 2026-12-16 Phase C approval is confirmed, superseded or limited
  to test networks.
- **Blocks production:** Yes.

---

### D4-DEC-002: Difficulty adjustment algorithm and parameters, including ASERT

- **Current documented position:**
  - No ASERT code exists in `src/` (searched; zero matches).
  - D.2 Fairbit testnet uses Bitcoin-style 2016-block retargeting, 14-day
    timespan, 600 s spacing, min-difficulty blocks
    (`PHASE_D2_NETWORK_PARAMETERS.md`, Section 4). Regtest uses a constant
    target.
  - Phase C proposes ASERT aserti3-2d: ideal block time 60 s, half-life
    7,200 s, anchor at genesis (anchor parent time `genesis nTime - 60`),
    256-bit integer math, and a reference script
    `fairbit-docs/research/asert_reference.py` validated on 29 sampled BCH
    vectors.
  - `PHASE_C_ASERT_ANALYSIS.md` Section 13 `## 13. Unresolved Decisions` lists
    spacing, half-life, `powLimit`/genesis `nBits`, anchor convention, division
    rule, overflow/clamp approach, test-network and regtest rule, and
    timestamp rules as unresolved. Full official BCH vector files were not
    downloaded and cross-checked in Phase C.
- **Conflicting evidence:** spacing 60 s (Phase C) vs 600 s (D.2 testnet);
  Bitcoin-style retargeting implemented vs ASERT proposed; `powLimit` proposals
  differ from the D.2 testnet limit.
- **Technical consequences:** changes `GetNextWorkRequired` behavior, header
  validation, mining templates, block timing, and all difficulty tests.
- **Security and consensus implications:** consensus-critical. The Phase C
  analysis shows the division rule alone changes results (29/29 vs 11/29 on BCH
  vectors). Wrong parameters or vectors can split the network or allow cheap
  invalid blocks.
- **Dependencies:** D4-DEC-001, D4-DEC-006, D4-DEC-003 (anchor needs genesis).
- **Exact owner approval required:** approve the algorithm, parameters
  (spacing, half-life, `powLimit`), anchor definition, division rule, clamp
  rules, testnet/regtest difficulty rules, and the process for freezing vectors
  from authoritative BCH sources.
- **Blocks production:** Yes.

---

### D4-DEC-003: Production genesis block and genesis hash

- **Current documented position:**
  - No production genesis exists. Only provisional testnet and regtest genesis
    blocks exist (`src/kernel/chainparams.cpp`; `PHASE_D2_NETWORK_PARAMETERS.md`,
    Section 2).
  - Genesis reward 0 and no premine are approved
    (`PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`, Section 2).
  - `PHASE_C_GENESIS_DESIGN.md` Section 6 `## 6. Items Not Finalized in Phase C`
    lists timestamp, coinbase scriptSig message, output script, initial `nBits`,
    nonce, merkle root, block hash and hex as not finalized. Section 7 lists the
    owner approvals required, including a reproducible generation and
    verification procedure.
  - Phase C proposed `nBits` equal to `powLimit` and a zero-value unspendable
    output script, but marked all of these proposed.
- **Conflicting evidence:** none between documents on the zero-reward rule;
  the remaining fields are simply unapproved. The D.2 testnet genesis differs
  from the Phase C proposals and is provisional.
- **Technical consequences:** genesis hash and merkle root are hardcoded in
  chain parameters and validated by assertions; they define the chain and the
  ASERT anchor.
- **Security and consensus implications:** consensus-critical. Any change
  after launch breaks compatibility. A genesis with value or spendable output
  would create a premine, contrary to the approved zero-premine rule.
- **Dependencies:** D4-DEC-004 (chain identity), D4-DEC-002 (anchor values).
- **Exact owner approval required:** approve genesis version, timestamp,
  scriptSig message and encoding, output script, `nBits`, nonce tie-break rule,
  resulting hash and merkle root, and the reproducible generation procedure.
- **Blocks production:** Yes.

---

### D4-DEC-004: Production network identity, magic bytes, ports and address prefixes

- **Current documented position:**
  - No production Fairbit chain identity exists. `src/util/chaintype.h` has only
    `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST`; no `ChainType::FAIRBIT`.
  - Provisional testnet/regtest values are implemented
    (`PHASE_D2_NETWORK_PARAMETERS.md`): magic `46 42 54 02` / `46 42 54 03`,
    P2P ports 19377 / 19444, RPC ports 19376 / 19443, HRP `tfbt` / `rfbt`,
    Base58 versions 90/124/155 and 91/125/156, extended key prefixes
    `04 46 42 56`–`59`.
  - Phase C proposed production values (all **Proposed**, owner approval
    required; `PHASE_C_NETWORK_PARAMETERS.md`, Section 2): chain string
    `fairbit`, magic `46 42 54 01`, P2P 9377, RPC 9376, datadir `fairbit`,
    config `fairbit.conf`, binary names `fairbitd` etc., user agent
    `/FAIRBIT:0.1.0/`, P2PKH `0xE5`, P2SH `0xB1`, WIF `0xE6`, ext keys
    `04 46 42 54` / `04 46 42 55`, HRP `fbt`, BIP44 coin type **Unresolved**.
  - `PHASE_C_NETWORK_PARAMETERS.md` Section 6 lists all proposed values as
    owner approval required and warns that Base58/ext-key text prefixes must be
    verified with round-trip vectors.
- **Conflicting evidence:** D.2 magic uses version bytes `0x02`/`0x03`; Phase C
  proposal uses `0x01`. No production value is approved. The D.1 report states
  Bitcoin mainnet remains the default chain.
- **Technical consequences:** touches `ChainType`, argument parsing,
  `CreateChainParams`, `CreateBaseChainParams`, datadir, RPC ports, init
  prebuilt lists, CLI/utility switches, kernel chain types, Qt switches,
  `GetNetworkForMagic()`, and tests.
- **Security and consensus implications:** network identity is not consensus
  rule content, but a wrong or colliding magic, port or prefix can cause
  cross-network connection, unclear chain selection, or ambiguous addresses.
  A missing enum switch case can crash startup or select wrong parameters.
- **Dependencies:** D4-DEC-003 (genesis is part of chain parameters).
- **Exact owner approval required:** approve all production identity values
  listed in Phase C Section 6, the BIP44 coin type, seeds/bootstrap policy, and
  whether Fairbit becomes the default chain for branded binaries.
- **Blocks production:** Yes.

---

### D4-DEC-005: Consensus activation height or activation mechanism

- **Current documented position:**
  - No production activation schedule exists.
  - Testnet sets BIP34, BIP65, BIP66, CSV and Segwit at height 1; regtest sets
    the same with Segwit at 0; `DEPLOYMENT_TESTDUMMY` is `NEVER_ACTIVE` on
    testnet and height 0 on regtest (`PHASE_D2_NETWORK_PARAMETERS.md`, Section
    5; `src/kernel/chainparams.cpp` lines 703–721).
  - Phase C network parameters list activation heights as owner approval
    required.
  - Roadmap Section 6 lists activation rules as a non-goal until separately
    approved.
- **Conflicting evidence:** none; the production values are undefined.
- **Technical consequences:** affects script validation rules from a given
  height, versionbits deployments, warnings and test expectations.
- **Security and consensus implications:** consensus-critical. Wrong activation
  heights change which blocks are valid. Missing or inconsistent deployment
  configuration causes divergent validation.
- **Dependencies:** D4-DEC-003, D4-DEC-004.
- **Exact owner approval required:** approve activation heights for BIP34,
  BIP65, BIP66, CSV, Segwit and any other deployment, plus versionbits
  parameters or a statement that none are used.
- **Blocks production:** Yes.

---

### D4-DEC-006: Production target block spacing

- **Current documented position:**
  - Phase C owner approval record lists target block interval 60 seconds as
    `OWNER APPROVED` (2026-12-16).
  - D.2 testnet and regtest set target spacing 600 s
    (`PHASE_D2_NETWORK_PARAMETERS.md`, Section 4).
  - The Phase D.3.1 task locked 600 s for the verified Fairbit test chains.
  - ASERT proposal uses 60 s spacing.
- **Conflicting evidence:** 60 s vs 600 s, as in Section 4.
- **Technical consequences:** sets `nPowTargetSpacing`, retarget timespan
  relationship, ASERT ideal block time, emission rate per time unit, wallet
  confirmation expectations and tests.
- **Security and consensus implications:** consensus-critical together with
  D4-DEC-002. A mismatch between spacing and difficulty parameters changes
  block production and subsidy issuance timing.
- **Dependencies:** overlaps D4-DEC-001 (monetary schedule) and D4-DEC-002
  (difficulty). It is kept separate because the Phase C approval and D.2 values
  differ and each document states it explicitly.
- **Exact owner approval required:** confirm one production target spacing and
  state whether testnet/regtest keep 600 s.
- **Blocks production:** Yes.

---

### D4-DEC-007: IPC verification scope

- **Current documented position:**
  - `ENABLE_IPC:BOOL=OFF` in `build/CMakeCache.txt`.
  - No `capnp` binary is installed (`command -v capnp` reports missing).
  - Source edits exist in `src/ipc/capnp/mining.capnp` and
    `src/ipc/test/ipc_tests.cpp`; the test still contains
    `static_assert(ipc::capnp::messages::MAX_MONEY == MAX_MONEY)` at line 29.
  - D.3 reports record IPC as blocked. The roadmap says IPC schema/wrapper
    tests apply "if IPC is enabled" (`PHASE_D0_IMPLEMENTATION_ROADMAP.md`,
    Stage R5).
  - No document requires IPC for D.4 or for consensus correctness.
- **Conflicting evidence:** none found on mandatory status. The only conflict
  is the open static assertion tied to global `MAX_MONEY` if Fairbit amounts
  cross IPC.
- **Technical consequences:** IPC tests cannot compile or run without
  `capnp` and an IPC-enabled build; Fairbit values above 21M FBT need a schema
  decision if they cross IPC.
- **Security and consensus implications:** IPC is not a consensus path. An
  unexplored schema mismatch is a build or integration risk, not a consensus
  risk, because the global `MAX_MONEY` is unchanged.
- **Dependencies:** `capnp` tooling; a chain-aware schema decision if IPC is
  enabled.
- **Exact owner approval required:** decide whether IPC is in D.4 scope, and if
  yes approve the schema approach. Otherwise record IPC as an outstanding
  verification item.
- **Blocks production:** No, unless the owner puts IPC in the production
  release scope.

---

### D4-DEC-008: GUI and Qt support scope

- **Current documented position:**
  - `BUILD_GUI:BOOL=OFF` in `build/CMakeCache.txt`; no Qt entries in the cache.
  - Qt source files were edited for chain-aware monetary values and chain
    switches, but were never compiled or tested (D.1, D.2, D.3 reports).
  - `PHASE_C_NETWORK_PARAMETERS.md` lists a suggested GUI option. Roadmap R5
    says "Tools/GUI: `src/bitcoin-tx.cpp`, `src/qt/*` if enabled".
- **Conflicting evidence:** none found on mandatory status.
- **Technical consequences:** enabling GUI requires Qt development packages,
  `BUILD_GUI=ON`, new chain switch cases for production, and manual or
  functional verification.
- **Security and consensus implications:** not a consensus path. Wrong display
  limits are a user-facing defect.
- **Dependencies:** D4-DEC-004 (production chain type must appear in Qt chain
  switches).
- **Exact owner approval required:** decide whether Qt GUI is in scope for
  D.4 or deferred, and state the delivery target for GUI support.
- **Blocks production:** No, unless the owner makes GUI a release requirement.

---

### D4-DEC-009: Fuzz testing and auxiliary test coverage

- **Current documented position:**
  - `BUILD_FUZZ_BINARY:BOOL=OFF`. No Fairbit-specific fuzz target exists.
  - `BUILD_TESTS=ON` and `SECP256K1_BUILD_TESTS=ON`.
  - Five CTest entries are listed as not run because their binaries are not
    built: `univalue_test`, `univalue_object_test`,
    `noverify_tests_DISCOVERY_FAILURE`, `tests_DISCOVERY_FAILURE`,
    `secp256k1.exhaustive_tests`. `script_assets_tests` is skipped by the test
    itself.
  - The current CTest configuration lists 160 tests. D.2 reported 376
    configured tests and 375 passed. No document explains the difference.
  - Phase D.3.1 reports record these entries as unrelated auxiliary targets.
- **Conflicting evidence:** D.2 and D.3.1 CTest counts differ; neither is
  reconciled in the repository.
- **Technical consequences:** a full green CTest suite cannot be claimed until
  the auxiliary binaries and fuzz targets are built. Building them needs time
  and disk space.
- **Security and consensus implications:** not a consensus path by itself.
  Coverage gaps reduce confidence in non-consensus code.
- **Dependencies:** build configuration choices; no consensus dependency.
- **Exact owner approval required:** decide whether fuzz testing and the five
  auxiliary CTest targets are required for D.4 completion and production
  release, and approve their build scope.
- **Blocks production:** No, unless the owner makes full CTest and fuzz
  coverage a release requirement.

## 6. Technical Consequences

Summary of the combined effects of the decisions:

- **D4-DEC-001, 002, 003, 004, 005, 006** are consensus and chain-identity
  decisions. They must be fixed before production code is written. Changing
  them after a production launch breaks the chain.
- **D4-DEC-007, 008, 009** are scope decisions for non-consensus components.
  They affect verification evidence and delivery scope, not consensus rules.
- The Phase C approved values and the D.2/D.3.1 provisional values cannot both
  be used for the production chain without a new owner record.
- The existing Fairbit testnet and regtest remain valid only under the
  D.2/D.3.1 provisional parameters until a decision changes them.
- Bitcoin behavior is protected by the existing monetary architecture and must
  stay unchanged in any outcome.

## 7. Production Readiness Gaps (verified in repository)

| Area | Current state | Gap |
|---|---|---|
| ASERT implementation | No ASERT code in `src/` (search returned zero matches) | Entire difficulty design not implemented |
| Production Fairbit chain type | `src/util/chaintype.h` has only `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST` | No `ChainType::FAIRBIT`; no production params class in `src/kernel/chainparams.cpp` |
| Production genesis | None. Only provisional testnet and regtest genesis blocks exist | Genesis fields, hash and reproducibility procedure not approved or generated |
| Production network parameters | None. Provisional values only for testnet/regtest | Magic, ports, datadir, prefixes, HRP, seeds, BIP44 coin type, user agent not approved |
| Consensus activation | None for production. Test chains set BIP34/65/66/CSV/Segwit at height 1 (Segwit 0 on regtest); `DEPLOYMENT_TESTDUMMY` `NEVER_ACTIVE`/0 | Production activation heights and deployments not defined |
| IPC support | `ENABLE_IPC=OFF`; `capnp` missing; IPC source edits uncompiled; static assert tied to `MAX_MONEY` | Not built or tested. Not proven mandatory for production |
| GUI support | `BUILD_GUI=OFF`; no Qt in build cache; Qt edits uncompiled | Not built or tested. Scope undecided |
| Auxiliary test coverage | 5 CTest entries not run; 1 skipped; current 160 configured tests vs 376 reported in D.2; `BUILD_FUZZ_BINARY=OFF` | Auxiliary binaries and fuzz targets not built; CTest count difference unexplained |
| Wallet / RPC / mining | Implemented and tested on provisional Fairbit test chains | Need re-verification after any monetary or identity decision |

## 8. Recommended Decision Sequence

All steps are recommendations. None authorizes implementation.

1. **D4-DEC-001 and D4-DEC-006** (monetary schedule and target spacing):
   resolve the Phase C vs D.2/D.3.1 conflict and the height convention first.
2. **D4-DEC-002** (difficulty): choose the algorithm and parameters after
   spacing is fixed; approve the vector-freezing process.
3. **D4-DEC-003** (genesis): approve fields and reproducible generation using
   the chosen spacing and difficulty settings.
4. **D4-DEC-004** (network identity): approve magic, ports, prefixes, HRP, BIP44
   coin type, seeds and default-chain policy.
5. **D4-DEC-005** (activation): approve activation heights and deployments.
6. **D4-DEC-007, 008, 009** (IPC, GUI, fuzz/auxiliary tests): decide release
   scope and verification requirements.
7. **Owner issues the D.4 authorization** with scope, file list and measurable
   acceptance criteria.
8. **Implementation** in an authorized D.4 phase, following the D.3.1A
   working-tree safeguards.
9. **Verification:** build, unit, consensus, Bitcoin regression, functional
   tests, and full CTest with skipped/not-run entries reported.
10. **Independent audit:** review of every changed consensus and monetary file
    and exact comparison against independent reference vectors.

## 9. Owner Approval Requirements

The owner must produce one written approval record covering:

| Decision | Approval needed |
|---|---|
| D4-DEC-001 | Production subsidy schedule: initial subsidy, halving interval, height convention (A/B), max supply, test-chain values, status of the 2026-12-16 Phase C approval |
| D4-DEC-002 | Difficulty algorithm, all parameters, anchor, division and clamp rules, testnet/regtest rule, vector source |
| D4-DEC-003 | Genesis fields and hash procedure |
| D4-DEC-004 | All production identity values, BIP44 coin type, seeds, default chain |
| D4-DEC-005 | Activation heights and deployment settings |
| D4-DEC-006 | Production target spacing and test-chain spacing |
| D4-DEC-007 | IPC in scope or deferred |
| D4-DEC-008 | GUI/Qt in scope or deferred |
| D4-DEC-009 | Fuzz and auxiliary test coverage required or deferred |

Process requirements for the approval record:
- State whether it confirms, supersedes or limits the Phase C 2026-12-16
  approval.
- State that no source change is authorized until the D.4 authorization.
- Preserve the working-tree safeguards from D.3.1A.
- Do not delete the zero-byte file `5`.

## 10. Final Implementation Authorization Status

**BLOCKED.**

Reasons:
- D4-DEC-001, 002, 003, 004, 005 and 006 have no explicit owner approval.
- The monetary specification conflict between Phase C and D.2/D.3.1 is
  unresolved.
- No production Fairbit chain type, genesis, network identity, difficulty
  implementation or activation schedule exists.
- Phase D.4 scope was not defined in the authoritative roadmap or any approval
  record.

This status changes only when the owner approves the mandatory consensus
decisions in Section 9 and authorizes Phase D.4 with a defined scope.

This task was documentation only. No source code, tests, build configuration
or existing reports were modified. Phase D.4 was not started.
