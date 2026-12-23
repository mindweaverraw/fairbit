# FAIRBIT — PHASE D.4H
# OUTSTANDING DECISIONS, IMPLEMENTATION SCOPE AND AUTHORIZATION READINESS AUDIT

**Status:** Read-only audit, decision preparation and authorization planning only. Implementation is NOT authorized.
**Date:** 2026-12-19.
**Repository:** `/home/fairbitdev/projects/fairbit`
**Branch:** `fairbit`
**HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Origin:** `https://github.com/mindweaverraw/fairbit.git`

## 1. Executive Summary

Phase D.4H builds on D.4A through D.4G. It inspects the current source, reconciles the historical reports, registers every unresolved monetary implementation matter, and proposes narrow scopes for Stages 1 and 2. It does not implement anything, and it does not grant authorization.

The four owner-approved decisions remain unchanged:

- D4D-001: Subsidy height convention — Interpretation A.
- D4D-002A: Maximum supply — 210,000,000 FBT (21,000,000,000,000,000 satoshis).
- D4D-002B: Monetary validation architecture — Option 2, chain-specific.
- D4D-003: Test-network disposition — Option A, preserve the provisional test profile separately.

Each decision has the status `OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED`.

Key verified findings:

- The current consensus monetary architecture already carries chain-specific `Consensus::MonetaryRules` through `CheckTransaction`, `CheckTxInputs`, `CTransaction::GetValueOut`, `GetBlockSubsidy`, `CheckBlock`, `ConnectBlock`, mempool validation and mempool checks (`src/consensus/monetary.h:30-104`, `src/consensus/params.h:133-135`, `src/consensus/tx_check.cpp:19-67`, `src/consensus/tx_verify.cpp:170-220`, `src/primitives/transaction.cpp:98-108`, `src/validation.cpp:1834-1837,2534-2538,2602-2606,3921-3972`).
- The global `MAX_MONEY` in `src/consensus/amount.h:26` is still `21'000'000 * COIN` = `2,100,000,000,000,000` satoshis. Global `MoneyRange()` at line 27 is still Bitcoin-only. No consensus-critical path inspected uses the global helper.
- The existing Fairbit test chains (`FAIRBIT_TESTNET`, `FAIRBIT_REGTEST`) use provisional values: 500 FBT initial subsidy, 210,000-block halving interval, 210,000,000 FBT maximum, `FAIRBIT_ELIGIBLE_BLOCKS` schedule, 600-second target spacing (`src/kernel/chainparams.cpp:698-701,712,791-794,805`).
- No production `ChainType::FAIRBIT` exists (`src/util/chaintype.h` lists only `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST`).
- D.4G findings on legacy and context-free monetary defaults are still correct: `src/rpc/util.cpp:117-130`, `src/bitcoin-tx.cpp:208,557-566,651`, `src/util/moneystr.cpp:45-48`, `src/script/sign.h:66-67,134`, `src/common/types.h:57`, `src/wallet/wallet.cpp:3016`, `src/wallet/scriptpubkeyman.h:136,389`, `src/ipc/capnp/mining.capnp:15`, `src/ipc/test/ipc_tests.cpp:29`.
- The miner still accumulates fees without an explicit bound (`src/node/miner.cpp:287`). Consensus rechecks accumulated fees at `src/validation.cpp:2534-2538`.
- GUI is not built (`BUILD_GUI=OFF`) and still has stale `21 000 000.00000000 BTC` labels (`src/qt/forms/overviewpage.ui:195,221`). IPC is not built (`ENABLE_IPC=OFF`) and its schema constant equals Bitcoin's limit (`src/ipc/capnp/mining.capnp:15`).
- Independent integer arithmetic in this phase confirms the approved production schedule: 34 nonzero eras, total 20,999,999,988,450,000 satoshis (209,999,999.8845 FBT), residual 11,550,000 satoshis (0.1155 FBT), last nonzero height 35,700,000, first zero height 35,700,001.
- Sixteen outstanding items are registered (5 owner policy or scope, 3 engineering design, 3 implementation detail, 5 external dependency).
- Historical reports contain expected stale pending statuses. D.4F claims the D.4E register was updated to approved, but the D.4E file still shows pending rows for D4D-002A, D4D-002B and D4D-003 (D.4E lines 560-563 and 620). D.4F is the consolidated approval record; D.4E is a historical snapshot.
- Current `src/test/monetary_tests.cpp` has 8 `BOOST_AUTO_TEST_CASE` definitions. D.3.1 reported `monetary_tests` 10/10. This difference is recorded and not resolved in this read-only phase.

Recommendation: Stage 1 can be separately authorized now as a narrow verification and test-only phase (Option A in Section 23). Stage 2 should be authorized only after Stage 1 passes its acceptance gate. No production chain work is authorized or recommended for authorization yet.

No tests or builds were run in Phase D.4H. All source findings are from inspection. The only execution was a read-only Python integer calculation of the subsidy schedule.

## 2. Plain-Language Explanation

Fairbit has agreed four money rules. They are approved policy. They are not permission to change code.

1. Block reward: block 0 pays nothing. The reward is 100 FBT per block starting at block 1. It halves at block 1,050,001 and then every 1,050,000 blocks. The last block that pays anything is 35,700,000. From block 35,700,001 the reward is zero.
2. Maximum money: the largest valid Fairbit amount is 210,000,000 FBT. The schedule creates 209,999,999.8845 FBT over all time. The gap of 0.1155 FBT is deliberate headroom.
3. Validation rule: Bitcoin keeps its own 21,000,000 limit. Fairbit keeps its own 210,000,000 limit. The code must use the active chain's limit. It must not replace the global Bitcoin limit.
4. Test networks: the existing Fairbit test networks keep their test values: 500 FBT start, 210,000-block halving, 600-second spacing. Those are not production values.

The source audit shows that the main transaction and block checks already use the active chain's limit. Some helper tools and UI parts still use the Bitcoin limit. They are not used by consensus. They need separate decisions and separate work later.

This phase lists the open questions. It proposes a first small stage that only adds tests and checks the design. It proposes a second stage that checks the consensus paths with the production values. It does not change any code. The owner must authorize each stage separately.

## 3. Phase Scope and Authorization Boundary

Phase D.4H is a read-only audit, decision register, and authorization-readiness plan. It creates exactly one new file:

`fairbit-docs/PHASE_D4H_OUTSTANDING_DECISIONS_AND_IMPLEMENTATION_AUTHORIZATION_READINESS.md`

No existing source, test, configuration, build file, or historical report was changed. No file was staged, committed, pushed, renamed, or deleted. No branch or HEAD was changed. No dependencies were installed. No build or test command was run.

The four approved decisions are policy approvals only. Their status is `OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED`. Monetary policy approval is not implementation authorization. The owner has not authorized source changes, test changes, consensus changes, production chain creation, genesis creation, activation changes, difficulty changes, release, or launch.

The scopes in Sections 11, 12, 13 and 19 are proposals only. They are marked `PROPOSED — NOT APPROVED`. No language in this report grants authorization.

## 4. Repository Identity and Preservation Baseline

The baseline was measured independently at the start of Phase D.4H.

| Item | Measured value |
|---|---|
| Working directory | `/home/fairbitdev/projects/fairbit` |
| Git root | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin | `https://github.com/mindweaverraw/fairbit.git` |
| Modified tracked files | 82 |
| Untracked entries (`git status --porcelain`, directory entries) | 63 |
| Untracked individual paths (`git status --porcelain -uall`) | 66 |
| Staged files | 0 |
| Tracked diff stat | 82 files changed, 678 insertions(+), 189 deletions(-) |
| `git diff --check` | Exit 0 |
| Root zero-byte file `5` | Size 0, mtime 1797513982 |
| Target D.4H path before creation | Absent |

The historical note said "66 untracked entries". The measured path-level count with `-uall` is 66. The lower default porcelain count is caused by an untracked directory entry (`fairbit-docs/research/`). Both counts describe the same working tree. No unexpected repository change was found.

Existing untracked Fairbit files include `src/consensus/monetary.h`, `src/test/monetary_tests.cpp`, `src/test/fairbit_tests.cpp`, `test/functional/feature_fairbit_regtest.py`, `test/functional/feature_fairbit_testnet.py`, all prior phase reports, and `fairbit-docs/research/`. One build directory, `build/`, exists. It is preserved.

## 5. Historical Report Reconciliation

All ten required documents were inspected.

| Report | Verified role and content | Reconciliation note |
|---|---|---|
| `PHASE_D3_1_FINAL_CLOSURE_REPORT.md` | 385 lines. Historical build and test evidence: `test_bitcoin`, `bitcoind`, `bitcoin-cli`, `bitcoin-tx`, `bitcoin-wallet` built; CTest 154 passed, 1 skipped, 5 not run; `monetary_tests` 10/10 and `fairbit_tests` 5/5 reported; functional Fairbit tests passed; IPC blocked; Phase D.4 not started. | Historical only. Not rerun in D.4H. Current `monetary_tests.cpp` has 8 test cases, not 10. |
| `PHASE_D3_1A_BASELINE_PRESERVATION_REPORT.md` | 411 lines. Baseline preservation and D.4 readiness limits. | Historical baseline; later reports show expected untracked additions. |
| `PHASE_D4_SCOPE_AND_IMPLEMENTATION_PLAN.md` | 565 lines. Found that no official Phase D.4 requirements existed, and mapped roadmap Stages R0-R7 and post-R7 questions. | Early planning reference. Later D.4A-D.4G reports define the actual D.4 phases. |
| `PHASE_D4A_OWNER_DECISION_REGISTER.md` | 556 lines. Early conflict analysis and open decision register. | Superseded for final decisions by D.4C, D.4D, D.4F and the owner's later approvals. |
| `PHASE_D4B_PRODUCTION_MONETARY_SPECIFICATION_OWNER_APPROVAL.md` | 350 lines. Records owner selection of Option A production direction: 100 FBT, 1,050,000 blocks, 60 seconds, 210,000,000 FBT, 8 decimals, zero genesis subsidy, no premine. Leaves height convention and final `MAX_MONEY` open. | The production direction is now completed by D4D-001, D4D-002A and D4D-002B. |
| `PHASE_D4C_FINAL_MONETARY_CONVENTION_AND_MAX_MONEY_DECISION_REVIEW.md` | 905 lines. Calculates Interpretation A and B, recommends Interpretation A and `210,000,000 * COIN`. Decisions shown as pending. | Recommendations later approved as D4D-001 and D4D-002A. Historical pending language is not current status. |
| `PHASE_D4D_MONETARY_VALIDATION_ARCHITECTURE_AND_OWNER_DECISION_REVIEW.md` | 1,101 lines. Architecture audit; D4D-001 updated to approved; Sections 24-25 and the decision sheet at Section 28 still show D4D-002, D4D-002B and D4D-003 as pending. | Historical. Later approvals are recorded in D.4F. |
| `PHASE_D4E_OWNER_MONETARY_DECISIONS_AND_APPROVAL_RECORD.md` | 620 lines. D4D-001 approved. Register rows 560-563 still show D4D-002A, D4D-002B and D4D-003 as `PENDING OWNER DECISION`. Conclusion line 620 says they await approval. | Historical snapshot. D.4F Section 27 says D.4E was updated to approved, but the actual D.4E file still contains the pending rows. This is a documentation contradiction. D.4F and the owner's later approvals take precedence. |
| `PHASE_D4F_CONSOLIDATED_OWNER_MONETARY_APPROVAL_AND_IMPLEMENTATION_READINESS_AUDIT.md` | 771 lines, 32 sections. Consolidated approved state, source audit, risks, work packages, readiness. All four decisions marked owner-approved and implementation not authorized. | Authoritative consolidated record as of D.4F. |
| `PHASE_D4G_MONETARY_IMPLEMENTATION_DESIGN_AND_CONSENSUS_CHANGE_PLAN.md` | 776 lines, 25 sections. Source audit, call paths, design items, file disposition, test matrix, stages, gates, risks and recommended D.4H. | Verified against current source; findings still hold. Minor line-range precision notes are in Section 9. |

Unresolved documentation points:

- D.4E pending statuses must not override the four later owner approvals.
- D.4F's statement that D.4E was updated is not true for rows 560-563 in the current file. This is recorded, not rewritten, because D.4H must not edit historical reports.
- D.3.1's reported 10/10 `monetary_tests` cases conflicts with the 8 cases present in the current untracked test file. The cause is not established and is not changed here.
- Baseline untracked counts differ between reports because of directory-entry counting and the addition of new phase reports. The path-level count is 66 before D.4H.

