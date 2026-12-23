#!/usr/bin/env python3
"""
FAIRBIT independent monetary policy verification (Phase C follow-up).

Purpose:
    Independent, exact-integer verification of the owner-approved FAIRBIT
    Schedule 1 issuance schedule and of the two candidate block-height
    conventions (Interpretation A and Interpretation B).

This script uses a separate calculation path from
`monetary_simulation.py`:
    1. A closed-form binary-popcount identity for the total of right-shifted
       subsidies.
    2. An explicit era-by-era table.
    3. A complete height-by-height loop over the entire issuance lifecycle.

No floating point is used anywhere in this script. All amounts are integer
atomic units (satoshis of FBT).

Owner-approved parameters (approved 2026-12-16):
    COIN = 100,000,000 atomic units per FBT
    INITIAL_SUBSIDY = 100 * COIN = 10,000,000,000 atomic units
    HALVING_INTERVAL = 1,050,000 eligible blocks
    MAX_SUPPLY = 210,000,000 * COIN = 21,000,000,000,000,000 atomic units
    Genesis reward = 0
    Premine = none
    Rounding = right shift, truncating downward to whole atomic units
    Residual rounding dust remains unissued

Height convention:
    Interpretation A (recommended):
        subsidy(0) = 0
        era = (height - 1) // 1,050,000   for height >= 1
        subsidy(height) = INITIAL_SUBSIDY >> era
    Interpretation B (conventional absolute-height division):
        subsidy(0) = 0
        era = height // 1,050,000
        subsidy(height) = INITIAL_SUBSIDY >> era
    Both are simulated and compared below.

Run from the repository root:
    python3 fairbit-docs/research/monetary_verification.py
    python3 fairbit-docs/research/monetary_verification.py --emit-vectors fairbit-docs/research/monetary_vectors.json

Recorded Python version for this verification: 3.12.3 (standard library only).
"""

from __future__ import annotations

import argparse
import json
import sys

COIN = 100_000_000
INITIAL_SUBSIDY = 100 * COIN
HALVING_INTERVAL = 1_050_000
MAX_SUPPLY_FBT = 210_000_000
MAX_SUPPLY = MAX_SUPPLY_FBT * COIN

# Sanity check on the approved constants themselves.
assert COIN == 100_000_000
assert INITIAL_SUBSIDY == 10_000_000_000
assert HALVING_INTERVAL == 1_050_000
assert MAX_SUPPLY == 21_000_000_000_000_000


def subsidy_a(height: int) -> int:
    """Interpretation A: post-genesis eligible-block counting."""
    if height < 1:
        return 0
    era = (height - 1) // HALVING_INTERVAL
    if era >= 64:
        return 0
    return INITIAL_SUBSIDY >> era


def subsidy_b(height: int) -> int:
    """Interpretation B: conventional absolute-height division."""
    if height < 1:
        return 0
    era = height // HALVING_INTERVAL
    if era >= 64:
        return 0
    return INITIAL_SUBSIDY >> era


def fbt_sats_to_string(sats: int) -> str:
    """Exact decimal formatting of integer atomic units as FBT."""
    sign = "-" if sats < 0 else ""
    a = abs(sats)
    return f"{sign}{a // COIN}.{a % COIN:08d}"


def build_era_table(subsidy_fn, interpretation: str) -> list[dict]:
    """Build the complete nonzero era table for one height convention."""
    rows: list[dict] = []
    era = 0
    while True:
        reward = INITIAL_SUBSIDY >> era if era < 64 else 0
        if reward == 0:
            break
        if interpretation == "A":
            start = era * HALVING_INTERVAL + 1
            end = (era + 1) * HALVING_INTERVAL
        elif interpretation == "B":
            start = 1 if era == 0 else era * HALVING_INTERVAL
            end = (era + 1) * HALVING_INTERVAL - 1
        else:
            raise ValueError(interpretation)
        count = end - start + 1
        assert count > 0
        # Cross-check the era formula at both endpoints.
        assert subsidy_fn(start) == reward
        assert subsidy_fn(end) == reward
        rows.append(
            {
                "era": era,
                "start_height": start,
                "end_height": end,
                "eligible_blocks": count,
                "reward_sats": reward,
                "reward_fbt": fbt_sats_to_string(reward),
                "era_issuance_sats": reward * count,
            }
        )
        era += 1
    return rows


