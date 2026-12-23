#!/usr/bin/env python3
"""
FAIRBIT monetary policy simulation.

Purpose:
    Exact integer-only simulation of the owner-approved FAIRBIT Schedule 1
    issuance schedule, plus historical comparison schedules 2 and 3 that were
    considered in Phase C and are not approved.

Status:
    Schedule 1 is OWNER APPROVED (2026-12-16):
        INITIAL_SUBSIDY = 100 FBT
        HALVING_INTERVAL = 1,050,000 eligible blocks
        Genesis reward = 0 FBT; premine = none
        Rounding = right shift, truncating downward to whole atomic units
        Residual rounding dust remains unissued
    The block-height convention is RECOMMENDED as Interpretation A in this
    script and requires separate owner confirmation. See
    PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md and monetary_verification.py.

Conventions:
    COIN = 100,000,000 atomic units per FBT (same precision as Bitcoin Core).
    Height 0 (genesis) has subsidy 0.
    Interpretation A: for height h >= 1, era = (h - 1) // HALVING_INTERVAL.
    So heights 1..1,050,000 are era 0 and receive 100 FBT.
    All reward values are in atomic units unless marked FBT.
    No floating point is used anywhere in this script.

Reproduce from the repository root:
    python3 fairbit-docs/research/monetary_simulation.py

Recorded Python version for this simulation: 3.12.3 (standard library only).
"""

COIN = 100_000_000
MAX_SUPPLY_FBT = 210_000_000
MAX_SUPPLY = MAX_SUPPLY_FBT * COIN  # 21,000,000,000,000,000 atomic units

# Owner-approved Schedule 1 parameters.
INITIAL_SUBSIDY = 100 * COIN
HALVING_INTERVAL = 1_050_000


def schedule_halving(height: int, initial_reward: int, interval: int) -> int:
    """Schedule 1 (OWNER APPROVED): halving by right shift on eligible blocks.

    Recommended height convention (Interpretation A):
        subsidy(0) = 0
        era = (height - 1) // interval     for height >= 1
        subsidy(height) = initial_reward >> era
    """
    if height < 1:
        return 0
    era = (height - 1) // interval
    # C++ right shift by >= width is undefined; return 0 for large eras.
    if era >= 64:
        return 0
    return initial_reward >> era


def schedule_halving_interpretation_b(height: int, initial_reward: int, interval: int) -> int:
    """Historical comparison only: conventional absolute-height division.

    Not approved. Kept to show the difference from Interpretation A.
    """
    if height < 1:
        return 0
    era = height // interval
    if era >= 64:
        return 0
    return initial_reward >> era


def schedule_geometric(height: int, initial_reward: int, epoch_len: int,
                       numerator: int = 598, denominator: int = 625) -> int:
    """Schedule 2/3 (NOT APPROVED): geometric reduction by rational 598/625.

    The factor 598/625 is exactly (1 - 0.0432), i.e. a 4.32% reduction.
    The next epoch reward is floor(previous * 598 / 625) using integer
    multiplication and floor division only.
    """
    if height < 1:
        return 0
    epoch = (height - 1) // epoch_len
    reward = initial_reward
    for _ in range(epoch):
        reward = (reward * numerator) // denominator
        if reward == 0:
            return 0
    return reward


def exact_geometric_reward(epoch: int, initial_reward: int,
                           numerator: int = 598, denominator: int = 625) -> int:
    """Exact rational floor(initial * numerator^epoch / denominator^epoch).

    Used only to quantify recurrence rounding for rejected Schedule 2.
    """
    return (initial_reward * pow(numerator, epoch)) // pow(denominator, epoch)


def simulate(name: str, initial_reward: int, epoch_len: int, kind: str,
             numerator: int = 598, denominator: int = 625) -> dict:
    """Simulate a full issuance schedule with exact integers."""
    epoch_rewards = []

    if kind == "halving":
        era = 0
        while True:
            r = initial_reward >> era if era < 64 else 0
            if r == 0:
                break
            epoch_rewards.append(r)
            era += 1
        last_epoch = len(epoch_rewards) - 1
        last_height = last_epoch * epoch_len + epoch_len
    elif kind == "geometric":
        r = initial_reward
        while True:
            epoch_rewards.append(r)
            r_next = (r * numerator) // denominator
            if r_next == 0:
                break
            r = r_next
        last_epoch = len(epoch_rewards) - 1
        last_height = (last_epoch + 1) * epoch_len
    else:
        raise ValueError(kind)

    # Heights in epoch e are [e * epoch_len + 1, (e + 1) * epoch_len].
    cumulative = []
    running = 0
    for r in epoch_rewards:
        running += r * epoch_len
        cumulative.append(running)

    actual_total = running
    if kind == "halving":
        # Theoretical sum of initial / 2^e over e >= 0 is 2 * initial.
        theoretical_total = initial_reward * epoch_len * 2
    else:
        # Sum_{e>=0} initial * (598/625)^e = initial * 625 / 27.
        theoretical_total = (initial_reward * epoch_len * denominator) // (denominator - numerator)

    return {
        "name": name,
        "kind": kind,
        "initial_reward": initial_reward,
        "epoch_len": epoch_len,
        "epoch_rewards": epoch_rewards,
        "cumulative": cumulative,
        "actual_total": actual_total,
        "theoretical_total": theoretical_total,
        "cap_remaining": MAX_SUPPLY - actual_total,
        "last_epoch": last_epoch,
        "last_height": last_height,
        "epochs": len(epoch_rewards),
    }


