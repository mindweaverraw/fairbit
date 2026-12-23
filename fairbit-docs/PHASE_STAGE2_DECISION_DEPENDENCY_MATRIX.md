# FAIRBIT STAGE 2 — DECISION DEPENDENCY AND ORDER MATRIX

Companion to PHASE_STAGE2_OWNER_DECISION_REGISTER.md.

## Canonical order (from feasibility package, corrected)
Architecture -> PoW/difficulty (S2D-031, S2D-035, S2D-003) -> genesis inputs/freeze (S2D-005, S2D-007, S2D-008, S2D-009, S2D-010, S2D-032, S2D-011) -> difficulty finalization/activation (S2D-004, S2D-006, S2D-019, S2D-029) -> identity/scope/wallet/fee/replay (S2D-013, S2D-012, S2D-015, S2D-014, S2D-016, S2D-024, S2D-025, S2D-023, S2D-018, S2D-020, S2D-017, S2D-026, S2D-034, S2D-021, S2D-022, S2D-033) -> disclosure/release (S2D-027, S2D-028) -> launch (S2D-030).

## Coupled decisions
- S2D-031 / S2D-035 (PoW algorithm / security assumptions)
- S2D-012 / S2D-015 (chain string / datadir naming)
- S2D-017 / S2D-026 (BIP44 coin type / wallet compatibility)
- S2D-003 / S2D-004 (algorithm / parameters)

## Key dependency rules
1. S2D-027 and S2D-028 precede S2D-030.
2. Genesis inputs (S2D-005, S2D-007, S2D-008, S2D-009, S2D-010, S2D-032) must be frozen via S2D-011 before finalizing genesis-dependent ASERT anchor inputs (S2D-004).
3. S2D-004 depends on S2D-003 (algorithm), S2D-007 (timestamp), S2D-005 (nBits). Not circular: genesis inputs freeze first, then ASERT parameters finalize.
4. S2D-005 depends on S2D-003 and S2D-004 (overflow/clamp compatibility). Final S2D-004 depends on frozen S2D-005 value. Resolution: select value (S2D-005), freeze (S2D-011), finalize anchor (S2D-004). Not circular.
5. S2D-011 depends on S2D-005, S2D-007, S2D-008, S2D-009, S2D-010, S2D-032. Does not depend on S2D-004 finalization.

## Per-decision dependencies (from feasibility package)
S2D-001: none.
S2D-002: S2D-001, D4D-003.
S2D-003: S2D-004, S2D-005, S2D-011.
S2D-004: S2D-003, S2D-007, S2D-009/S2D-011 (genesis nBits).
S2D-005: S2D-003, S2D-004.
S2D-006: S2D-001, S2D-003, S2D-007.
S2D-007: S2D-003/S2D-004.
S2D-008: S2D-007, S2D-009.
S2D-009: S2D-008, S2D-010.
S2D-010: S2D-005, S2D-007..009.
S2D-011: S2D-005, S2D-007..010, S2D-003/004.
S2D-012: S2D-001, S2D-015.
S2D-013: S2D-001.
S2D-014: S2D-001, S2D-015.
S2D-015: S2D-012, S2D-013.
S2D-016: S2D-001, S2D-012.
S2D-017: S2D-026, S2D-016.
S2D-018: S2D-013, S2D-014.
S2D-019: S2D-003, S2D-005, S2D-011.
S2D-020: S2D-001, S2D-003.
S2D-021: S2D-006, S2D-018.
S2D-022: S2D-015, S2D-011.
S2D-023: S2D-001, S2D-016, GUI build setup.
S2D-024: S2D-001, build setup.
S2D-025: D4H-002.
S2D-026: S2D-017, S2D-016, S2D-024.
S2D-027: S2D-030, release phase.
S2D-028: S2D-027, S2D-030.
S2D-029: S2D-019, S2D-003.
S2D-030: all prior decisions and gates.
S2D-031: S2D-035, S2D-003, S2D-005, S2D-011.
S2D-032: S2D-007..011.
S2D-033: S2D-020, S2D-003, S2D-022, S2D-026.
S2D-034: S2D-013, S2D-016, S2D-017, S2D-026.
S2D-035: S2D-031, S2D-003, S2D-005, S2D-006, S2D-021.

## Circular dependencies
None identified. The apparent S2D-004/S2D-005 cycle is resolved by the freeze sequence.

## Missing decisions / gaps
- S2D-031, S2D-035 are OPEN (PoW algorithm/assumptions).
- S2D-011 (genesis freeze) is OPEN and gates multiple downstream decisions.
- S2D-006, S2D-019, S2D-029 (activation) OPEN.
- S2D-027, S2D-028 (disclosure/release) OPEN and gate S2D-030.

## Unresolved external collision checks
- S2D-013: magic bytes collision check.
- S2D-014: port availability.
- S2D-016: prefix/HRP collision.
- S2D-017: SLIP-0044 registration.
These remain open and must be verified before approval.

## Blockers for implementation
- S2D-011 not completed (genesis freeze).
- S2D-004 C++ ASERT not implemented/verified.
- Gates E1-E6 and F1-F4 not all passed.
- S2D-030 (launch authorization) not approved.