def verify_invariants(rows: list[dict], label: str) -> tuple[int, int]:
    """Run required invariant assertions and return (actual_total, last_reward)."""
    print(f"\n=== Invariant checks: {label} ===")

    # 1. Initial subsidy is exactly 10,000,000,000 atomic units.
    assert rows[0]["reward_sats"] == 10_000_000_000
    print("OK: initial subsidy is 10,000,000,000 atomic units (100 FBT)")

    previous = None
    cumulative = 0
    max_seen = 0
    for row in rows:
        r = row["reward_sats"]
        assert isinstance(r, int) and r > 0
        assert r.bit_length() <= 63  # CAmount is int64_t
        if previous is not None:
            assert r == previous >> 1, f"{label}: not a right shift at era {row['era']}"
            assert r <= previous, f"{label}: subsidy increased at era {row['era']}"
        previous = r
        max_seen = max(max_seen, r * row["eligible_blocks"])
        cumulative += row["era_issuance_sats"]
        assert cumulative >= 0
        assert cumulative <= MAX_SUPPLY, f"{label}: exceeded MAX_SUPPLY"
    print("OK: every era halves by right shift; subsidy never increases or becomes negative")
    print("OK: every subsidy is an integer number of atomic units")
    print("OK: no eligible block creates more than the authorized era subsidy")
    print("OK: cumulative issuance never decreases and never exceeds MAX_SUPPLY")

    # Zero terminal behavior: all subsidy values from the last nonzero era on
    # are zero because the shift yields zero (64-bit guard prevents UB).
    last_reward = rows[-1]["reward_sats"]
    assert last_reward == 1
    assert (INITIAL_SUBSIDY >> (len(rows))) == 0
    print(f"OK: final nonzero era is era {rows[-1]['era']} with 1 atomic unit per block")
    print("OK: subsidy becomes zero permanently after the last nonzero era")

    actual_total = cumulative
    assert actual_total <= MAX_SUPPLY
    return actual_total, last_reward


def closed_form_halving_sum(initial: int) -> int:
    """Sum_{e>=0} floor(initial / 2^e) = 2*initial - popcount(initial)."""
    return 2 * initial - initial.bit_count()


