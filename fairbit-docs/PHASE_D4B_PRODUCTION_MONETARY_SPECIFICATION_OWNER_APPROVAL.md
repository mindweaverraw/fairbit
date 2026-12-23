# FAIRBIT — PHASE D.4B: FORMAL OWNER APPROVAL OF PRODUCTION MONETARY SPECIFICATION

Date: 2026-12-18
Mode: documentation only. No implementation was performed.
Working directory: `/home/fairbitdev/projects/fairbit`

Labels used in this report:
- **OWNER SELECTED — PRODUCTION SPECIFICATION**: chosen by the owner as the
  intended production design. Not implemented.
- **HISTORICAL OWNER APPROVAL**: recorded in the Phase C approval document.
- **EXISTING IMPLEMENTATION**: current source code and its verified results.
- **INDEPENDENTLY VERIFIED**: calculated in this task with a new Python script.
- **UNRESOLVED**: requires a separate owner decision.

## 1. Executive Summary

On 2026-12-18 the owner selected **Option A — Phase C Approved Monetary
Specification** as Fairbit's intended authoritative production monetary
specification.

Selected production parameters: 210,000,000 FBT maximum supply, 100 FBT initial
block subsidy, 1,050,000 eligible-block halving interval, 60-second target
spacing, 8 decimal places, zero genesis subsidy, no premine, integer-satoshi
halving with right shift.

Status of this decision:
- **OWNER SELECTED — PRODUCTION SPECIFICATION**
- **NOT IMPLEMENTED — IMPLEMENTATION NOT AUTHORIZED**

The existing D.2/D.3.1 source code and tests use different provisional values
(500 FBT, 210,000 blocks, 600 seconds). They were not changed. Their historical
test results remain valid only for the code they tested. They do not verify the
selected 100 FBT production schedule.

Independent calculation in this task confirms the numbers in the Phase C
approval document under Interpretation A: 34 nonzero eras, total issuance
20,999,999,988,450,000 satoshis, residual 11,550,000 satoshis below the
210,000,000 FBT maximum, last nonzero block 35,700,000, first zero-subsidy block
35,700,001.

One point must be stated clearly: the historical Phase C approval record marks
the height convention (Interpretation A) as **RECOMMENDED, NOT YET APPROVED**,
and lists it under "REQUIRES FURTHER OWNER APPROVAL". This report records that
fact and does not treat the convention as finally approved.

## 2. Repository Identity

| Item | Verified value |
|---|---|
| `pwd -P` | `/home/fairbitdev/projects/fairbit` |
| Git repository root | `/home/fairbitdev/projects/fairbit` |
| Branch | `fairbit` |
| HEAD | `f0ab1465925dae3a0bac3953e0a67793571cd4d0` |
| Origin remote | `https://github.com/mindweaverraw/fairbit.git` |
| Working tree before this report | 82 modified tracked files, 57 untracked entries, 0 staged |
| `git diff --stat` | 82 files changed, 678 insertions(+), 189 deletions(-) |
| `git diff --cached` | empty |
| `git diff --check` | exit 0 |
| Zero-byte root file `5` | present, untouched |

Identity matches the expected values. After this report, untracked entries are
58. This report is the only new file.

## 3. Owner Decision and Approval Status

| Item | Record |
|---|---|
| Decision | OPTION A — PHASE C APPROVED MONETARY SPECIFICATION |
| Decision date | 2026-12-18 |
| Status | **OWNER SELECTED — PRODUCTION SPECIFICATION** |
| Implementation status | **NOT IMPLEMENTED — IMPLEMENTATION NOT AUTHORIZED** |
| Relationship to D.2/D.3.1 values | The selection supersedes the provisional D.2/D.3.1 parameters as the intended production design. The provisional difference is retained and documented, not erased. |
| Effect on existing code | None. Source, tests and build configuration are unchanged. |
| Effect on existing reports | None. D.2, D.3 and D.3.1 reports keep their historical meaning. |
| Production consensus readiness | Not claimed. |