## 6. Consolidated Owner-Approved Monetary Decisions

| Decision ID | Subject | Owner decision | Status | Implementation authorization |
|---|---|---|---|---|
| D4D-001 | Subsidy height convention | Interpretation A | OWNER APPROVED | NOT AUTHORIZED |
| D4D-002A | Maximum supply | 210,000,000 FBT = 21,000,000,000,000,000 satoshis | OWNER APPROVED | NOT AUTHORIZED |
| D4D-002B | Monetary validation architecture | Option 2 — chain-specific | OWNER APPROVED | NOT AUTHORIZED |
| D4D-003 | Test-network disposition | Option A — preserve provisional profile separately | OWNER APPROVED | NOT AUTHORIZED |

Approved subsidy rule (D4D-001):

- For `height <= 0`: `subsidy = 0`.
- For `height >= 1`: `era = (height - 1) / 1,050,000`; `subsidy = 10,000,000,000 >> era` satoshis.
- Integer-satoshi right-shift only. No floating-point arithmetic.

Independently verified schedule in D.4H (read-only Python integer calculation, not saved to the repository):

| Height | Era | Subsidy (satoshis) | Subsidy (FBT) |
|---|---:|---:|---:|
| -1 | N/A | 0 | 0 |
| 0 | N/A | 0 | 0 |
| 1 | 0 | 10,000,000,000 | 100 |
| 1,050,000 | 0 | 10,000,000,000 | 100 |
| 1,050,001 | 1 | 5,000,000,000 | 50 |
| 2,100,000 | 1 | 5,000,000,000 | 50 |
| 2,100,001 | 2 | 2,500,000,000 | 25 |
| 35,700,000 | 33 | 1 | 0.00000001 |
| 35,700,001 | 34 | 0 | 0 |

Verified totals:

- Nonzero eras: 34.
- Total scheduled issuance: 20,999,999,988,450,000 satoshis = 209,999,999.8845 FBT.
- Residual below the approved maximum: 11,550,000 satoshis = 0.1155 FBT.
- Last nonzero subsidy block: 35,700,000.
- First zero subsidy block: 35,700,001.

The maximum permitted value (210,000,000 FBT) is a validation bound. The scheduled issuance (209,999,999.8845 FBT) is the total that the subsidy rule creates. They are different concepts. D4D-002A does not change D4D-001.

Test-network values are not production values:

| Parameter | Intended production | Provisional test profile |
|---|---:|---:|
| Initial subsidy | 100 FBT | 500 FBT |
| Halving interval | 1,050,000 blocks | 210,000 blocks |
| Target spacing | 60 seconds | 600 seconds |
| Maximum money | 210,000,000 FBT | 210,000,000 FBT |

## 7. Outstanding Decision Register

Every unresolved matter is listed below. Each item is marked with its category (A owner policy, B engineering design, C implementation detail, D external dependency). "Blocks Stage 1/2" means the stage cannot start. A needed test or a later-stage item does not block the start unless stated.

| ID | Description | Why it matters | Evidence and source references | Current status | Decision authority | Recommended resolution | Cat. | Blocks Stage 1 | Blocks Stage 2 | Blocks production readiness |
|---|---|---|---|---|---|---|---|---|---|---|
| D4H-001 | Legacy and context-free helper defaults: single-argument `AmountFromValue`, `ParseFeeRate`, `ParseMoney(string)`, `SignTransaction` and `MutableTransactionSignatureCreator` defaults, `SignOptions::max_money`, `scriptpubkeyman` defaults, and the context-free kernel `CheckTransaction` overload. | Some Fairbit calls could reject valid amounts above 21,000,000 FBT if they use a Bitcoin default. Changing defaults globally could break Bitcoin compatibility. | `src/rpc/util.cpp:117-130`; `src/util/moneystr.cpp:45-48`; `src/script/sign.h:66-67,134`; `src/script/sign.cpp:70,1065`; `src/common/types.h:57`; `src/wallet/scriptpubkeyman.h:136,389`; `src/kernel/bitcoinkernel.cpp:1557,1566`. | Open. Some defaults are documented as legacy/offline defaults and covered by tests. | Engineering design within approved D4D-002B. | Keep Bitcoin defaults unchanged. Require Fairbit callers to pass chain `max_money`. Add caller audit and tests. Do not change defaults in Stage 1 or 2. | B | No | No | Yes, for production wallet/RPC/tool consistency |
| D4H-002 | Offline `bitcoin-tx` monetary limit policy. | `bitcoin-tx` uses global `MoneyRange` and single-argument `ParseMoney`, so it rejects valid Fairbit amounts above 21,000,000 FBT. It has no chain context. | `src/bitcoin-tx.cpp:208,557-566,651`; `src/consensus/amount.h:26-27`. | Open policy question. | Owner (compatibility and tool direction). | Keep `bitcoin-tx` Bitcoin-compatible by default and document the limit, or define a separate chain-aware tool mode in a later authorized phase. Do not silently change its default. | A | No | No | Yes, for production tooling completeness |
| D4H-003 | Wallet no-chain fallback hardening at `src/wallet/wallet.cpp:3016`. | The wallet falls back to `MAX_MONEY` when chain context is absent. A Fairbit wallet must always have chain context. | `src/wallet/wallet.cpp:3016`, `3037-3111`; `src/wallet/receive.cpp:34,42,47,83,90,96,154`. | Open design item. Chain-aware paths exist; fallback remains. | Engineering design within approved policy. | Keep legacy fallback where no chain exists. Ensure a Fairbit wallet always has chain context. Add tests and comments. Consider fail-closed only if chain context is unexpectedly missing in a Fairbit binary. | B | No | No | Yes, for production wallet readiness |
| D4H-004 | GUI display unit naming: `FBT` versus `BTC`, and related UI text. | The current money/symbol text is Bitcoin-derived. The owner must choose the intended product wording. | `src/policy/feerate.h` (`CURRENCY_UNIT` is `BTC`); `src/qt/forms/overviewpage.ui:195,221`. | Open owner policy question. | Owner. | Choose the production UI unit name and display policy in a later GUI phase. Keep source unchanged until then. | A | No | No | Yes, for production GUI |
| D4H-005 | GUI stale labels and chain-aware amount verification. | `overviewpage.ui` still shows `21 000 000.00000000 BTC`. GUI is not built or tested. | `src/qt/forms/overviewpage.ui:195,221`; `src/qt/bitcoinunits.cpp:227-229`; CMakeCache `BUILD_GUI=OFF`. | Open implementation item; verification blocked by build. | Engineering/implementation, with GUI build dependency D4H-007. | Derive labels at runtime or use neutral placeholders. Do not hard-code 21 million or 210 million. Build and test GUI in Stage 5. | C | No | No | Yes, for production GUI |
| D4H-006 | IPC monetary limit design. | `mining.capnp` defines `maxMoney` equal to Bitcoin's limit. IPC is not built. If IPC carries amounts, it must not apply Bitcoin's limit to Fairbit. | `src/ipc/capnp/mining.capnp:15`; `src/ipc/test/ipc_tests.cpp:29`; CMakeCache `ENABLE_IPC=OFF`. | Open engineering design item; related build gap D4H-007. | Engineering design. | Keep the schema constant for Bitcoin compatibility and do not use it as a Fairbit chain limit. Let the node enforce chain rules, or carry chain-aware limits explicitly. Decide and test in Stage 5. | B | No | No | Yes, for production IPC |
| D4H-007 | GUI, IPC and fuzz build environment. | GUI, IPC, capnp and fuzzing are not built in the existing build. Their code cannot be verified at runtime. | `build/CMakeCache.txt`: `BUILD_GUI=OFF`, `ENABLE_IPC=OFF`, `BUILD_FOR_FUZZING=OFF`, `BUILD_FUZZ_BINARY=OFF`; D.3.1 reports no `capnp` binary and auxiliary CTest entries not run. | Open external dependency. | Build environment / separate setup authorization. | Set up and verify GUI, IPC/capnp and fuzz builds only when the relevant stage is authorized. Do not change build configuration in Stage 1 or 2. | D | No | No | Yes, for GUI/IPC/fuzz verification |
| D4H-008 | Miner fee accumulation and coinbase construction hardening. | `BlockAssembler::AddToBlock` adds fees without an explicit bound. Consensus rechecks block fees, but a miner could build an invalid block or overflow miner-side arithmetic. | `src/node/miner.cpp:190-192,287,455-458`; `src/validation.cpp:2534-2538,2602-2606`. | Open implementation item, deferred to Stage 3. | Engineering/implementation in an authorized mining phase. | Add explicit pre-addition checks: fee in range and `nFees <= money.max_money - fee`; bound coinbase reward by chain `max_money`. Do not change subsidy policy. | C | No | No | Yes, for production mining |
| D4H-009 | Production-value monetary test vectors for 100 FBT, 1,050,000-block interval and 210,000,000 FBT maximum. | Current tests cover the provisional 500 FBT / 210,000-block profile. No test uses the full approved production schedule. | `src/test/monetary_tests.cpp:48-52,212-279`; `src/test/fairbit_tests.cpp:238-288`; D.4G test matrix Section 16. | Missing. Tests not run in D.4H. | Implementation detail within approved policy; test-only. | Add synthetic-rule production vectors and boundary tests to `src/test/monetary_tests.cpp` in Stage 1. No production chain type is needed. | C | No, but required for Stage 1 acceptance | No, but required for Stage 2 acceptance | Yes, as test evidence |
| D4H-010 | Production chain identity and production monetary parameters. No `ChainType::FAIRBIT` exists. | Production monetary values are not wired to a production chain class. Adding one affects consensus identity and is irreversible if genesis is created. | `src/util/chaintype.h`; `src/kernel/chainparams.cpp:698-701,791-794`. | Open external dependency. | Owner decisions on chain identity, network magic, ports, prefixes and production profile, in a separate phase. | Do not add `ChainType::FAIRBIT` in Stages 1 or 2. Use synthetic `MonetaryRules` and `Consensus::Params` in tests. Add production parameters only after separate approval. | D | No | No | Yes |
| D4H-011 | Production genesis block and genesis hash. | A production genesis commits to initial parameters and cannot be casually changed later. | No production genesis exists. Existing Fairbit genesis blocks are test-only (`src/kernel/chainparams.cpp` testnet/regtest classes). | Open external dependency. | Owner, with separate genesis design and approval. | Keep out of monetary Stages 1 and 2. Decide and approve in a separate production genesis phase. | D | No | No | Yes |
| D4H-012 | Production consensus activation mechanism and height. | Activation rules affect how and when production consensus is enforced. | No production activation exists. | Open external dependency. | Owner, with separate activation design. | Keep out of Stages 1 and 2. Decide under separate approval. | D | No | No | Yes |
| D4H-013 | Production difficulty/ASERT policy, target-spacing implementation, minimum chain work and checkpoints. | The 60-second production spacing is approved as monetary policy direction, but difficulty implementation, minimum chain work and checkpoints are separate consensus and network matters. | No production chain or ASERT implementation exists. Existing test spacing is 600 seconds (`src/kernel/chainparams.cpp:712,805`). | Open external dependency. | Owner, with separate difficulty/network design. | Keep out of monetary Stages 1 and 2. Decide with the production chain phase. | D | No | No | Yes |
| D4H-014 | Owner authorization of Stage 1 implementation/verification scope. | Stage 1 work cannot start without explicit owner authorization. | This report, Sections 11, 13, 14 and 19. | NOT AUTHORIZED. | Owner. | Authorize or decline the proposed Stage 1 scope in Section 19. | A | Yes | No | Yes, as a prerequisite |
| D4H-015 | Owner authorization of Stage 2 implementation/verification scope. | Stage 2 work cannot start without explicit owner authorization and should follow Stage 1. | This report, Sections 12, 13, 14 and 19. | NOT AUTHORIZED. | Owner. | Authorize Stage 2 only after Stage 1 acceptance gate passes, using the proposed scope in Section 19. | A | No | Yes | Yes, as a prerequisite |
| D4H-016 | Separate authorization for Stage 3 and later production-dependent work. | Mining hardening, production parameters, wallet/RPC integration, GUI/IPC and production launch require separate scopes and, for production identity, separate owner decisions. | Sections 16-20 of this report; D.4G stages. | NOT AUTHORIZED. | Owner. | Defer until Stage 2 gate passes and production identity decisions are made. Do not combine with Stage 1 or 2. | A | No | No | Yes |