def fbt(amount_sats: int) -> str:
    """Format atomic units as FBT with 8 decimals using integer math only."""
    sign = "-" if amount_sats < 0 else ""
    a = abs(amount_sats)
    return f"{sign}{a // COIN}.{a % COIN:08d}"


def print_schedule(s: dict, print_all_epochs: bool = False) -> None:
    print(f"\n=== {s['name']} ===")
    print(f"Kind: {s['kind']}, initial reward: {fbt(s['initial_reward'])} FBT, epoch length: {s['epoch_len']} blocks")
    print(f"Nonzero reward epochs: {s['epochs']} (last epoch index {s['last_epoch']}, last issuing height {s['last_height']})")
    print(f"Theoretical total (exact rational limit): {s['theoretical_total']} atomic units = {fbt(s['theoretical_total'])} FBT")
    print(f"Actual total with integer rounding:       {s['actual_total']} atomic units = {fbt(s['actual_total'])} FBT")
    print(f"Rounding loss vs theoretical:             {s['theoretical_total'] - s['actual_total']} atomic units")
    print(f"Cap remaining (MAX_SUPPLY - actual):      {s['cap_remaining']} atomic units = {fbt(s['cap_remaining'])} FBT")
    print(f"Cap exceeded: {'YES' if s['actual_total'] > MAX_SUPPLY else 'NO'}")

    epochs = len(s["epoch_rewards"])
    if print_all_epochs:
        picks = list(range(epochs))
    else:
        picks = sorted(set([0, 1, 2, 3, 5, 11, 23, 47, 95, 191, 383, epochs - 1]))
        picks = [p for p in picks if 0 <= p < epochs]
    print("\nEpoch | Start height | End height | Reward/block (atomic) | Reward/block (FBT) | Epoch issuance (atomic) | Epoch issuance (FBT) | Cumulative (atomic) | Cumulative (FBT) | Remaining to cap (FBT)")
    print("--- | --- | --- | --- | --- | --- | --- | --- | --- | ---")
    cum = 0
    for e in range(epochs):
        r = s["epoch_rewards"][e]
        cum += r * s["epoch_len"]
        if e in picks:
            start = e * s["epoch_len"] + 1
            end = (e + 1) * s["epoch_len"]
            print(
                f"{e} | {start} | {end} | {r} | {fbt(r)} | {r * s['epoch_len']} | "
                f"{fbt(r * s['epoch_len'])} | {cum} | {fbt(cum)} | {fbt(MAX_SUPPLY - cum)}"
            )
    print()