The owner decision does not authorize:
- source or test changes;
- consensus code changes;
- genesis generation;
- network activation;
- ASERT parameter approval;
- network identity definition;
- implementation of Phase D.4.

## 4. Exact Approved Production Monetary Parameters

**OWNER SELECTED — PRODUCTION SPECIFICATION (2026-12-18):**

| Parameter | Value | Source |
|---|---|---|
| Maximum intended supply | 210,000,000 FBT = 21,000,000,000,000,000 satoshis | Owner decision 2026-12-18; Phase C approval record Section 2 (theoretical maximum supply) |
| Initial block subsidy | 100 FBT = 10,000,000,000 satoshis | Owner decision 2026-12-18; Phase C approval record Section 2 |
| Halving interval | 1,050,000 eligible blocks | Owner decision 2026-12-18; Phase C approval record Section 2 |
| Target block spacing | 60 seconds | Owner decision 2026-12-18; Phase C approval record Section 2 |
| Monetary precision | 8 decimal places (`COIN = 100,000,000` atomic units per FBT) | Owner decision 2026-12-18; Phase C consensus specification Section 2 |
| Genesis block subsidy | 0 FBT | Owner decision 2026-12-18; Phase C approval record Section 2 |
| Premine | None | Owner decision 2026-12-18; Phase C approval record Section 2 |
| Subsidy schedule | Integer-satoshi halving by right shift, downward truncation, residual dust unissued | Owner decision 2026-12-18; Phase C approval record Section 2 |
| Height convention | To be verified against the approved Phase C specification. The Phase C record's documented convention is Interpretation A (`era = (height - 1) / 1,050,000`, genesis height 0 subsidy 0), marked RECOMMENDED and REQUIRES FURTHER OWNER APPROVAL. | Owner decision 2026-12-18; Phase C approval record Section 4 |
| Maximum money range | 210,000,000 FBT. The Phase C record lists final `MAX_MONEY` as "RECOMMENDED, NOT YET APPROVED"; the 2026-12-18 owner decision states the maximum intended supply is 210,000,000 FBT. | See Section 11 |

## 5. Historical Phase C Approval Source

`fairbit-docs/PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md` is the historical
source of the original approval (dated 2026-12-16):

- `## 1. Owner Approval`: owner approved "Schedule 1 — Halving-based issuance".
  "The approval covers exactly the parameters and rules listed in section 2."
- `## 2. OWNER APPROVED Monetary Parameters and Rules`: initial block subsidy
  100 FBT; halving interval 1,050,000 eligible blocks; target block interval
  60 seconds; theoretical maximum supply 210,000,000 FBT; genesis reward 0 FBT;
  premine none; integer-only calculation; right shift; downward rounding;
  residual rounding dust remains unissued.
- Constants recorded there: `COIN = 100,000,000`, `INITIAL_SUBSIDY = 100 * COIN
  = 10,000,000,000`, `HALVING_INTERVAL = 1,050,000`, `MAX_SUPPLY = 210,000,000
  * COIN = 21,000,000,000,000,000`.
- `## 3. Independent Verification Results (Exact Integer Arithmetic)`: records
  34 nonzero eras, last nonzero height 35,700,000, first zero height 35,700,001,
  actual issuance 20,999,999,988,450,000 satoshis, residual 11,550,000
  satoshis, cap not exceeded.
- `## 4. Height Convention — RECOMMENDED, Requires Further Owner Approval`:
  Interpretation A is recommended; "Status: REQUIRES FURTHER OWNER APPROVAL.
  Interpretation A is not settled consensus until the owner explicitly confirms
  it. Phase D must not implement either convention until this confirmation is
  recorded." Interpretation B issues exactly 100 FBT less.
- `## 5. What Is Approved and What Is Not Approved`: Interpretation A and the
  final `MAX_MONEY` value are listed under "RECOMMENDED, NOT YET APPROVED". All
  non-monetary decisions (ASERT, genesis constants, network identity, chain
  layout, activation heights, seeds, test-chain layout) are under
  "UNRESOLVED / REQUIRES FURTHER OWNER APPROVAL".