Decision register count: 16 items. No owner decision is made or implied by this register.

## 8. Decision Authority Classification

| Category | Meaning | Decision IDs | Count |
|---|---|---|---:|
| A — Owner policy decision | Changes intended protocol policy, economic rules, compatibility commitments or project direction. Requires explicit owner approval. | D4H-002, D4H-004, D4H-014, D4H-015, D4H-016 | 5 |
| B — Engineering design decision | Can be resolved by qualified engineering within approved policy. | D4H-001, D4H-003, D4H-006 | 3 |
| C — Implementation detail | Can be decided during an authorized stage if approved policy is unchanged. | D4H-005, D4H-008, D4H-009 | 3 |
| D — External dependency | Depends on production chain identity, genesis, activation, difficulty, build availability or another governed decision. | D4H-007, D4H-010, D4H-011, D4H-012, D4H-013 | 5 |

Important boundaries:

- The engineering items (Category B) are not owner policy decisions. They must not be used to reopen D4D-001, D4D-002A, D4D-002B or D4D-003.
- The owner policy items (Category A) are genuine policy or scope choices. They must not be decided by engineering alone.
- Category D items are not blockers for Stages 1 and 2 because those stages can use synthetic `Consensus::MonetaryRules` and existing test chains.
- The implementation authorizations (D4H-014, D4H-015, D4H-016) remain not granted. A recommendation in this report is not approval.

## 9. D.4G Technical Findings Revalidation

The current source was inspected independently. D.4G findings remain accurate, with these precision notes.

| D.4G finding | D.4H verification | Result |
|---|---|---|
| `Consensus::MonetaryRules` carries `max_money`, `initial_subsidy`, `halving_interval`, `schedule`. | Present at `src/consensus/monetary.h:30-34`. `MoneyRange` at 36-39; `IsValid` at 41-54; `GetSubsidy` at 57-94. | Verified |
| Global `MAX_MONEY` is `21'000'000 * COIN` and is unchanged. | `src/consensus/amount.h:26`; `MoneyRange` at 27; `COIN` at 15; `CAmount` is `int64_t` at 12. | Verified |
| Fairbit test chains set `nMaxMoney = 210'000'000 * COIN`, 500 FBT initial subsidy, 210,000 interval, `FAIRBIT_ELIGIBLE_BLOCKS`, 600 s spacing. | `src/kernel/chainparams.cpp:698-701,712` and `791-794,805`. `nPowTargetSpacing = 10 * 60` in both test classes. | Verified |
| Consensus validation uses chain-specific `MonetaryRules`. | `CheckTransaction` at `src/consensus/tx_check.cpp:19-67`; `CheckTxInputs` at `src/consensus/tx_verify.cpp:170-220`; `GetValueOut` at `src/primitives/transaction.cpp:98-108`; `CheckBlock` at `src/validation.cpp:3921-3972` (calls `CheckTransaction` at 3965); `ConnectBlock` fee check at 2534-2538; coinbase check at 2602-2606; mempool pre-check at 890; mempool check at `src/txmempool.cpp:431,534`. | Verified |
| Global `MoneyRange()` is not used in consensus paths. | Search of `src/consensus`, `src/validation.cpp`, `src/kernel` found only the definition in `amount.h:27`, the member `money.MoneyRange(...)`, and the kernel's explicit Bitcoin-rules overload. | Verified |
| `GetBlockSubsidy` is shared by mining and validation. | Definition at `src/validation.cpp:1834-1837`; mining call at `src/node/miner.cpp:190`; validation coinbase call at `src/validation.cpp:2602`. | Verified |
| Miner fee accumulation lacks an explicit range check. | `src/node/miner.cpp:287` is `nFees += entry.GetFee();` with no adjacent bound. Lines 455-458 read chain `max_money` only for the fee threshold option. | Verified |
| Legacy/global defaults remain in RPC, money string parsing, signing and wallet headers. | `src/rpc/util.cpp:117-130`; `src/util/moneystr.cpp:45-48`; `src/script/sign.h:66-67,134`; `src/common/types.h:57`; `src/wallet/scriptpubkeyman.h:136,389`; `src/wallet/wallet.cpp:3016`. | Verified |
| `bitcoin-tx` uses the global limit. | `src/bitcoin-tx.cpp:557-566` local `AmountFromValue`; `MoneyRange` at 564; single-argument `ParseMoney` at 208; local call at 651. | Verified |
| GUI has stale 21-million BTC labels and uses chain max for its unit validator, but is not built. | `src/qt/forms/overviewpage.ui:195,221`; `src/qt/bitcoinunits.cpp:227-229`; CMakeCache `BUILD_GUI=OFF`. | Verified |
| IPC schema constant equals Bitcoin's limit; IPC is not built. | `src/ipc/capnp/mining.capnp:15`; `src/ipc/test/ipc_tests.cpp:29`; CMakeCache `ENABLE_IPC=OFF`. | Verified |
| No production `ChainType::FAIRBIT` exists. | `src/util/chaintype.h` contains only `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST`. | Verified |
| D.4G line reference `src/primitives/transaction.cpp:98-109`. | Function spans 98-108 (declaration at `src/primitives/transaction.h:337-338`). | Minor precision note; finding unchanged |
| D.4G historical untracked baseline 65 before, 66 after. | Current `-uall` path count is 66 before D.4H; default porcelain entries are 63 because `fairbit-docs/research/` is one directory entry. | Baseline remains consistent; counting method differs |
| Arithmetic result 34 nonzero eras, 20,999,999,988,450,000 satoshis, residual 11,550,000. | Recomputed with Python integer arithmetic only. | Verified |

Source inspection is not compilation or runtime verification. Phase D.4H did not build or run any test.

## 10. Current Monetary Architecture

### Global Bitcoin defaults

| Item | Value | Source |
|---|---|---|
| `CAmount` | `int64_t` | `src/consensus/amount.h:12` |
| `COIN` | `100'000'000` satoshis | `src/consensus/amount.h:15` |
| `MAX_MONEY` | `21'000'000 * COIN` = 2,100,000,000,000,000 satoshis | `src/consensus/amount.h:26` |
| `MoneyRange()` | `nValue >= 0 && nValue <= MAX_MONEY` | `src/consensus/amount.h:27` |

### Chain-aware value type

| Interface | Behaviour | Source |
|---|---|---|
| `Consensus::SubsidySchedule` | `BITCOIN_HALVING` and `FAIRBIT_ELIGIBLE_BLOCKS` | `src/consensus/monetary.h:17-23` |
| `MonetaryRules` fields | `max_money`, `initial_subsidy`, `halving_interval`, `schedule` | `src/consensus/monetary.h:30-34` |
| `MonetaryRules::MoneyRange` | `0 <= value <= max_money` | `src/consensus/monetary.h:36-39` |
| `MonetaryRules::IsValid` | Requires positive subsidy, positive interval, `max_money <= INT64_MAX / 2`, valid schedule | `src/consensus/monetary.h:41-54` |
| `MonetaryRules::GetSubsidy` | Bitcoin halving formula and Fairbit Interpretation A formula | `src/consensus/monetary.h:57-94` |
| `BitcoinMonetaryRules()` | Default Bitcoin rules; `static_assert` equals global `MAX_MONEY` | `src/consensus/monetary.h:98-104` |
| `Consensus::Params` monetary fields | `nSubsidyHalvingInterval`, `nMaxMoney`, `nInitialSubsidy`, `subsidy_schedule` | `src/consensus/params.h:91,93,95,97` |
| `Consensus::Params::GetMonetaryRules()` | Builds `MonetaryRules` from the chain's fields | `src/consensus/params.h:133-135` |

### Fairbit test-chain configuration

| Chain | Initial subsidy | Halving interval | Max money | Schedule | Spacing |
|---|---:|---:|---:|---|---:|
| `FAIRBIT_TESTNET` | 500 FBT | 210,000 | 210,000,000 FBT | `FAIRBIT_ELIGIBLE_BLOCKS` | 600 s |
| `FAIRBIT_REGTEST` | 500 FBT | 210,000 | 210,000,000 FBT | `FAIRBIT_ELIGIBLE_BLOCKS` | 600 s |

Sources: `src/kernel/chainparams.cpp:698-701,712` and `791-794,805`.

### Consensus call paths verified

- Block context-free check: `CheckBlock` obtains `money` at `src/validation.cpp:3924` and calls `CheckTransaction(*tx, tx_state, money)` at 3965.
- Transaction output check: `CheckTransaction` checks negative output at `src/consensus/tx_check.cpp:35-36`, individual limit at 37-38, and aggregate pre-addition limit at 39-40 against `money.max_money`.
- Input and fee check: `Consensus::CheckTxInputs` at `src/consensus/tx_verify.cpp:170-220` checks inputs with `money.MoneyRange` and pre-addition at 191-193, computes `tx.GetValueOut(money.max_money)` at 201, and checks the fee at 209-211.
- Output summation helper: `CTransaction::GetValueOut(CAmount max_money)` at `src/primitives/transaction.cpp:98-108` rejects negative, above-limit, and aggregate-overflow outputs and throws `std::runtime_error`.
- Block connection: `ConnectBlock` gets `money` at `src/validation.cpp:2298`, checks accumulated fees with `money.MoneyRange(txfee)` and pre-addition at 2534-2538, and checks coinbase output with `block.vtx[0]->GetValueOut(money.max_money)` at 2602-2606.
- Mempool validation: `MemPoolAccept` passes `money` to `CheckTxInputs` at `src/validation.cpp:890`. `CTxMemPool::check` takes `MonetaryRules` at `src/txmempool.cpp:431` and uses `CheckTxInputs` at 534.
- Policy argument parsing: `src/node/mempool_args.cpp:47,63,72,87` and `src/node/mining_args.cpp:67,69` use chain `GetMonetaryRules().max_money`.
- Kernel API: `src/kernel/bitcoinkernel.cpp:1557` uses explicit `BitcoinMonetaryRules()` for the context-free overload; line 1566 uses `params.GetMonetaryRules()` for the chain-aware overload.

### Non-consensus paths with Bitcoin defaults or deferred work

- RPC single-argument `AmountFromValue` and `ParseFeeRate` use `MAX_MONEY` (`src/rpc/util.cpp:117-130`). Production RPC callers inspected in `src/rpc/rawtransaction_util.cpp:135,248` and `src/rpc/mempool.cpp:130,145,383,1446,1454` pass chain `max_money`. Wallet RPC callers inspected in `src/wallet/rpc/coins.cpp:572-580`, `src/wallet/rpc/spend.cpp:228,573`, and `src/wallet/rpc/transactions.cpp:773` use chain rules.
- `bitcoin-tx` uses single-argument `ParseMoney` (`src/bitcoin-tx.cpp:208`) and local `AmountFromValue` with global `MoneyRange` (`src/bitcoin-tx.cpp:557-566`).
- Wallet: `src/wallet/wallet.cpp:3016` falls back to `MAX_MONEY` when `chain` is null. Most wallet paths use chain rules (`src/wallet/wallet.cpp:1736,2220,2264,3037-3111`; `src/wallet/receive.cpp:34,42,47,83,90,96,154`).
- Signing: `src/script/sign.h:66-67,134`, `src/common/types.h:57`, and `src/wallet/scriptpubkeyman.h:136,389` default to `MAX_MONEY`. Chain-aware wallet signing passes `chain().getMonetaryRules().max_money` at `src/wallet/wallet.cpp:2220`.
- GUI: validator uses chain max at `src/qt/bitcoinunits.cpp:229`. Labels are stale at `src/qt/forms/overviewpage.ui:195,221`.
- IPC: schema constant is `2100000000000000` at `src/ipc/capnp/mining.capnp:15`; assertion is at `src/ipc/test/ipc_tests.cpp:29`.

### Existing monetary test coverage

- `src/test/monetary_tests.cpp` (8 test cases currently): rules defaults and validity, Bitcoin subsidy preservation, provisional Fairbit subsidy vectors, parsing and compression boundaries, chain-aware fee argument parsing, cross-chain transaction checks, `GetValueOut` explicit limits, cross-chain `CheckTxInputs`.
- `src/test/fairbit_tests.cpp` (5 test cases): chain selection, network identity, provisional monetary schedule and supply, transaction/input limits, address/WIF separation.
- `src/test/kernel/test_kernel.cpp:1366-1382` tests chain-aware kernel `CheckTransaction` and Bitcoin-limit rejection versus Fairbit acceptance.
- No test currently uses the approved production profile (100 FBT, 1,050,000 blocks).