def main() -> None:
    print(f"MAX_SUPPLY = {MAX_SUPPLY} atomic units = {fbt(MAX_SUPPLY)} FBT")
    print("COIN = 100,000,000 atomic units per FBT")

    # OWNER-APPROVED Schedule 1.
    s1 = simulate(
        "Schedule 1 (OWNER APPROVED): Halving, 100 FBT start, 1,050,000-block eras",
        initial_reward=INITIAL_SUBSIDY,
        epoch_len=HALVING_INTERVAL,
        kind="halving",
    )
    print_schedule(s1, print_all_epochs=True)

    # Historical rejected alternatives (kept for the Phase C analysis record).
    s2 = simulate(
        "Schedule 2 (NOT APPROVED): Geometric 4.32%/epoch, 100 FBT start, 90,720-block epochs",
        initial_reward=100 * COIN,
        epoch_len=90_720,
        kind="geometric",
    )
    s3 = simulate(
        "Schedule 3 (NOT APPROVED): Geometric 4.32%/epoch, 210 FBT start, 43,200-block epochs",
        initial_reward=210 * COIN,
        epoch_len=43_200,
        kind="geometric",
    )

    # ---- Required Schedule 1 invariant assertions ----
    assert INITIAL_SUBSIDY == 10_000_000_000
    assert s1["epochs"] == 34
    assert s1["last_height"] == 35_700_000
    assert s1["actual_total"] == 20_999_999_988_450_000
    assert s1["actual_total"] == s1["theoretical_total"] - 11_550_000
    assert s1["cap_remaining"] == 11_550_000
    assert s1["actual_total"] <= MAX_SUPPLY
    assert s1["epoch_rewards"][0] == INITIAL_SUBSIDY
    for i in range(1, len(s1["epoch_rewards"])):
        assert s1["epoch_rewards"][i] == s1["epoch_rewards"][i - 1] >> 1
        assert 0 < s1["epoch_rewards"][i] < s1["epoch_rewards"][i - 1]
    assert s1["epoch_rewards"][-1] == 1
    assert all(c > 0 for c in s1["epoch_rewards"])
    assert all(isinstance(r, int) for r in s1["epoch_rewards"])
    prev_cum = 0
    for c in s1["cumulative"]:
        assert c > prev_cum
        assert c <= MAX_SUPPLY
        prev_cum = c

    print("=== Required boundary checks (Schedule 1, Interpretation A recommended) ===")
    checks = [
        ("height 0 (genesis)", schedule_halving(0, INITIAL_SUBSIDY, HALVING_INTERVAL), 0),
        ("height 1 (first eligible)", schedule_halving(1, INITIAL_SUBSIDY, HALVING_INTERVAL), 100 * COIN),
        ("height 2", schedule_halving(2, INITIAL_SUBSIDY, HALVING_INTERVAL), 100 * COIN),
        ("height 1,049,999", schedule_halving(1_049_999, INITIAL_SUBSIDY, HALVING_INTERVAL), 100 * COIN),
        ("height 1,050,000 (last era 0)", schedule_halving(1_050_000, INITIAL_SUBSIDY, HALVING_INTERVAL), 100 * COIN),
        ("height 1,050,001 (first era 1)", schedule_halving(1_050_001, INITIAL_SUBSIDY, HALVING_INTERVAL), 50 * COIN),
        ("height 2,099,999", schedule_halving(2_099_999, INITIAL_SUBSIDY, HALVING_INTERVAL), 50 * COIN),
        ("height 2,100,000 (last era 1)", schedule_halving(2_100_000, INITIAL_SUBSIDY, HALVING_INTERVAL), 50 * COIN),
        ("height 2,100,001 (first era 2)", schedule_halving(2_100_001, INITIAL_SUBSIDY, HALVING_INTERVAL), 25 * COIN),
        ("height 34,650,001 (first era 33)", schedule_halving(34_650_001, INITIAL_SUBSIDY, HALVING_INTERVAL), 1),
        ("height 35,700,000 (final nonzero)", schedule_halving(35_700_000, INITIAL_SUBSIDY, HALVING_INTERVAL), 1),
        ("height 35,700,001 (first zero)", schedule_halving(35_700_001, INITIAL_SUBSIDY, HALVING_INTERVAL), 0),
        ("height 2**31 - 1", schedule_halving(2**31 - 1, INITIAL_SUBSIDY, HALVING_INTERVAL), 0),
        ("height 2**63 - 1", schedule_halving(2**63 - 1, INITIAL_SUBSIDY, HALVING_INTERVAL), 0),
        ("height -1 (guard)", schedule_halving(-1, INITIAL_SUBSIDY, HALVING_INTERVAL), 0),
    ]
    for label, got, want in checks:
        status = "OK" if got == want else "FAIL"
        assert got == want, f"{label}: got {got}, expected {want}"
        print(f"{status}: {label}: got {got}, expected {want}")

    # Verification targets stated by the owner.
    assert fbt(s1["actual_total"]) == "209999999.88450000"
    assert fbt(s1["cap_remaining"]) == "0.11550000"
    print("\nVerification target actual issuance: 209,999,999.8845 FBT (209999999.88450000)")
    print("Verification target residual dust:   0.1155 FBT (0.11550000)")
    print("OK: independently reproduced target figures")

    # Show the height-convention difference explicitly.
    b_total = s1["actual_total"] - INITIAL_SUBSIDY
    print("\n=== Height convention comparison ===")
    print("Interpretation A (recommended): heights 1..1,050,000 = 1,050,000 eligible blocks at 100 FBT")
    print("Interpretation B (absolute):    heights 1..1,049,999 receive 100 FBT; height 1,050,000 receives 50 FBT")
    print(f"Interpretation B actual total: {b_total} atomic units = {fbt(b_total)} FBT (difference: -100.00000000 FBT)")
    assert schedule_halving_interpretation_b(1_050_000, INITIAL_SUBSIDY, HALVING_INTERVAL) == 50 * COIN

    # Historical schedules 2 and 3: display summaries (not approved).
    for s in (s2, s3):
        print_schedule(s)

    print("=== Schedule 2 recurrence vs exact rational floor (NOT APPROVED) ===")
    for e in [0, 1, 10, 50, 100, 200, 400]:
        iterative = schedule_geometric(e * 90_720 + 1, 100 * COIN, 90_720)
        exact = exact_geometric_reward(e, 100 * COIN)
        print(f"epoch {e}: iterative={iterative}, exact_floor={exact}, diff={exact - iterative}")

    assert all(s["actual_total"] <= MAX_SUPPLY for s in (s1, s2, s3))
    print("\nALL SCHEDULES BELOW OR EQUAL TO CAP: True")
    print("APPROVED SCHEDULE 1 ALL ASSERTIONS PASSED")


if __name__ == "__main__":
    main()