Related Phase C documents: `PHASE_C_MONETARY_POLICY_ANALYSIS.md` (Section 3,
Schedule 1), `PHASE_C_CONSENSUS_SPECIFICATION.md` (Section 3, approved values),
and `PHASE_C_GENESIS_DESIGN.md` (genesis reward 0 and no premine approved).

## 6. Independent Subsidy Mathematics

Calculation method (this task, independent of earlier reports): a new Python 3
script using integer arithmetic only, run in WSL, then deleted. The script did
not read repository test vectors. Formula used for Interpretation A:
`subsidy(0) = 0`; for `height >= 1`, `era = (height - 1) // 1,050,000`; for
`era >= 64`, return 0; else `10,000,000,000 >> era`.

**INDEPENDENTLY VERIFIED results:**

| Item | Result |
|---|---|
| Subsidy at first eligible block (height 1) | 10,000,000,000 satoshis = 100 FBT |
| Height 0 | 0 |
| Negative height (-1) | 0 |
| Halving rule under Interpretation A | Era changes at height `n * 1,050,000 + 1` |
| Era 0 range | heights 1 through 1,050,000 (1,050,000 blocks) |
| Era 1 range | heights 1,050,001 through 2,100,000 |
| Era 2 range | heights 2,100,001 through 3,150,000 |
| Era 3 range | heights 3,150,001 through 4,200,000 |
| Era 4 range | heights 4,200,001 through 5,250,000 |
| Era 5 start | height 5,250,001 |
| Nonzero subsidy eras | 34 (eras 0 through 33) |
| Era 33 subsidy | 1 satoshi |
| Era 34 subsidy | 0 |
| Final nonzero subsidy block | 35,700,000 (era 33: heights 34,650,001 through 35,700,000) |
| First zero-subsidy block | 35,700,001 |
| Total scheduled issuance | 20,999,999,988,450,000 satoshis = 209,999,999.8845 FBT |
| Maximum intended supply | 21,000,000,000,000,000 satoshis = 210,000,000 FBT |
| Difference (unissued rounding residual) | 11,550,000 satoshis = 0.1155 FBT |
| Scheduled issuance exceeds maximum | No |

### Boundary checks at the first halving boundaries (Interpretation A)

| Height | Era | Subsidy (satoshis) |
|---:|---:|---:|
| 1,049,999 | 0 | 10,000,000,000 |
| 1,050,000 | 0 | 10,000,000,000 |
| 1,050,001 | 1 | 5,000,000,000 |
| 2,099,999 | 1 | 5,000,000,000 |
| 2,100,000 | 1 | 5,000,000,000 |
| 2,100,001 | 2 | 2,500,000,000 |
| 3,149,999 | 2 | 2,500,000,000 |
| 3,150,000 | 2 | 2,500,000,000 |
| 3,150,001 | 3 | 1,250,000,000 |
| 4,199,999 | 3 | 1,250,000,000 |
| 4,200,000 | 3 | 1,250,000,000 |
| 4,200,001 | 4 | 625,000,000 |
| 5,249,999 | 4 | 625,000,000 |
| 5,250,000 | 4 | 625,000,000 |
| 5,250,001 | 5 | 312,500,000 |

First era subsidies computed: 10,000,000,000; 5,000,000,000; 2,500,000,000;
1,250,000,000; 625,000,000; 312,500,000.
Last nonzero era subsidies computed: era 31 = 4; era 32 = 2; era 33 = 1;
era 34 = 0; era 35 = 0.

### Comparison with Interpretation B

The Phase C approval document also describes Interpretation B
(`era = height // 1,050,000`, genesis special-cased), and explicitly says
it requires further owner approval. Independently computed:

| Item | Interpretation A | Interpretation B |
|---|---:|---:|
| Era 0 eligible blocks | 1,050,000 (heights 1–1,050,000) | 1,049,999 (heights 1–1,049,999) |
| First block of era 1 | 1,050,001 | 1,050,000 |
| Final nonzero subsidy block | 35,700,000 | 35,699,999 |
| First zero-subsidy block | 35,700,001 | 35,700,000 |
| Total scheduled issuance | 20,999,999,988,450,000 satoshis | 20,999,989,988,450,000 satoshis |
| Residual | 11,550,000 satoshis | 10,011,550,000 satoshis |

