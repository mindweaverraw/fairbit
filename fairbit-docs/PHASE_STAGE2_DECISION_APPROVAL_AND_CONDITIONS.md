# FAIRBIT STAGE 2 — DECISION APPROVAL AND CONDITIONS RECORD

Companion to PHASE_STAGE2_OWNER_DECISION_REGISTER.md. Authoritative register: that file.

## Approved decisions and attached conditions

### S2D-001 — Chain architecture (APPROVED, Option A)
- Conditions: none beyond P-phase authorization.
- Implementation authorized: NO.

### S2D-002 — Testnet/regtest layout (APPROVED, Option A)
- Conditions: preserve provisional chains unchanged.
- Implementation authorized: NO.

### S2D-003 — Difficulty algorithm (APPROVED, ASERT)
- Conditions: independent review + official vectors (14,000).
- Implementation authorized: NO.

### S2D-004 — ASERT parameters (APPROVED, Option A proposed set)
- Conditions:
  1. Complete S2D-011 before freezing genesis-dependent anchor inputs.
  2. Independently implement C++ ASERT.
  3. Verify C++ implementation against all 14,000 official vectors.
  4. Complete independent Gate E2 review.
  5. Specify and verify overflow-safe arithmetic.
- Note: 14,000 Python reference-vector passes are evidence for the reference implementation only. They are not evidence that a Fairbit C++ implementation has passed.
- Implementation authorized: NO.

### S2D-005 — powLimit and genesis nBits (APPROVED, Option A)
- Values: powLimit 0x00000000ffff0000000000000000000000000000000000000000000000000000; nBits 0x1d00ffff.
- Conditions: independent technical verification; documented early low-difficulty risk.
- Implementation authorized: NO.

### S2D-007 — Genesis timestamp policy (APPROVED, Option A)
- Conditions: exact value deferred to freeze. Do not invent a timestamp.
- Implementation authorized: NO.

### S2D-008 — Genesis coinbase message (APPROVED, Option A)
- Conditions: exact bytes frozen in S2D-011; must fit 2-100 byte scriptSig limit (src/consensus/tx_check.cpp:57).
- Implementation authorized: NO.

### S2D-009 — Genesis output script (APPROVED, Option A)
- Value: OP_RETURN <short data>.
- Conditions: exact data frozen in S2D-011. IsUnspendable() recognizes it (src/script/script.h:564-568); pruned from UTXO set (src/coins.cpp:82).
- Implementation authorized: NO.

### S2D-010 — Nonce search rule (APPROVED, Option A with refinement)
- Value: sequential from 0; 8-byte little-endian extranonce fallback; fixed timestamp; fail-closed on counter exhaustion.
- Conditions: exact encoding frozen in S2D-011.
- Implementation authorized: NO.

### S2D-020 — Monetary policy (APPROVED)
- Values: 100 FBT, 1,050,000 interval, 210M FBT max, Interpretation A, 60s, provisional profile unchanged.
- Controlling records: PHASE_D4F, PHASE_D4H.
- Implementation authorized: NO.

## Open decisions
All other 25 decisions (S2D-006, S2D-011..S2D-019, S2D-021..S2D-035) remain OPEN. See register for per-decision detail in the feasibility package.

## Cross-reference
Original feasibility package (immutable): fairbit-docs/PHASE_STAGE2_PRODUCTION_FEASIBILITY_AND_AUTHORIZATION_PACKAGE.md.