## 11. Stage 1 Scope Proposal

Proposed status: `PROPOSED — NOT APPROVED`.

### Assessment of the likely Stage 1 scope

The current source already contains the monetary rules type, the Fairbit Interpretation A branch, chain-specific `MoneyRange`, pre-addition guards, chain-aware overloads for money parsing and signing, and chain-aware RPC/wallet callers. Therefore Stage 1 should not rebuild or redesign the architecture. It should validate and protect the existing architecture, and add the missing production-value tests, without touching consensus source.

| Suggested Stage 1 item | Assessment | Stage 1 action |
|---|---|---|
| Monetary rules API review | `MonetaryRules` is complete for the approved rule set. | Read-only review. Record findings. No source change. |
| Chain-context propagation design | Consensus functions already take `MonetaryRules` explicitly. | Read-only review and tests of call paths. |
| Monetary helper interfaces | Chain-aware overloads exist in `ParseMoney`, `AmountFromValue`, `ParseFeeRate`, signing, wallet and RPC. | Read-only review. Add tests that verify chain-aware behaviour. Do not change legacy defaults. |
| Global versus chain-specific range-check separation | `MAX_MONEY` remains Bitcoin global; `MonetaryRules::MoneyRange` is chain-specific; static assertions protect Bitcoin defaults. | Add tests proving separation. Do not modify `amount.h`. |
| Type and arithmetic safety | `CAmount` is 64-bit signed; `IsValid` requires `max_money <= INT64_MAX / 2`; pre-addition guards exist. | Add boundary and overflow fixtures for production values. |
| Bitcoin compatibility | Existing Bitcoin defaults and subsidy tests exist. | Keep all existing tests passing. |
| Unit-test design for chain-specific monetary rules | Provisional tests exist; production profile vectors are missing. | Add production-profile test vectors using synthetic `MonetaryRules` and `Consensus::Params`. |

### Stage 1 definition

1. **Exact objective:** Validate and freeze the chain-specific monetary interface contract with production-value unit tests and an audited caller inventory. Confirm that the existing architecture carries the approved production rules without changing consensus behaviour, production chain identity, or legacy defaults.

2. **Source files potentially requiring changes:** None are expected for non-test source. No consensus source change is proposed. If a real defect is found, stop and request separate approval before any source edit.

3. **Allowed test file:** `src/test/monetary_tests.cpp` only, and only for test additions. No existing test case may be weakened or removed. `src/test/CMakeLists.txt` already registers the file (`src/test/CMakeLists.txt:70`) and must remain unchanged.

4. **Functions and interfaces involved (read-only inspection and test targets):** `Consensus::MonetaryRules`, `MoneyRange`, `IsValid`, `GetSubsidy`, `BitcoinMonetaryRules`, `Consensus::Params::GetMonetaryRules`, `GetBlockSubsidy`, `CheckTransaction`, `Consensus::CheckTxInputs`, `CTransaction::GetValueOut`, `ParseMoney`, `AmountFromValue`, `ParseFeeRate`, `SignTransaction`, `MutableTransactionSignatureCreator`, `SignOptions`, the kernel `CheckTransaction` overloads, wallet/RPC chain-aware monetary callers, and `interfaces::Chain::getMonetaryRules`.

5. **Files that must remain unchanged:** All source files, including `src/consensus/amount.h`, `src/consensus/monetary.h`, `src/consensus/params.h`, `src/consensus/tx_check.cpp`, `src/consensus/tx_verify.cpp`, `src/primitives/transaction.h`, `src/primitives/transaction.cpp`, `src/validation.cpp`, `src/kernel/chainparams.cpp`, `src/util/chaintype.h`, `src/node/miner.cpp`, all wallet/RPC/GUI/IPC/script/util sources, all other tests, all build configuration, all historical reports, and `build/`.

6. **Required new tests:**
   - Production rules fixture: `max_money = 210'000'000 * COIN`, `initial_subsidy = 100 * COIN`, `halving_interval = 1,050,000`, schedule `FAIRBIT_ELIGIBLE_BLOCKS`.
   - Subsidy boundaries: heights -1, 0, 1, 1,050,000, 1,050,001, 2,100,000, 2,100,001, 35,700,000, 35,700,001, and a large height; expected values 0, 0, 100 FBT, 100 FBT, 50 FBT, 50 FBT, 25 FBT, 25 FBT, 1 satoshi, 0, 0.
   - Total issuance over the 34 nonzero eras equals 20,999,999,988,450,000 satoshis; residual equals 11,550,000 satoshis.
   - Range tests: `MoneyRange(0)`, `MoneyRange(21'000'000'000'000'000)` true; `MoneyRange(21'000'000'000'000'001)` and negative false.
   - Isolation tests: the same rules object does not change global `MAX_MONEY`, global `MoneyRange(MAX_MONEY + 1)` is false, Bitcoin rules reject Fairbit-above-Bitcoin amounts, and synthetic Fairbit rules accept them.
   - Transaction tests: `CheckTransaction` and `GetValueOut` with synthetic production rules accept the maximum, reject maximum + 1, reject aggregate overflow, and preserve Bitcoin rejection.
   - Input/fee tests: `CheckTxInputs` with synthetic production rules accepts valid input/output/fee boundaries, rejects out-of-range inputs and fees, and prevents pre-addition overflow.
   - Legacy-default documentation tests: confirm that single-argument `ParseMoney`, single-argument `AmountFromValue`, and context-free signing still use Bitcoin's limit and are unchanged. This documents D4H-001 without changing behaviour.
   - Chain-aware overload tests: confirm chain-aware parsing/signing accept amounts above 21,000,000 FBT and up to 210,000,000 FBT, and reject above 210,000,000 FBT.

7. **Tests that must remain passing:** All existing tests in the built `test_bitcoin` binary, with specific attention to `monetary_tests`, `fairbit_tests`, `rpc_tests`, `util_tests`, `transaction_tests`, `script_tests`, `validation_tests`, `sighash_tests`, `txvalidationcache_tests`, `wallet_tests` and kernel tests. The historical D.3.1 result (154 passed, 1 skipped, 5 not run) is reference only. Actual runs must be recorded for the authorized phase.

8. **Dependencies:** Existing `build/` environment and owner authorization D4H-014. No dependency on a production `ChainType::FAIRBIT`, genesis, activation, difficulty, or open owner policy decisions D4H-002 and D4H-004.

9. **Risks:** Scope creep into non-test source; confusing synthetic production rules with a production chain; weakening existing tests; build or source drift; assuming the historical test count is current; treating test completion as implementation authorization.

10. **Acceptance criteria:** Only authorized test additions exist; all required new tests pass; all existing monetary, Bitcoin and Fairbit regression tests pass; consensus source, non-test source, tests other than additions, build configuration and historical reports are unchanged; a Stage 1 report records exact commands, exit codes, test names/results, diff stat and preservation checks; no production chain type or network parameters were added.

11. **Explicit exclusions:** No production `ChainType::FAIRBIT`; no `src/kernel/chainparams.cpp` or `src/util/chaintype.h` changes; no genesis, magic, ports, prefixes, activation, difficulty, ASERT, checkpoints or minimum chain work; no change to `MAX_MONEY`, `MoneyRange`, `MonetaryRules`, `Consensus::Params` or consensus validation; no change to provisional test-chain values; no legacy default or `bitcoin-tx` policy change; no miner, wallet, RPC, GUI or IPC source changes; no build configuration change.

### Can Stage 1 proceed without production `ChainType::FAIRBIT`?

Yes. The required monetary types are standalone value types. `Consensus::MonetaryRules` can be constructed directly in tests, and `Consensus::Params` can be constructed with arbitrary monetary fields. `GetBlockSubsidy`, `CheckTransaction`, `CheckTxInputs` and `GetValueOut` take `Consensus::Params` or `MonetaryRules` directly and do not require a registered chain type. Existing tests already use synthetic `Consensus::MonetaryRules` (`src/test/monetary_tests.cpp:58-65`) and synthetic `Consensus::Params` (`src/test/monetary_tests.cpp:121-130`). No production chain type is needed for Stage 1.

## 12. Stage 2 Scope Proposal

Proposed status: `PROPOSED — NOT APPROVED` and conditional on Stage 1 passing Gate G1.

### Objective

Verify that the approved Fairbit monetary maximum is consistently enforced in consensus-critical transaction and block validation, and add consensus-level tests for the production rules. Do not modify subsidy policy or production network configuration.

### Current behaviour and required behaviour

| File | Function | Current behaviour | Required behaviour | Why needed | Consensus implication | Test coverage | Depends on Stage 1? |
|---|---|---|---|---|---|---|---|
| `src/consensus/tx_check.cpp` | `CheckTransaction` (19-67) | Checks negative output at 35-36; individual limit `money.max_money` at 37-38; aggregate pre-addition `nValueOut > money.max_money - txout.nValue` at 39-40. | Continue to enforce chain-specific individual and aggregate limits with pre-addition checks. | Consensus output validation must use the active chain's maximum, not Bitcoin's. | Consensus-critical. No source change currently proposed. | Add production-rule boundary tests in `monetary_tests.cpp`. | Stage 1 provides rules fixture and style. |
| `src/consensus/tx_verify.cpp` | `Consensus::CheckTxInputs` (170-220) | Checks each input with `money.MoneyRange(coin.out.nValue)` and pre-addition at 191-193; computes output with `tx.GetValueOut(money.max_money)` at 201; checks fee with `money.MoneyRange(txfee_aux)` at 209-211. | Continue to enforce input, output and fee limits in chain rules. | Prevents invalid input totals and fees and prevents overflow. | Consensus-critical. No source change currently proposed. | Add input/fee boundary tests, including overflow case. | Uses Stage 1 fixture. |
| `src/primitives/transaction.cpp` | `CTransaction::GetValueOut(CAmount max_money)` (98-108) | Rejects negative, above-`max_money`, and aggregate-overflow outputs using pre-addition check; throws on failure. | Keep explicit `max_money` parameter and pre-addition guard. | Shared helper must not revert to global `MAX_MONEY`. | Consensus-critical helper. No source change currently proposed. | Add explicit production-max, max+1, overflow tests. | Uses Stage 1 fixture. |
| `src/validation.cpp` | `CheckBlock` (3921-3972) | Obtains `money` at 3924 and calls `CheckTransaction(*tx, tx_state, money)` at 3965. | Continue passing chain rules to transaction checks. | Block validation must use chain rules. | Consensus-critical. No source change currently proposed. | Add block-level context-free production-rule test using synthetic `Consensus::Params`. | Uses Stage 1 fixture. |
| `src/validation.cpp` | `ConnectBlock` fee and coinbase checks (2298, 2534-2538, 2602-2606) | Gets `money` at 2298; checks accumulated fee range and pre-add at 2534-2538; computes `blockReward = nFees + GetBlockSubsidy(...)` at 2602 and compares `GetValueOut(money.max_money)` at 2603-2606. | Keep chain-bound fee and coinbase checks. Confirm no overflow: `nFees <= money.max_money`, subsidy bounded, `IsValid` bounds `max_money <= INT64_MAX / 2`. | Coinbase must not exceed subsidy plus fees; accumulated fees must stay within chain limit. | Consensus-critical. No source change currently proposed. | Use existing Fairbit regtest coinbase boundaries plus synthetic-rule reasoning; add tests where feasible. | Conditional on Stage 1 gate. |
| `src/validation.cpp` | `GetBlockSubsidy` (1834-1837) | Delegates to `consensusParams.GetMonetaryRules().GetSubsidy(nHeight)`. | Do not change subsidy policy. Confirm mining and validation share this function. | Subsidy must come from chain rules. | Consensus-critical. Source change is out of scope unless separately authorized. | Production subsidy vectors in Stage 1; agreement checks later in Stage 3. | Stage 1 vectors. |
| `src/validation.cpp` | `MemPoolAccept` pre-checks (890) | Passes `money` to `CheckTxInputs`. | Continue chain-aware mempool validation. | Mempool must not accept transactions that violate chain limits. | Non-consensus policy aligned with consensus. No change proposed. | Add test coverage where practical. | Stage 1 fixture. |
| `src/txmempool.cpp` | `CTxMemPool::check` (431, 534) | Accepts `MonetaryRules` and passes it to `CheckTxInputs`. | Continue chain-aware mempool internal check. | Prevents chain-rule mismatch inside mempool consistency check. | Non-consensus internal check. No change proposed. | Existing tests plus review. | Stage 1 review. |
| `src/node/mempool_args.cpp`, `src/node/mining_args.cpp` | Fee argument parsing (47,63,72,87; 67,69) | Use `GetMonetaryRules().max_money`. | Keep chain-aware parsing. | Avoid rejecting valid Fairbit fee values. | Policy/startup, not consensus. No change proposed. | Existing tests; Stage 1 review. | Stage 1 review. |

