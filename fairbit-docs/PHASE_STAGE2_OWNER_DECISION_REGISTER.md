# FAIRBIT STAGE 2 — CONSOLIDATED OWNER DECISION REGISTER

Companion to (immutable): `fairbit-docs/PHASE_STAGE2_PRODUCTION_FEASIBILITY_AND_AUTHORIZATION_PACKAGE.md`
(SHA-256: 8b88e723c498c271ce05a59cc421cb9a48ad10a0b5419e0cc6143e908f791565).

Authoritative for current decision status. Decisions S2D-001 through S2D-035.

## Status legend
- APPROVED: owner explicitly approved. Design decision only unless stated.
- OPEN: owner decision required.
- VERIFIED: technical result verified. Not an approval.
- BLOCKED: cannot proceed until a dependency resolves.

## Approved decisions (design only; implementation not authorized)

| ID | Title | Approved option | Conditions | Evidence |
|---|---|---|---|---|
| S2D-001 | Chain architecture | A — Add ChainType::FAIRBIT, preserve Bitcoin + provisional chains | None beyond P-phase authorization | Owner approval recorded |
| S2D-002 | Testnet/regtest layout | A — Keep provisional chains unchanged; add production chain later | None | Owner approval recorded |
| S2D-003 | Difficulty algorithm | ASERT (aserti3-2d) | Independent review + official vectors | Owner approval recorded |
| S2D-004 | ASERT parameters | Option A proposed set (60s spacing, 7200s half-life, anchor height 0, anchor target = frozen genesis nBits, parent time = genesis-60, powLimit clamp, 16-bit, truncation) | Complete S2D-011 before freezing genesis-dependent anchor inputs; independent C++ ASERT; verify against 14,000 vectors; gate E2; overflow-safe arithmetic | Owner approval recorded |
| S2D-005 | powLimit and genesis nBits | A — powLimit 0x00000000ffff..., nBits 0x1d00ffff | Independent technical verification; documented low-difficulty risk | Owner approval recorded |
| S2D-007 | Genesis timestamp policy | A — Fixed documented UTC timestamp | Exact value deferred to freeze | Owner approval recorded |
| S2D-008 | Genesis coinbase message | A — Short ASCII provenance message | Exact bytes frozen in S2D-011; 2-100 byte scriptSig limit | Owner approval: "APPROVE S2D-008 A" |
| S2D-009 | Genesis output script | A — OP_RETURN <short data> | Exact data frozen in S2D-011 | Owner approval: "APPROVE S2D-009 A" |
| S2D-010 | Nonce search rule | A — Sequential from 0, 8-byte LE extranonce fallback, fixed timestamp, fail-closed | Exact encoding frozen in S2D-011 | Owner approval: "APPROVE S2D-010 A WITH 8-BYTE LITTLE-ENDIAN EXTRANONCE" |
| S2D-020 | Monetary policy | 100 FBT, 1,050,000 interval, 210M FBT max, Interpretation A, 60s, provisional profile unchanged | Implementation not authorized | Controlling records: PHASE_D4F, PHASE_D4H |

## Open decisions (owner decision required) — 25 total

S2D-006, S2D-011, S2D-012, S2D-013, S2D-014, S2D-015, S2D-016, S2D-017, S2D-018, S2D-019, S2D-021, S2D-022, S2D-023, S2D-024, S2D-025, S2D-026, S2D-027, S2D-028, S2D-029, S2D-030, S2D-031, S2D-032, S2D-033, S2D-034, S2D-035.

## Notes
- S2D-031 is OPEN despite a recommendation for Option A. No owner approval recorded.
- S2D-032 is OPEN despite a recommendation for Option A.
- S2D-035 is OPEN.
- S2D-020 is approved policy; implementation not authorized.
- S2D-008/009/010 were approved by explicit owner command in this conversation.
- No decision above grants implementation authorization.