Both results match the values recorded in the Phase C approval document. The
two conventions differ by exactly 100 FBT (one block of era 0).

## 7. Issuance and Rounding Analysis

- Subsidy values are produced by integer right shift of 10,000,000,000
  satoshis. Each shift drops the least significant set bit. No floating point
  is used.
- 10,000,000,000 has 11 set bits (popcount 11). The sum of all shifted values
  `sum(initial >> era)` over all eras is `2 * initial - popcount(initial) =
  19,999,999,989` satoshis per era-length group.
- Under Interpretation A, `19,999,999,989 * 1,050,000 =
  20,999,999,988,450,000` satoshis. This matches the direct scan.
- The rounding residual is `21,000,000,000,000,000 - 20,999,999,988,450,000 =
  11,550,000` satoshis (0.1155 FBT). It stays unissued. It is not a premine and
  not assigned to any address.
- The residual comes from repeated downward truncation as the subsidy shifts
  below 1 satoshi. No month, year or era issues more than the approved
  subsidy, and the total never exceeds the maximum supply.
- Supply is not fully exhausted. The maximum is an upper bound.

## 8. Comparison with Provisional D.2/D.3.1 Implementation

**A. Owner-selected production specification (this decision):**
- Initial subsidy: 100 FBT (10,000,000,000 satoshis)
- Halving interval: 1,050,000 eligible blocks
- Target spacing: 60 seconds
- Nonzero eras: 34
- Last nonzero height: 35,700,000 (under Interpretation A)
- First zero height: 35,700,001
- Total issuance: 20,999,999,988,450,000 satoshis
- Residual: 11,550,000 satoshis
- Status: OWNER SELECTED — PRODUCTION SPECIFICATION; NOT IMPLEMENTED

**B. Existing provisional implementation (D.2/D.3.1):**
- Initial subsidy: 500 FBT (50,000,000,000 satoshis)
- Halving interval: 210,000 blocks
- Target spacing: 600 seconds
- Nonzero eras: 36
- Last nonzero height: 7,560,000
- First zero height: 7,560,001
- Total issuance: 20,999,999,996,850,000 satoshis
- Residual: 3,150,000 satoshis
- Where implemented: `src/kernel/chainparams.cpp` lines 698–701 (testnet) and
  791–794 (regtest); `src/consensus/monetary.h` (`FAIRBIT_ELIGIBLE_BLOCKS`
  schedule).
- Historical status: verified in D.3.1 for the provisional test chains only.

**Relationship:**
- The two value sets differ on initial subsidy, halving interval and spacing.
  They share the 210,000,000 FBT maximum, zero genesis subsidy, no premine,
  integer right shift and downward rounding.
- The existing implementation and its tests are unchanged. Historical D.2, D.3
  and D.3.1 reports remain accurate records of the provisional implementation.
- Existing 500 FBT tests and results do **not** verify the selected 100 FBT
  production schedule. No such claim is made.
- The difference is preserved. This report does not reconcile, overwrite or
  erase it. Implementing the selected specification requires a separate
  authorized phase and explicit handling of the provisional test-chain values.

## 9. Consensus Dependencies

The selected production monetary specification requires coordinated review
with these areas. None is approved by this task.

| Dependency | Current state | Required separate decision |
|---|---|---|
| ASERT difficulty adjustment | Proposed only; no ASERT code in `src/`. 60 s spacing and 7,200 s half-life proposed; not approved | D4-DEC-002 |
| 60-second target block spacing | Owner-selected for production; existing D.2/D.3.1 chains use 600 s | Resolve with D4-DEC-002 and test-chain values |
| Production genesis construction | No production genesis exists | D4-DEC-003 |
| Production network identity | No production `ChainType::FAIRBIT`; only testnet/regtest | D4-DEC-004 |
| Activation rules | No production activation heights or deployments | D4-DEC-005 |
| Mining and coinbase validation | Uses chain monetary rules via `GetBlockSubsidy()` and monetary fields; verified only for provisional 500 FBT values | Re-verification after implementation |
| Wallet and RPC monetary behavior | Chain-aware code exists and passed tests for the provisional values | Re-verification with 100 FBT schedule and 60 s spacing |
| Functional and consensus regression testing | Passed for provisional chains in D.3.1; not run for the selected specification | New tests and vectors for the selected specification |