### Changes proposed for Stage 2

No baseline consensus source change is justified by the inspection. The consensus paths already accept and propagate `MonetaryRules`.

Stage 2 is therefore proposed as:

1. **Consensus verification and test additions** using the Stage 1 fixture:
   - Add tests to `src/test/monetary_tests.cpp` for `CheckTransaction`, `CheckTxInputs`, `GetValueOut` and `CheckBlock` with synthetic production rules.
   - Add chain-isolation tests to `src/test/fairbit_tests.cpp` where the existing Fairbit test chain is a useful fixture. These tests must not claim to test the production chain itself.
   - Verify `GetBlockSubsidy` agreement for production values at the boundary heights and that the schedule totals match the approved result.
2. **Conditional defect rule:** If any test or review proves a real consensus defect, stop Stage 2. Do not patch consensus code under the baseline Stage 2 scope. Submit a separate, explicitly authorized defect scope naming the exact function and required change.
3. **No subsidy-policy change and no production network change:** `src/consensus/monetary.h` logic, production `ChainType`, `chainparams.cpp`, genesis, activation, difficulty and network identity remain out of scope.

### Miner fee accumulation: Stage 2 or separate mining stage?

Recommendation: separate Stage 3. Miner fee accumulation in `src/node/miner.cpp:287` is miner-side application code, not consensus validation. Consensus already rejects an over-limit accumulated fee at `src/validation.cpp:2534-2538`. Hardening the miner is necessary for production mining but is not required for consensus correctness. Keep it out of Stage 2 so that Stage 2 stays focused on consensus validation verification.

### Stage 2 dependencies and exclusions

- **Dependencies:** Stage 1 Gate G1 must pass. Tests can use synthetic production rules and existing Fairbit test-chain fixtures. No production `ChainType::FAIRBIT` is required.
- **Exclusions:** No `MAX_MONEY` change, no global `MoneyRange` change, no subsidy formula change, no production chain parameters, no miner fee hardening, no wallet/RPC/GUI/IPC source changes, no test-chain parameter changes.

## 13. Stage 1 and Stage 2 File-Level Authorization Matrix

No file changes are permitted in Phase D.4H. The entries below are proposed boundaries for future phases. "Allowed if authorized" is not actual authorization.

| Path | Relevant functions or structures | Proposed action | Reason | Stage assignment | Risk level |
|---|---|---|---|---|---|
| `src/consensus/amount.h` | `CAmount`, `COIN`, `MAX_MONEY`, `MoneyRange` | READ-ONLY INSPECTION ONLY | Bitcoin global default must not change. | Stage 1, Stage 2 | Critical |
| `src/consensus/monetary.h` | `SubsidySchedule`, `MonetaryRules`, `MoneyRange`, `IsValid`, `GetSubsidy`, `BitcoinMonetaryRules` | READ-ONLY INSPECTION ONLY | Already implements Interpretation A and chain-specific limits. Any change is consensus-critical and needs separate approval. | Stage 1, Stage 2 | Critical |
| `src/consensus/params.h` | `Params::nSubsidyHalvingInterval`, `nMaxMoney`, `nInitialSubsidy`, `subsidy_schedule`, `GetMonetaryRules` | READ-ONLY INSPECTION ONLY | Fields and accessor already exist. | Stage 1, Stage 2 | Critical |
| `src/consensus/tx_check.cpp` | `CheckTransaction` | READ-ONLY INSPECTION ONLY | Already uses `money.max_money` with pre-addition guard. | Stage 2 | Critical |
| `src/consensus/tx_check.h` | `CheckTransaction` declaration | READ-ONLY INSPECTION ONLY | Already takes `MonetaryRules`. | Stage 2 | Critical |
| `src/consensus/tx_verify.cpp` | `Consensus::CheckTxInputs` | READ-ONLY INSPECTION ONLY | Already checks input, output and fee bounds with chain rules. | Stage 2 | Critical |
| `src/consensus/tx_verify.h` | `CheckTxInputs` declaration | READ-ONLY INSPECTION ONLY | Already takes `MonetaryRules`. | Stage 2 | Critical |
| `src/primitives/transaction.cpp` | `CTransaction::GetValueOut` | READ-ONLY INSPECTION ONLY | Takes explicit `max_money`; pre-addition guard present. | Stage 2 | Critical |
| `src/primitives/transaction.h` | `GetValueOut` declaration | READ-ONLY INSPECTION ONLY | Explicit limit parameter present. | Stage 2 | Critical |
| `src/validation.cpp` | `GetBlockSubsidy`, `CheckBlock`, `ConnectBlock`, `MemPoolAccept` checks | READ-ONLY INSPECTION ONLY | Chain-aware paths verified. Any defect needs separate approval. | Stage 2 | Critical |
| `src/txmempool.cpp`, `src/txmempool.h` | `CTxMemPool::check` | READ-ONLY INSPECTION ONLY | Already receives `MonetaryRules`. | Stage 2 | High |
| `src/node/mempool_args.cpp`, `src/node/mining_args.cpp` | Fee argument parsing | READ-ONLY INSPECTION ONLY | Already use chain `max_money`. | Stage 2 | High |
| `src/kernel/bitcoinkernel.cpp`, `src/kernel/bitcoinkernel_wrapper.h` | Context-free and chain-aware `CheckTransaction` overloads | READ-ONLY INSPECTION ONLY | Bitcoin default and chain-aware overload are explicit. | Stage 1, Stage 2 | Medium |
| `src/interfaces/chain.h`, `src/node/interfaces.cpp` | `getMonetaryRules` | READ-ONLY INSPECTION ONLY | Chain context interface already exposes monetary rules. | Stage 1 | Medium |
| `src/consensus/amount.h` | Global `MoneyRange` | OUT OF SCOPE / REQUIRES SEPARATE OWNER APPROVAL for any change | Must stay Bitcoin-only. | Stage 1, Stage 2 | Critical |
| `src/kernel/chainparams.cpp` | `FairbitTestNetParams`, `FairbitRegTestParams`, any future production class | OUT OF SCOPE; REQUIRES SEPARATE OWNER APPROVAL | Provisional test values must remain unchanged. Production parameters need chain identity approval. | Stage 3 or later | Critical |
| `src/util/chaintype.h` | `ChainType` | OUT OF SCOPE; REQUIRES SEPARATE OWNER APPROVAL | Adding production `ChainType::FAIRBIT` is production identity work. | Stage 3 or later | Critical |
| `src/node/miner.cpp` | `BlockAssembler::CreateNewBlock`, `AddToBlock` | OUT OF SCOPE for Stage 1/2; allowed only if Stage 3 is separately authorized | Fee accumulation hardening is mining work, not consensus validation. | Stage 3 | High |
| `src/rpc/util.cpp` | `AmountFromValue`, `ParseFeeRate` | READ-ONLY INSPECTION ONLY | Legacy default policy is D4H-001; no change in Stage 1/2. | Stage 4 | High |
| `src/rpc/rawtransaction_util.cpp`, `src/rpc/rawtransaction.cpp`, `src/rpc/mempool.cpp`, `src/rpc/blockchain.cpp` | Chain-aware amount parsing callers | READ-ONLY INSPECTION ONLY; audit in Stage 4 | Production callers use chain `max_money`; full audit deferred. | Stage 4 | Medium |
| `src/wallet/wallet.cpp`, `src/wallet/receive.cpp`, `src/wallet/rpc/coins.cpp`, `src/wallet/rpc/spend.cpp`, `src/wallet/rpc/transactions.cpp` | Wallet monetary checks and fallback at line 3016 | READ-ONLY INSPECTION ONLY | Fallback and policy audit are D4H-003; Stage 4 work. | Stage 4 | High |
| `src/wallet/scriptpubkeyman.h`, `src/script/sign.h`, `src/script/sign.cpp`, `src/common/types.h` | Default `MAX_MONEY` signing parameters and `SignOptions::max_money` | READ-ONLY INSPECTION ONLY | Legacy defaults are D4H-001; callers already pass chain max where required. | Stage 4 | Medium |
| `src/util/moneystr.cpp`, `src/util/moneystr.h` | `ParseMoney` overloads | READ-ONLY INSPECTION ONLY | Global default is deliberate legacy behaviour; policy D4H-001. | Stage 4 | Medium |
| `src/bitcoin-tx.cpp` | Local `AmountFromValue`, single-argument `ParseMoney` | READ-ONLY INSPECTION ONLY; owner decision D4H-002 required | Offline tool policy is an owner decision. | Stage 4 or separate tool phase | Medium |
| `src/qt/forms/overviewpage.ui` | Stale 21-million BTC labels at lines 195, 221 | OUT OF SCOPE for Stage 1/2; allowed only in an authorized GUI phase | Stale UI text; GUI is not built. | Stage 5 | Low |
| `src/qt/bitcoinunits.cpp` | `BitcoinUnits::maxMoney` | READ-ONLY INSPECTION ONLY | Already uses chain monetary rules. | Stage 5 | Low |
| `src/qt/*` (other GUI files) | Amount entry, display and unit text | OUT OF SCOPE for Stage 1/2; requires GUI build and D4H-004 | Unit naming and GUI verification are separate owner/build dependencies. | Stage 5 | Medium |
| `src/ipc/capnp/mining.capnp`, `src/ipc/test/ipc_tests.cpp` | `maxMoney` schema constant and static assertion | OUT OF SCOPE for Stage 1/2; requires IPC build and D4H-006 | IPC design and verification are separate work. | Stage 5 | High |
| `src/test/monetary_tests.cpp` | Production rules fixture, subsidy vectors, range, transaction, input, parsing and signing tests | ALLOWED FOR TEST ADDITIONS IF AUTHORIZED | Primary location for Stage 1 and Stage 2 monetary tests. No existing test may be removed or weakened. | Stage 1 and Stage 2 | Low |
| `src/test/fairbit_tests.cpp` | Existing Fairbit chain tests and monetary limit tests | ALLOWED FOR TEST ADDITIONS IF AUTHORIZED for Stage 2 only | Consensus/chain-fixture tests using existing test chains. | Stage 2 | Low |
| `src/test/CMakeLists.txt` | Test source registration | READ-ONLY INSPECTION ONLY | `monetary_tests.cpp` and `fairbit_tests.cpp` are already registered at lines 70-71. | Stage 1, Stage 2 | Low |
| `test/functional/feature_fairbit_regtest.py`, `test/functional/feature_fairbit_testnet.py` | Functional tests using provisional 500 FBT values | OUT OF SCOPE for Stage 1/2; regression only in Stage 6 | Current tests match the preserved provisional profile. Production tests do not exist yet. | Stage 6 | Medium |
| `src/test/fuzz/*`, `src/bench/*` | Monetary/fuzz/benchmark callers | OUT OF SCOPE for Stage 1/2; read-only inspection only | Fuzzing and benchmarks are not built. | Later build/fuzz phase | Medium |
| `build/CMakeCache.txt`, `build/` | Build configuration and artifacts | OUT OF SCOPE; no edits in D.4H or Stages 1/2 | GUI, IPC, fuzz and bench are disabled. Build setup changes need separate approval. | Later build setup | High |
| `fairbit-docs/PHASE_D4H_OUTSTANDING_DECISIONS_AND_IMPLEMENTATION_AUTHORIZATION_READINESS.md` | This report | CREATED IN D.4H; no further changes by later stages | Only authorized file in Phase D.4H. | D.4H only | Low |
| Existing historical reports in `fairbit-docs/` | Prior phase reports | READ-ONLY INSPECTION ONLY | Preservation requirement. No historical report may be edited. | All stages | Low |

Blanket directory authorization is not proposed. Any file or function not explicitly listed as allowed in the relevant authorization is prohibited.

## 14. Acceptance Gates

### Gate G1 — Stage 1 acceptance