def main() -> int:
    print(f"Python: {sys.version.split()[0]}")
    print("FAIRBIT approved monetary parameters:")
    print(f"  COIN = {COIN} atomic units per FBT")
    print(f"  INITIAL_SUBSIDY = {INITIAL_SUBSIDY} atomic units = {fbt_sats_to_string(INITIAL_SUBSIDY)} FBT")
    print(f"  HALVING_INTERVAL = {HALVING_INTERVAL} eligible blocks")
    print(f"  MAX_SUPPLY = {MAX_SUPPLY} atomic units = {fbt_sats_to_string(MAX_SUPPLY)} FBT")
    print("  Genesis reward = 0 FBT; premine = none")

    tables = {
        "A": build_era_table(subsidy_a, "A"),
        "B": build_era_table(subsidy_b, "B"),
    }

    results: dict[str, dict] = {}
    for label in ("A", "B"):
        rows = tables[label]
        print(f"\n=== Interpretation {label} era table ===")
        print("Era | Start height | End height | Eligible blocks | Reward (atomic) | Reward (FBT) | Era issuance (atomic) | Cumulative (atomic) | Cumulative (FBT)")
        print("--- | --- | --- | --- | --- | --- | --- | --- | ---")
        cumulative = 0
        for row in rows:
            cumulative += row["era_issuance_sats"]
            print(
                f"{row['era']} | {row['start_height']} | {row['end_height']} | "
                f"{row['eligible_blocks']} | {row['reward_sats']} | {row['reward_fbt']} | "
                f"{row['era_issuance_sats']} | {cumulative} | {fbt_sats_to_string(cumulative)}"
            )
        actual_total, _ = verify_invariants(rows, f"Interpretation {label}")
        # Cross-check sum by direct summation of era rows.
        era_sum = sum(row["era_issuance_sats"] for row in rows)
        assert era_sum == actual_total
        results[label] = {
            "rows": rows,
            "actual_total": actual_total,
            "residual": MAX_SUPPLY - actual_total,
            "nonzero_eras": len(rows),
            "last_nonzero_height": rows[-1]["end_height"],
            "first_zero_height": rows[-1]["end_height"] + 1,
        }

    # Independent closed-form identity for Interpretation A.
    print("\n=== Closed-form identity check ===")
    shifted_sum = closed_form_halving_sum(INITIAL_SUBSIDY)
    assert shifted_sum == 19_999_999_989, shifted_sum
    closed_form_total_a = shifted_sum * HALVING_INTERVAL
    assert closed_form_total_a == 20_999_999_988_450_000, closed_form_total_a
    assert closed_form_total_a == results["A"]["actual_total"]
    print(f"sum(INITIAL_SUBSIDY >> era) = 2*INITIAL_SUBSIDY - popcount(INITIAL_SUBSIDY) = {shifted_sum}")
    print(f"Interpretation A total = {closed_form_total_a} atomic units = {fbt_sats_to_string(closed_form_total_a)} FBT")
    print("OK: closed-form total equals era-table total")

    # Independent derivation for Interpretation B.
    total_b = closed_form_total_a - INITIAL_SUBSIDY
    assert total_b == 20_999_989_988_450_000, total_b
    assert total_b == results["B"]["actual_total"]
    print(f"Interpretation B total = A total - 100 FBT = {total_b} atomic units = {fbt_sats_to_string(total_b)} FBT")
    print("OK: Interpretation B differs from A by exactly one 100 FBT block")

    # Complete height-by-height loop over the whole issuance lifecycle for A.
    print("\n=== Complete height-by-height lifecycle sum (Interpretation A) ===")
    last_height_a = results["A"]["last_nonzero_height"]
    loop_total = 0
    for h in range(1, last_height_a + 1):
        loop_total += subsidy_a(h)
    assert loop_total == results["A"]["actual_total"], loop_total
    # Heights after the last issuing height must return zero.
    for h in range(last_height_a + 1, last_height_a + 101):
        assert subsidy_a(h) == 0
    print(f"OK: per-height loop over heights 1..{last_height_a} sums to {loop_total} atomic units")
    print(f"OK: heights {last_height_a + 1}..{last_height_a + 100} all return 0")

    # High-height safety check (no overflow, no subsidy resurrection).
    huge_heights = [
        2**31 - 1,
        2**31,
        2**32,
        2**63 - 1,
    ]
    for h in huge_heights:
        assert subsidy_a(h) == 0
        assert subsidy_b(h) == 0
    print("OK: very large heights (up to int64 max) return 0 with no overflow or resurrection")

    # Requested comparison boundaries.
    print("\n=== Required boundary comparison ===")
    requested_heights = [
        0,
        1,
        2,
        1_049_999,
        1_050_000,
        1_050_001,
        2_099_999,
        2_100_000,
        2_100_001,
        results["A"]["last_nonzero_height"],
        results["A"]["first_zero_height"],
    ]
    print("Height | A subsidy (atomic) | B subsidy (atomic)")
    print("--- | --- | ---")
    for h in requested_heights:
        print(f"{h} | {subsidy_a(h)} | {subsidy_b(h)}")

    print("\n=== Summary ===")
    for label in ("A", "B"):
        r = results[label]
        theoretical = 210_000_000 * COIN if label == "A" else 209_999_900 * COIN
        print(f"Interpretation {label}:")
        print(f"  Nonzero eras: {r['nonzero_eras']}")
        print(f"  Last nonzero height: {r['last_nonzero_height']}")
        print(f"  First zero height: {r['first_zero_height']}")
        print(f"  Last nonzero block reward: 1 atomic unit")
        print(f"  Theoretical total: {theoretical} atomic units = {fbt_sats_to_string(theoretical)} FBT")
        print(f"  Actual total: {r['actual_total']} atomic units = {fbt_sats_to_string(r['actual_total'])} FBT")
        print(f"  Residual unissued (cap - actual): {r['residual']} atomic units = {fbt_sats_to_string(r['residual'])} FBT")
        print(f"  Actual total <= MAX_SUPPLY: {r['actual_total'] <= MAX_SUPPLY}")

    print(f"\nVerification target A actual: 209,999,999.8845 FBT = {results['A']['actual_total']} atomic units")
    print(f"Verification target residual: 0.1155 FBT = {results['A']['residual']} atomic units")
    print(f"Interpretation A matches target: {results['A']['actual_total'] == 20_999_999_988_450_000 and results['A']['residual'] == 11_550_000}")
    print("ALL VERIFICATION CHECKS PASSED")

    parser = argparse.ArgumentParser(description="FAIRBIT monetary verification")
    parser.add_argument("--emit-vectors", metavar="PATH", help="write machine-readable vectors JSON")
    args = parser.parse_args()
    if args.emit_vectors:
        special = [0, 1, 2, 1_049_999, 1_050_000, 1_050_001, 2_099_999, 2_100_000, 2_100_001]
        boundary_heights: set[int] = set(special)
        for row in results["A"]["rows"]:
            boundary_heights.add(row["start_height"])
            boundary_heights.add(row["end_height"])
            if row["start_height"] > 0:
                boundary_heights.add(row["start_height"] - 1)
        boundary_heights.add(results["A"]["first_zero_height"])
        boundary_heights.add(results["A"]["first_zero_height"] + 1)

        vectors = []
        for h in sorted(boundary_heights):
            s = subsidy_a(h)
            era = None if h == 0 else (h - 1) // HALVING_INTERVAL
            vectors.append(
                {
                    "height": h,
                    "era": era,
                    "subsidy_sats": s,
                    "subsidy_fbt": fbt_sats_to_string(s),
                }
            )

        payload = {
            "schema": "fairbit-monetary-vectors-v1",
            "status": "Schedule 1 OWNER APPROVED 2026-12-16; Interpretation A RECOMMENDED, height convention requires owner confirmation",
            "date": "2026-12-16",
            "coin_sats": COIN,
            "parameters": {
                "initial_subsidy_sats": INITIAL_SUBSIDY,
                "halving_interval_blocks": HALVING_INTERVAL,
                "theoretical_max_supply_sats": MAX_SUPPLY,
                "genesis_reward_sats": 0,
                "premine_sats": 0,
                "halving_operation": "right shift of integer satoshis",
                "rounding": "truncate down to whole satoshis; residual remains unissued",
            },
            "height_convention_recommended": {
                "name": "Interpretation A (post-genesis eligible-block counting)",
                "formula": "subsidy(0)=0; era=(height-1)//1050000 for height>=1; subsidy(height)=INITIAL_SUBSIDY>>era",
                "owner_confirmation": "REQUIRED",
            },
            "era_table_recommended": [
                {
                    "era": row["era"],
                    "start_height": row["start_height"],
                    "end_height": row["end_height"],
                    "eligible_blocks": row["eligible_blocks"],
                    "reward_sats": row["reward_sats"],
                    "reward_fbt": row["reward_fbt"],
                    "era_issuance_sats": row["era_issuance_sats"],
                }
                for row in results["A"]["rows"]
            ],
            "totals_recommended": {
                "nonzero_eras": results["A"]["nonzero_eras"],
                "last_nonzero_subsidy_height": results["A"]["last_nonzero_height"],
                "first_zero_subsidy_height": results["A"]["first_zero_height"],
                "theoretical_total_sats": MAX_SUPPLY,
                "actual_total_sats": results["A"]["actual_total"],
                "actual_total_fbt": fbt_sats_to_string(results["A"]["actual_total"]),
                "residual_unissued_sats": results["A"]["residual"],
                "residual_unissued_fbt": fbt_sats_to_string(results["A"]["residual"]),
                "cap_exceeded": False,
            },
            "comparison_interpretation_b": {
                "formula": "subsidy(0)=0; era=height//1050000 for height>=1; subsidy(height)=INITIAL_SUBSIDY>>era",
                "last_nonzero_subsidy_height": results["B"]["last_nonzero_height"],
                "first_zero_subsidy_height": results["B"]["first_zero_height"],
                "theoretical_total_sats": 209_999_900 * COIN,
                "actual_total_sats": results["B"]["actual_total"],
                "actual_total_fbt": fbt_sats_to_string(results["B"]["actual_total"]),
                "residual_unissued_sats": results["B"]["residual"],
                "residual_unissued_fbt": fbt_sats_to_string(results["B"]["residual"]),
                "difference_vs_a_sats": results["B"]["actual_total"] - results["A"]["actual_total"],
            },
            "subsidy_vectors_recommended": vectors,
        }
        with open(args.emit_vectors, "w", encoding="utf-8", newline="\n") as f:
            json.dump(payload, f, indent=2, sort_keys=False)
            f.write("\n")
        print(f"Wrote vectors to {args.emit_vectors}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