This task does not approve ASERT parameters, does not generate a genesis block,
and does not define network magic bytes, ports or address prefixes.

## 10. Implementation Authorization Status

**NOT IMPLEMENTED — IMPLEMENTATION NOT AUTHORIZED.**

- No source code, test, build file or existing report was changed.
- No consensus rule in the repository implements the selected production
  parameters. The code still implements the provisional 500 FBT / 210,000 /
  600 s values for `fairbit-testnet` and `fairbit-regtest`.
- No production chain type, genesis, identity or activation schedule exists.
- No claim of production consensus readiness is made.
- Phase D.4 implementation has not started.

## 11. Outstanding Decisions

The 2026-12-18 owner decision settles the production monetary values listed in
Section 4. The following items remain unresolved:

1. **Height convention.** The Phase C approval record lists Interpretation A as
   recommended and requires explicit owner confirmation. Neither this report
   nor the 2026-12-18 instruction names Interpretation A explicitly as the
   final convention; the instruction says the boundary convention is "to be
   verified against the approved Phase C specification". Independent
   calculations for both conventions are in Section 6. Explicit confirmation is
   needed before code is written.
2. **Final `MAX_MONEY` value.** The Phase C record lists it as "recommended,
   not yet approved". The 2026-12-18 decision states 210,000,000 FBT as the
   maximum intended supply. Explicit confirmation that the chain monetary
   limit is `210,000,000 * COIN` is still advisable.
3. **Disposition of provisional test-chain values.** Decide whether
   `fairbit-testnet` and `fairbit-regtest` keep the 500 FBT / 210,000 / 600 s
   values or change to the selected production schedule. This affects existing
   tests, genesis blocks and functional test expectations.
4. **D4-DEC-002:** difficulty algorithm and parameters (ASERT or other).
5. **D4-DEC-003:** production genesis fields and hash.
6. **D4-DEC-004:** production network identity and default chain.
7. **D4-DEC-005:** production activation rules.
8. **D4-DEC-007, 008, 009:** IPC, GUI and fuzz/auxiliary test scope.
9. **Phase D.4 authorization:** scope, file list and acceptance criteria.
10. **Disposition of the zero-byte root file `5`.**

## 12. Final Conclusion

- The owner has selected Option A — the Phase C approved monetary
  specification — as the intended authoritative production monetary
  specification: 100 FBT initial subsidy, 1,050,000-block halving, 60-second
  target spacing, 210,000,000 FBT maximum, 8 decimal places, zero genesis
  subsidy, no premine, integer-satoshi right-shift halving.
- Status: **OWNER SELECTED — PRODUCTION SPECIFICATION; NOT IMPLEMENTED —
  IMPLEMENTATION NOT AUTHORIZED.**
- Independent integer calculation in this task confirms the Phase C figures
  under Interpretation A: 34 nonzero eras, final nonzero block 35,700,000,
  first zero block 35,700,001, total 20,999,999,988,450,000 satoshis, residual
  11,550,000 satoshis.
- The existing provisional implementation (500 FBT, 210,000 blocks, 600 seconds)
  and its historical reports are preserved unchanged. Its tests do not verify
  the selected production schedule.
- Implementation remains **BLOCKED** until the height convention, the remaining
  consensus decisions and the Phase D.4 authorization are explicitly approved.

This task was documentation only. Only
`fairbit-docs/PHASE_D4B_PRODUCTION_MONETARY_SPECIFICATION_OWNER_APPROVAL.md`
was created. No source code, tests, build configuration or existing reports
were changed. Work stops pending explicit authorization.