| Gate element | Requirement |
|---|---|
| Required tests | All new production-value, range, isolation, transaction, input/fee, parsing and signing tests in the approved Stage 1 scope; all existing monetary and Bitcoin regression tests. |
| Expected results | Production subsidy boundaries match Section 6; total issuance is 20,999,999,988,450,000 satoshis; residual is 11,550,000 satoshis; global `MAX_MONEY` stays 2,100,000,000,000,000 satoshis; synthetic Fairbit rules accept up to 21,000,000,000,000,000 satoshis and reject one satoshi above; Bitcoin rules reject values above 2,100,000,000,000,000 satoshis; all existing tests pass. |
| Failure conditions | Any arithmetic mismatch; acceptance of an above-limit amount; rejection of a valid boundary amount; Bitcoin behaviour change; test failure; compile failure; unexpected source file change; production chain type added; provisional test parameter changed. |
| Regression requirements | All existing `monetary_tests`, `fairbit_tests`, Bitcoin subsidy tests, RPC parsing tests, util parsing tests, transaction tests, script/sign tests and available wallet tests must remain passing. Historical D.3.1 results are not a substitute for a current run. |
| Required source review | Review the diff: only allowed test additions may exist. Confirm no consensus or non-test source change. Confirm no global default change. Confirm production rules exist only as test fixtures, not as a chain registration. Confirm the test-case count and every test name. |
| Required documentation | One Stage 1 implementation/verification report with exact commands, exit codes, build/test results, list of new test cases, diff stat, and preservation check. |
| Owner review requirements | Owner reviews the evidence and explicitly decides whether to authorize Stage 2. Passing Stage 1 does not authorize Stage 2 by itself. |
| Conditions for stopping work | Any defect requiring source change; any unexpected repository change; any test regression that cannot be explained as unrelated; any scope ambiguity; any attempt to add production chain identity. |
| Evidence required before Stage 2 | Gate G1 report, complete test output with exit codes, diff limited to allowed test file, no consensus source changes, independent check of the arithmetic vectors, and written owner authorization for Stage 2. |

A passing unit test alone is not sufficient evidence of consensus correctness. Before leaving Stage 1, the owner must also have the source review evidence showing that the consensus call paths still accept and pass `MonetaryRules` explicitly and that no global default was introduced.

### Gate G2 — Stage 2 acceptance

| Gate element | Requirement |
|---|---|
| Required tests | Consensus-level tests for `CheckTransaction`, `CheckTxInputs`, `GetValueOut`, `CheckBlock`, production subsidy agreement and chain isolation; regression suites for Bitcoin, Fairbit provisional profile and existing consensus/mempool/wallet tests. |
| Expected results | Approved production maximum accepted at the boundary and rejected above; aggregate output overflow rejected before addition; input/fee overflow rejected; Bitcoin rules unchanged; provisional test profile unchanged; `GetBlockSubsidy` returns the verified production schedule for synthetic production params; mining and validation share the subsidy function. |
| Failure conditions | Any consensus path accepting above chain maximum; any rejection of a valid amount within chain maximum; global-limit fallback in a consensus path; subsidy mismatch; arithmetic overflow; Bitcoin regression; unexpected consensus source diff; any production chain or genesis addition. |
| Regression requirements | Existing Bitcoin and Fairbit monetary behaviour must remain unchanged. Existing functional tests must still match the preserved provisional profile. Any test failure requires a root-cause report. |
| Required source review | Line-level review of all consensus monetary call paths and any test fixtures; confirm no change to `src/consensus/amount.h`, `src/consensus/monetary.h`, `src/consensus/params.h`, `src/consensus/tx_check.cpp`, `src/consensus/tx_verify.cpp`, `src/primitives/transaction.cpp` or `src/validation.cpp` unless a separately approved defect scope exists. |
| Required documentation | One Stage 2 verification report with commands, exit codes, test results, source-diff confirmation, call-path review, boundary evidence and preservation check. |
| Owner review requirements | Owner reviews the Stage 2 evidence and explicitly decides whether to authorize Stage 3. Stage 2 completion does not authorize production chain identity, genesis, activation, difficulty, wallet/RPC, GUI/IPC or launch. |
| Conditions for stopping work | Any proven consensus defect; any need to edit consensus source; any scope expansion; any unexpected repository change; any failure of Bitcoin or Fairbit regression tests. |
| Evidence required before Stage 3 | G2 report; all consensus tests passing; zero consensus source diff (or separately approved defect fix fully reviewed); updated risk register; owner authorization for Stage 3 and separate production identity decisions where needed. |

## 15. Build and Test Readiness

### Historical evidence (D.3.1, 2026-12-18)

| Item | Historical result | D.4H status |
|---|---|---|
| Build | `make -j12 test_bitcoin` exit 0; `bitcoind`, `bitcoin-cli`, `bitcoin-tx`, `bitcoin-wallet` built | Recorded in D.3.1; not rerun |
| CTest | 154 passed, 1 skipped (`script_assets_tests`), 5 not run (auxiliary univalue/secp256k1/fuzz discovery entries) | Historical only; not rerun |
| `monetary_tests` | Reported 10/10 passing | Current source has 8 test cases; discrepancy not resolved |
| `fairbit_tests` | Reported 5/5 passing | Current source has 5 test cases |
| Functional tests | `feature_fairbit_testnet.py` and corrected `feature_fairbit_regtest.py` passed | Historical only; not rerun |
| IPC | `ENABLE_IPC=OFF`, no `capnp` binary; not built or run | Confirmed by current CMakeCache |
| GUI | Disabled in D.3.1 | Confirmed `BUILD_GUI=OFF` |
| Fuzz | Disabled in D.3.1 | Confirmed `BUILD_FOR_FUZZING=OFF`, `BUILD_FUZZ_BINARY=OFF` |

### Current observed build configuration (inspected only)

| Setting | Value |
|---|---|
| `BUILD_DAEMON` | ON |
| `BUILD_CLI` | ON |
| `BUILD_WALLET_TOOL` | ON |
| `BUILD_TESTS` | ON |
| `BUILD_BENCH` | OFF |
| `BUILD_GUI` | OFF |
| `ENABLE_IPC` | OFF |
| `BUILD_FOR_FUZZING` | OFF |
| `BUILD_FUZZ_BINARY` | OFF |

Existing `build/bin` contains `bitcoind`, `bitcoin-cli`, `bitcoin-tx`, `bitcoin-wallet` and `test_bitcoin`. `ctest --test-dir build -N` lists 160 test entries. These facts are inspection results, not a claim that the tests pass.

### Test availability and stage needs

| Question | Answer |
|---|---|
| Which test targets are available? | Core unit-test binary `test_bitcoin` and node binaries are present; CTest has 160 entries. GUI, IPC and fuzz targets are not built. |
| Which tests are necessary for Stage 1? | `monetary_tests` with added production-value tests; existing `fairbit_tests`; Bitcoin subsidy/transaction/script/RPC/util regression tests; wallet tests where available. |
| Which tests are necessary for Stage 2? | Consensus monetary tests for `CheckTransaction`, `CheckTxInputs`, `GetValueOut`, `CheckBlock`; subsidy boundary/agreement tests; Bitcoin and provisional Fairbit regression suites; functional regression where practical. |
| Which build configurations are missing? | GUI (`BUILD_GUI=OFF`), IPC (`ENABLE_IPC=OFF`, no `capnp`), fuzzing (`BUILD_FUZZ_BINARY=OFF`), benchmarks (`BUILD_BENCH=OFF`), and auxiliary CTest test binaries noted in D.3.1. |
| Do GUI and IPC verification require separate setup work? | Yes. Both require separate build/setup authorization and verification in later stages. They do not block Stages 1 or 2. |
| Is a production Fairbit chain type necessary? | No for Stages 1 and 2. Synthetic `MonetaryRules` and `Consensus::Params` are sufficient for unit-level production rules. Existing `FAIRBIT_TESTNET` and `FAIRBIT_REGTEST` remain the chain fixtures for provisional-profile checks. |

No tests were run in Phase D.4H. No dependencies were installed. No build configuration was changed. The difference between D.3.1's reported 10 `monetary_tests` cases and the current 8 test cases is recorded as an unresolved evidence gap and must be checked at the start of an authorized Stage 1.

## 16. Production Chain Dependency Boundary

Verified source state:

- `src/util/chaintype.h` defines `MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`, `FAIRBIT_TESTNET`, `FAIRBIT_REGTEST`. There is no production `ChainType::FAIRBIT`.
- `src/kernel/chainparams.cpp` has `FairbitTestNetParams` and `FairbitRegTestParams`. It has no production Fairbit class.
- The existing Fairbit genesis blocks are test-only. Production genesis, genesis hash, network magic, ports, address prefixes, activation, difficulty and chain work are not defined.

| Work area | Independent of production chain identity? | Boundary |
|---|---|---|
| Stage 1 monetary API verification and synthetic production-value tests | Yes | Uses `MonetaryRules` and `Consensus::Params` directly. No production chain registration. |
| Stage 2 consensus validation verification and tests | Yes | Uses synthetic rules/params and existing test-chain fixtures. Does not create a production chain. |
| Stage 3 miner fee hardening | Yes for generic miner arithmetic hardening | Must not bake in production chain parameters. Production monetary profile wiring needs separate identity approval. |
| Production monetary parameters (`100 FBT`, `1,050,000`, `210,000,000`, `FAIRBIT_ELIGIBLE_BLOCKS`) attached to a production chain class | No | Requires separate owner approval of production chain identity and parameters. |
| Production genesis block and hash | No | Separate owner decision and irreversible design. |
| Production network magic bytes, ports and address prefixes | No | Separate owner decision. |
| Production consensus activation mechanism and height | No | Separate owner decision. |
| Production target-spacing implementation, difficulty/ASERT, minimum chain work and checkpoints | No | Separate owner decision. |
| Mainnet launch, release and exchange readiness | No | Separate owner decision; not part of monetary implementation stages. |

Explicitly outside D.4H and outside the proposed Stage 1 and Stage 2 authorizations:

- Production genesis block and hash.
- Production network magic.
- Address prefixes and bech32 HRP.
- P2P and RPC ports.
- Consensus activation.
- Difficulty adjustment and ASERT.
- Minimum chain work.
- Checkpoints.
- Mainnet launch and exchange readiness.
- Any premine or allocation change (none is approved).

No values are assumed for any of these matters.

## 17. Deferred Wallet, RPC, GUI and IPC Work

These application-layer items are deferred. They must not expand Stage 1 or Stage 2.

| Area | Current state | Deferred work | Recommendation |
|---|---|---|---|
| Wallet monetary range checks | Chain-aware in `src/wallet/receive.cpp` and most of `src/wallet/wallet.cpp`; fallback to `MAX_MONEY` at `src/wallet/wallet.cpp:3016` when `chain` is null. | Resolve D4H-003; ensure Fairbit wallet always has chain context; add production-value wallet tests. | Stage 4, after Stage 2. |
| RPC amount validation | Chain-aware overloads exist; production RPC callers inspected pass chain `max_money`; single-argument overloads still use `MAX_MONEY` (`src/rpc/util.cpp:117-130`). | Complete call-site audit for every RPC; ensure Fairbit RPC uses chain-aware overloads; add tests for values above 21,000,000 FBT up to 210,000,000 FBT and above-limit rejection. | Stage 4, after policy D4H-001. |
| CLI transaction construction (`bitcoin-tx`) | Uses global `MoneyRange` and single-argument `ParseMoney` (`src/bitcoin-tx.cpp:208,557-566,651`). | Owner decision D4H-002. Keep Bitcoin compatibility or add an explicit chain-aware mode in a later authorized phase. | Defer to Stage 4 or separate tool phase. |
| GUI amount entry | Validator uses chain `max_money` (`src/qt/bitcoinunits.cpp:227-229`); GUI not built. | Build and test GUI in Stage 5; verify chain-aware entry limits. | Stage 5. |
| GUI labels and formatting | Stale `21 000 000.00000000 BTC` labels at `src/qt/forms/overviewpage.ui:195,221`; display unit is Bitcoin-derived. | Owner decision D4H-004 on display unit naming; replace hard-coded labels; build and verify GUI. | Stage 5. |
| IPC schemas and interfaces | Schema constant equals Bitcoin limit (`src/ipc/capnp/mining.capnp:15`); test assertion at `src/ipc/test/ipc_tests.cpp:29`; IPC not built. | Resolve D4H-006; ensure node enforces chain rules across IPC; build/test with capnp. | Stage 5. |
| Serialization boundaries | Amounts use 64-bit `CAmount`; no wire or wallet format change is needed for values up to 210,000,000 FBT. | Verify wallet/RPC serialization round-trips at production boundaries in Stage 4/6. | Stage 4 and Stage 6. |

Where a valid consensus transaction can still be rejected by an application layer:

- `bitcoin-tx` rejects valid Fairbit amounts above 21,000,000 FBT because it uses global `MoneyRange`.
- Any RPC or wallet helper called through a single-argument overload without chain `max_money` would apply Bitcoin's limit. Inspected production RPC callers pass chain `max_money`; a full audit is still required.
- Signing helpers use `MAX_MONEY` defaults when the caller does not pass `max_money`. Chain-aware wallet signing passes chain max at `src/wallet/wallet.cpp:2220`; legacy/offline callers keep Bitcoin's default.
- IPC's schema constant must not be used as a Fairbit chain limit; the node must enforce chain `MonetaryRules`.

Recommended later sequence: resolve D4H-001, D4H-002 and D4H-003 for wallet/RPC/tool work in Stage 4; resolve D4H-004 and D4H-006 for GUI/IPC in Stage 5; run integration and functional coverage in Stage 6.

## 18. Deferred Mining and Subsidy Work

### Verification of D.4G findings

- `GetBlockSubsidy` is shared by mining and validation:
  - Definition: `src/validation.cpp:1834-1837`, returns `consensusParams.GetMonetaryRules().GetSubsidy(nHeight)`.
  - Mining: `src/node/miner.cpp:190` computes `block_reward = nFees + GetBlockSubsidy(nHeight, chainparams.GetConsensus())`.
  - Validation: `src/validation.cpp:2602` computes `blockReward = nFees + GetBlockSubsidy(pindex->nHeight, params.GetConsensus())`.
- Miner fee accumulation needs explicit hardening:
  - `src/node/miner.cpp:287`: `nFees += entry.GetFee();` has no adjacent range or overflow check.
  - `src/node/miner.cpp:190-192`: `block_reward` is assigned directly to the coinbase output and `block_reward_remaining` without a separate bound.
  - Consensus rechecks accumulated fees at `src/validation.cpp:2534-2538`, so this is a miner-side defect risk, not a consensus acceptance loop.
  - `src/node/miner.cpp:455-458` reads chain `max_money` for fee threshold validation.

### Recommendation: separate Stage 3

Mining and subsidy hardening should be a distinct Stage 3, after the Stage 2 gate and under a separate owner authorization. It should not be folded into Stage 2. Production chain parameters and production identity must remain a separate decision from generic miner hardening.

Required Stage 3 source areas if authorized:

- `src/node/miner.cpp`: `BlockAssembler::AddToBlock` and coinbase construction in `CreateNewBlock`.
- `src/test/fairbit_tests.cpp` and/or `src/test/monetary_tests.cpp`: mining and subsidy boundary tests.
- Read-only verification of `src/validation.cpp` `GetBlockSubsidy` and `ConnectBlock` agreement.

Planned Stage 3 safeguards (proposed, not authorized):

- Before fee accumulation in `AddToBlock`: require `entry.GetFee() >= 0`, `entry.GetFee() <= money.max_money`, and `nFees <= money.max_money - entry.GetFee()` using chain `MonetaryRules`; skip or reject the chunk on failure.
- Bound coinbase construction: ensure `nFees + subsidy` cannot overflow and does not exceed `money.max_money`; reject or fail safely if it would.
- Keep `GetBlockSubsidy` and the subsidy schedule unchanged. Add boundary tests for production values at heights -1, 0, 1, 1,050,000, 1,050,001, 35,700,000, 35,700,001 and large height.
- Add coinbase subsidy-plus-fee tests: exact subsidy accepted; subsidy or fee plus one satoshi above the allowed reward rejected; accumulated fee over limit rejected; overflow boundary rejected.
- Add mining/validation agreement tests: mining template subsidy equals validation subsidy for the same `Consensus::Params`; a miner-built coinbase with valid reward passes validation; an excessive coinbase fails validation.
- Do not change the approved subsidy schedule, halving interval, maximum supply, provisional test parameters or global `MAX_MONEY`.
- Production `ChainType` and production parameters remain a separate authorization after owner decisions D4H-010 through D4H-013.

No mining change is made in Phase D.4H.

## 19. Owner Authorization Register

### Already approved (policy only)

| Decision ID | Subject | Status | Implementation authorization |
|---|---|---|---|
| D4D-001 | Subsidy height convention — Interpretation A | OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED | NOT AUTHORIZED |
| D4D-002A | Maximum supply — 210,000,000 FBT | OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED | NOT AUTHORIZED |
| D4D-002B | Monetary validation architecture — Option 2 chain-specific | OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED | NOT AUTHORIZED |
| D4D-003 | Test-network disposition — Option A preserve provisional profile | OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED | NOT AUTHORIZED |

### Decisions requiring owner approval

| Decision ID | Decision needed | Recommended timing |
|---|---|---|
| D4H-002 | `bitcoin-tx` monetary limit policy: keep Bitcoin default or add explicit chain-aware mode | Before Stage 4/tool work; not before Stages 1-2 |
| D4H-004 | Fairbit GUI display unit naming (`FBT` versus `BTC`) | Before Stage 5; not before Stages 1-2 |
| D4H-014 | Authorization of proposed Stage 1 scope | Now, if the owner accepts Section 11/13/14/19 |
| D4H-015 | Authorization of proposed Stage 2 scope | Only after Stage 1 Gate G1 passes |
| D4H-016 | Separate authorization for Stage 3 and later production-dependent work | After Stage 2 Gate G2 and after production identity decisions as applicable |

Production chain identity, genesis, activation, difficulty and launch decisions remain separate owner decisions (D4H-010 through D4H-013). They are not requested in this monetary authorization register.

### Engineering decisions (not owner policy)

| Decision ID | Matter | Resolution authority |
|---|---|---|
| D4H-001 | Legacy/context-free helper defaults | Engineering within approved D4D-002B; Stage 4 |
| D4H-003 | Wallet no-chain fallback | Engineering within approved D4D-002B; Stage 4 |
| D4H-006 | IPC monetary limit handling | Engineering design; Stage 5 |

### Authorization requests — proposed, NOT APPROVED

#### Request A — Stage 1 authorization

| Field | Proposed content |
|---|---|
| Request status | PROPOSED — NOT APPROVED |
| Exact purpose | Verify and freeze the chain-specific monetary interface contract with production-value tests and a caller inventory, without consensus source changes or production chain identity. |
| Allowed source files | None. No non-test source file is allowed for change. |
| Allowed test files | `src/test/monetary_tests.cpp` for test additions only. |
| Explicitly prohibited files | All other files, including `src/consensus/amount.h`, `src/consensus/monetary.h`, `src/consensus/params.h`, `src/consensus/tx_check.cpp`, `src/consensus/tx_verify.cpp`, `src/primitives/transaction.*`, `src/validation.cpp`, `src/kernel/chainparams.cpp`, `src/util/chaintype.h`, `src/node/miner.cpp`, all wallet/RPC/GUI/IPC/script/util sources, `src/test/fairbit_tests.cpp`, all other tests, all build configuration, all historical reports, and `build/`. |
| Allowed operations | Add new test cases to `src/test/monetary_tests.cpp`; build existing targets using the existing build directory; run existing and new tests; inspect source read-only; create one new Stage 1 implementation/verification report under `fairbit-docs/`. |
| Prohibited operations | Editing existing test cases; changing source; changing consensus policy; changing provisional test-chain parameters; adding `ChainType::FAIRBIT`; changing build configuration; installing dependencies; modifying historical reports; changing `MAX_MONEY` or `MoneyRange`; changing legacy helper defaults; implementing or running production network setup. |
| Acceptance criteria | Section 11 criteria and Section 14 Gate G1. Only test additions; all required new tests and existing regression tests pass; production values exist only as synthetic test fixtures; no consensus source change; complete evidence report. |
| Required report | One Stage 1 verification report with exact commands, exit codes, new and existing test results, diff stat, and repository preservation check. |
| Independence | Independent of Stage 2 authorization. Does not require production chain identity or owner policy decisions D4H-002/D4H-004. If a defect requires source change, stop and request a separate scope. |

#### Request B — Stage 2 authorization

| Field | Proposed content |
|---|---|
| Request status | PROPOSED — NOT APPROVED; conditional on Stage 1 Gate G1 passing |
| Exact purpose | Verify consensus-critical transaction, block, fee and coinbase enforcement of the chain-specific monetary maximum with production-rule tests, without changing subsidy policy or production network configuration. |
| Allowed source files | None expected. No consensus source change is proposed. If a real defect is found, stop and request a separate defect scope. |
| Allowed test files | `src/test/monetary_tests.cpp` and `src/test/fairbit_tests.cpp` for test additions only. |
| Explicitly prohibited files | All source files including `src/consensus/*`, `src/primitives/transaction.*`, `src/validation.cpp`, `src/kernel/chainparams.cpp`, `src/util/chaintype.h`, `src/node/miner.cpp`, `src/rpc/*`, `src/wallet/*`, `src/qt/*`, `src/ipc/*`; all other tests; all build configuration; all historical reports; `build/`. |
| Allowed operations | Add consensus monetary tests to the two allowed test files; build and run existing targets using the existing build directory; inspect source read-only; create one new Stage 2 verification report under `fairbit-docs/` only after Gate G1 passes. |
| Prohibited operations | Changing consensus code without separate approval; changing subsidy schedule or `MonetaryRules` logic; changing global `MAX_MONEY` or `MoneyRange`; adding production chain parameters or `ChainType::FAIRBIT`; changing genesis, activation, difficulty or network identity; changing provisional test-chain parameters; changing miner, wallet, RPC, GUI or IPC source; weakening or removing existing tests; changing build configuration; modifying historical reports. |
| Acceptance criteria | Section 12 criteria and Section 14 Gate G2. Consensus monetary boundaries verified; Bitcoin and provisional Fairbit behaviour unchanged; no consensus source diff unless separately approved; complete source review and test evidence. |
| Required report | One Stage 2 verification report with commands, exit codes, test results, call-path review, boundary evidence, diff confirmation and repository preservation check. |
| Independence | Conditional on Stage 1 Gate G1 passing. Requires explicit owner approval after Gate G1. Passing Stage 1 does not automatically authorize Stage 2. |

## 20. Recommended Implementation Sequence

| Step | Phase | Scope | Dependencies | Owner checkpoint |
|---|---|---|---|---|
| 1 | Stage 1 | Monetary architecture verification and production-value test vectors; test-only | D4H-014 authorization; existing build | Gate G1 |
| 2 | Stage 1 review | Review evidence, source diff and test output | Step 1 complete | Owner decides whether to authorize Stage 2 |
| 3 | Stage 2 | Consensus monetary validation verification and tests | Stage 1 Gate G1; D4H-015 authorization | Gate G2 |
| 4 | Stage 2 review | Review consensus call paths, boundary evidence and regressions | Step 3 complete | Owner decides whether to authorize Stage 3 |
| 5 | Stage 3 | Mining and subsidy hardening: fee accumulation bounds, coinbase bounds, subsidy boundary and mining/validation agreement tests; no subsidy policy change | Stage 2 Gate G2; D4H-016 authorization; production parameters still require separate identity approval | Owner checkpoint; separate production identity authorization |
| 6 | Stage 4 | Wallet and RPC integration; resolve D4H-001, D4H-002 and D4H-003; production-value wallet/RPC/CLI tests | Stage 2 (and preferably Stage 3 for miner consistency) | Owner checkpoint |
| 7 | Stage 5 | GUI and IPC compatibility; resolve D4H-004 and D4H-006; GUI/IPC build setup and tests | Stage 4; GUI/IPC build setup (D4H-007) | Owner checkpoint |
| 8 | Stage 6 | Comprehensive regression and integration testing; functional tests, production-value coverage where synthetic or test-chain fixtures allow; optional fuzz build | Stages 1-5 | Owner checkpoint |
| 9 | Final audit | Independent monetary implementation audit and closure | Stage 6 | Owner signs closure |
| Separate | Production chain programme | Production chain identity, genesis, activation, difficulty/ASERT, minimum chain work, checkpoints, launch | Separate owner approvals D4H-010 through D4H-013 | Separate gates |

Why this order is safer than implementing everything together:

- It separates low-risk test-only verification (Stages 1-2) from consensus-adjacent changes and production identity.
- It lets the owner stop after any gate if evidence is incomplete.
- It prevents provisional test values from being confused with production values because production chain parameters are introduced only after separate identity approval.
- It prevents application-layer policy choices (GUI unit naming, offline tool policy, wallet fallback) from delaying consensus verification.
- It keeps consensus changes minimal and reviewable. If a defect appears, it is isolated and separately authorized instead of mixed with unrelated work.

Stage 3 is consensus-adjacent because it touches block construction, but it does not change consensus rules. Stages 4-5 are non-consensus application work. Stage 6 provides the final integration evidence. Separate production identity work must not be assumed anywhere in this sequence.

## 21. Risk Register

| Risk ID | Risk description | Probability | Impact | Severity | Detection method | Mitigation | Responsible stage | Owner approval required |
|---|---|---|---|---|---|---|---|---|
| R-01 | Bitcoin regression: global `MAX_MONEY`, `MoneyRange` or Bitcoin subsidy behaviour changes. | Low | High | High | Bitcoin subsidy and consensus tests; source diff review; static assertions in `monetary.h`. | Do not edit global defaults; keep Bitcoin chain fixtures; require explicit source review. | Stage 1-2 gates; all stages | Yes for any consensus source change |
| R-02 | Incorrect Fairbit maximum: wrong chain limit applied in validation. | Low | Critical | Critical | Boundary tests at 21,000,000,000,000,000 and +1 satoshi; source review. | Use `MonetaryRules::max_money`; keep constants exact; independent arithmetic check. | Stage 1-2 | Yes |
| R-03 | Context-free monetary fallback: a Fairbit path uses global `MAX_MONEY`. | Medium | High | High | Caller inventory; tests of single-argument helpers versus chain-aware overloads; source search. | Document defaults; require chain-aware callers; Stage 4 audit; keep consensus paths explicit. | Stage 1, Stage 4 | Engineering within policy; owner decision for tool policy |
| R-04 | Integer overflow in output, input, fee or coinbase arithmetic. | Low | Critical | Critical | Pre-addition guard review; overflow boundary tests; `IsValid` bound check; fuzz where available. | Keep pre-addition checks; use `max_money - value` comparisons; do not allow post-add overflow. | Stage 1-3 | Yes for any consensus change |
| R-05 | Incorrect aggregate output validation: individual limits enforced but sum not bounded correctly. | Low | Critical | Critical | Tests with two outputs at max and max+1; source review of `tx_check.cpp` and `GetValueOut`. | Retain pre-addition aggregate guard in both `CheckTransaction` and `GetValueOut`. | Stage 1-2 | Yes for consensus change |
| R-06 | Fee calculation errors: miner or validation fee totals disagree or have wrong bound. | Medium | High | High | Fee boundary tests; mining/validation agreement tests; review of `ConnectBlock` and `AddToBlock`. | Share chain `MonetaryRules`; harden miner accumulation in Stage 3; keep consensus fee check unchanged. | Stage 2-3 | Yes for Stage 3 scope |
| R-07 | Subsidy mismatch between mining, validation and approved schedule. | Low | Critical | Critical | Production vector tests; `GetBlockSubsidy` shared-function review; boundary tests at 1,050,000/1,050,001 and 35,700,000/35,700,001. | Do not change subsidy formula; use same function in mining and validation; verify integer vectors. | Stage 1-3 | Yes |
| R-08 | Test/production parameter confusion: provisional 500 FBT / 210,000-block profile mistaken for production. | Medium | Critical | Critical | Code review; chain selection tests; naming and documentation checks; test fixture naming. | Keep production rules synthetic in tests until separate identity approval; do not modify test chains; label fixtures clearly. | Stage 1-3 and production phase | Yes |
| R-09 | Wallet/RPC inconsistency: valid Fairbit amounts rejected by application path. | Medium | High | High | Call-site audit; tests above 21,000,000 FBT with chain-aware paths; CLI tests. | Stage 4 audit; use chain-aware overloads; resolve D4H-001/002/003. | Stage 4 and Stage 6 | Yes for policy choices |
| R-10 | GUI/IPC incompatibility: stale labels, display unit mismatch, or Bitcoin limit in IPC schema. | Medium | Medium | Medium | GUI/IPC build and tests; source review of labels and schema constant. | Resolve D4H-004/006; build with GUI/IPC enabled in Stage 5; do not use IPC constant as chain limit. | Stage 5 | Yes |
| R-11 | Missing production chain identity: no `ChainType::FAIRBIT`, genesis, activation or difficulty policy. | High (currently absent) | Critical | Critical | Source check of `chaintype.h` and `chainparams.cpp`; owner decision record. | Keep out of Stages 1-2; require separate owner approval before production parameters or genesis. | Separate production phase | Yes |
| R-12 | Incomplete build/test coverage: GUI, IPC, fuzz or auxiliary tests not built; historical results stale; test-case count discrepancy. | High (current build) | High | High | CMakeCache inspection; CTest listing; current test run at start of authorized stage; reconcile `monetary_tests` case count. | Record actual commands/results; enable only required builds; do not claim historical results as current; verify each stage. | Stage 1 onward; Stage 5-6 for GUI/IPC/fuzz | Yes for build setup changes |
| R-13 | Accidental scope expansion: Stage 1 or 2 changes consensus, wallet, RPC, GUI, IPC, miner or production identity work. | Medium | High | High | Strict file-level matrix; diff review; stop conditions in acceptance gates. | Allow only listed test files; require separate authorization for any additional file; stop on unexpected changes. | All stages | Yes |
| R-14 | Historical document status confusion: old pending statuses or conflicting baseline/test counts are read as current. | Medium | Medium | Medium | Reconciliation section; compare actual files; track authoritative consolidated report. | Treat D.4F and owner approvals as authoritative; record contradictions; never edit historical reports. | D.4H and all reviews | No, documentation handling; owner review recommended |

## 22. Readiness Assessment

| Area | Status | Evidence |
|---|---|---|
| Owner monetary policy readiness | READY FOR OWNER AUTHORIZATION | All four policy decisions are owner-approved in D.4F and restated here. Implementation remains unauthorized. Open policy items D4H-002 and D4H-004 concern tooling/UI, not the core policy for Stages 1-2. |
| Stage 1 technical readiness | READY FOR OWNER AUTHORIZATION | Architecture exists and is verified by source inspection; a narrow test-only scope is defined; production rules can be tested with synthetic `MonetaryRules`; no production chain type is required. |
| Stage 2 technical readiness | CONDITIONALLY READY | Consensus paths are already chain-aware in source; no consensus source change is currently justified. Ready only after Stage 1 Gate G1 passes and with explicit authorization. |
| Test readiness | CONDITIONALLY READY | Existing `test_bitcoin` and CTest entries exist; provisional monetary tests exist. Missing: production-value vectors; current test run; resolution of the 10-versus-8 `monetary_tests` case-count difference. GUI, IPC and fuzz not built. |
| Build readiness | CONDITIONALLY READY | Core daemon, CLI, wallet tool and test binary are built; build configuration has tests on. GUI, IPC, fuzz and benchmarks are off. No build changes were made or tested in D.4H. |
| Mining readiness | BLOCKED | Production mining needs the missing production chain identity/parameters and the miner fee accumulation hardening (D4H-008, D4H-010). History: D.3.1 tested provisional mining only. |
| Wallet/RPC readiness | CONDITIONALLY READY | Chain-aware paths and chain-aware RPC callers exist, but no production-value verification was performed. Production use is blocked by open decisions D4H-001, D4H-002 and D4H-003. |
| GUI readiness | BLOCKED | `BUILD_GUI=OFF`; stale 21-million BTC labels; display unit naming is an open owner decision D4H-004; GUI correctness not verified. |
| IPC readiness | BLOCKED | `ENABLE_IPC=OFF`; no `capnp` binary verified; schema constant is Bitcoin's limit; design D4H-006 is open. |
| Production chain dependency readiness | BLOCKED | No production `ChainType::FAIRBIT`; production genesis, network magic, prefixes, ports, activation, difficulty/ASERT, minimum chain work and checkpoints are unresolved and outside this scope. |
| Overall implementation authorization readiness | CONDITIONALLY READY | Stage 1 can be separately authorized now under the proposed narrow scope. Stage 2 is conditional on Stage 1 passing. Production readiness is not established. Implementation is NOT AUTHORIZED. |

This assessment is based on source inspection and historical test evidence. It does not claim current runtime verification. Production readiness is not established.

## 23. Final Recommendation

**Recommended choice: A — Stage 1 can be separately authorized now.**

Reason:

- Stage 1 can be defined as a narrow, test-only verification phase with one allowed test file (`src/test/monetary_tests.cpp`).
- The current source already contains the chain-specific monetary architecture. Stage 1 does not require changes to consensus source or production chain identity.
- No unresolved owner policy decision blocks Stage 1. The open owner policy items (D4H-002 `bitcoin-tx`, D4H-004 GUI unit naming) concern later application work.
- The missing production-value test vectors (D4H-009) do not block starting Stage 1; they are a required part of Stage 1 acceptance.
- The build environment has an existing `test_bitcoin` binary and CTest entries, subject to resolving the historical test-count discrepancy during Stage 1.

**Stage 2 recommendation: Authorized only after Stage 1 passes Gate G1.**

Reason:

- Stage 2 verification depends on the Stage 1 production-rule fixture and caller-audit evidence.
- The consensus source inspection found no required baseline change, so Stage 2 should be a consensus verification and test phase with a stop-and-request rule for any defect.
- Stage 2 does not require production chain identity.

No production chain, genesis, activation, difficulty, launch, wallet/RPC policy change, GUI/IPC change, miner change or consensus change is recommended for authorization now. This recommendation is not an owner decision. The owner decides whether to authorize any stage.

## 24. Repository Preservation Verification

Baseline measured before report creation and final state measured after report creation:

| Check | Before | After | Result |
|---|---:|---:|---|
| Working directory | `/home/fairbitdev/projects/fairbit` | `/home/fairbitdev/projects/fairbit` | Unchanged |
| Git root | `/home/fairbitdev/projects/fairbit` | `/home/fairbitdev/projects/fairbit` | Unchanged |
| Branch | `fairbit` | `fairbit` | Unchanged |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` | Unchanged |
| Origin | `https://github.com/mindweaverraw/fairbit.git` | `https://github.com/mindweaverraw/fairbit.git` | Unchanged |
| Modified tracked files | 82 | 82 | Unchanged |
| Untracked entries (`git status --porcelain`, directory entries) | 63 | 64 | One new report added |
| Untracked individual paths (`git status --porcelain -uall`) | 66 | 67 | One new report added |
| Staged files | 0 | 0 | Unchanged |
| Tracked diff stat | 82 files changed, 678 insertions(+), 189 deletions(-) | 82 files changed, 678 insertions(+), 189 deletions(-) | Unchanged |
| `git diff --check` | Exit 0 | Exit 0 | Clean |
| Root zero-byte file `5` | Size 0, mtime 1797513982 | Size 0, mtime 1797513982 | Preserved |
| Newly created files in this phase | 0 | 1 | Exactly the D.4H report |
| Existing tracked or untracked file modifications | 0 | 0 | None |

Final status: exactly one new report was created. No existing tracked file was modified. No existing untracked file was modified. No source or test file was modified. No file was staged or committed. No branch, remote or HEAD change occurred. No build or test command was run. No temporary files were created in the repository.

If any value in this section does not match the final measured state, the mismatch must be reported, not hidden.

## 25. Phase D.4H Conclusion

Phase D.4H produced a decision register and authorization-readiness audit only.

- All four monetary decisions remain `OWNER APPROVED — IMPLEMENTATION NOT AUTHORIZED`.
- Sixteen outstanding items are registered across owner policy, engineering design, implementation detail and external dependency categories.
- D.4G findings are revalidated against the current source. The consensus monetary architecture already carries chain-specific `MonetaryRules`; global Bitcoin `MAX_MONEY` remains unchanged.
- Stage 1 is proposed as a narrow test-only architecture verification phase and can be separately authorized now, subject to owner approval.
- Stage 2 is proposed as consensus monetary validation verification and should be authorized only after Stage 1 passes Gate G1.
- Stage 3 mining/subsidy hardening, wallet/RPC work, GUI/IPC work and production chain identity work remain deferred and separately controlled.
- No production chain identity, genesis, activation, difficulty, launch or production readiness is claimed.
- No source, test, configuration, build file or historical report was changed. No implementation is authorized.

PHASE D.4H: OUTSTANDING DECISIONS AND IMPLEMENTATION AUTHORIZATION READINESS AUDIT COMPLETE — 16 OUTSTANDING ITEMS REGISTERED — STAGE 1 PROPOSED FOR SEPARATE AUTHORIZATION — IMPLEMENTATION NOT AUTHORIZED — PRODUCTION READINESS NOT ESTABLISHED.
