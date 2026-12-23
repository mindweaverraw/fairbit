#!/usr/bin/env python3
"""
FAIRBIT Phase C ASERT reference and vector checker.

This script implements aserti3-2d with exact integer arithmetic only.
It follows the published BCH ASERT specification and the Bitcoin ABC C++
integer semantics: signed integer division truncates toward zero, and
right shift of a negative signed integer is an arithmetic shift (floor).

It checks:
1. BCH mainnet-parameter vectors sampled from the official BCHN qa-assets
   aserti3-2d test vectors (runs 1, 3, 5, 8).
2. Whether floor division instead of truncating division changes results
   (to document why the division rule must be specified exactly).
3. FAIRBIT-specific proposed parameters: 60 s spacing, 7,200 s half-life.

This is research code for owner review. It does not define consensus rules.
"""

RADIX = 1 << 16  # 16 fractional bits


def bits_to_target(bits: int) -> int:
    size = bits >> 24
    word = bits & 0x007FFFFF
    if size <= 3:
        return word >> (8 * (3 - size))
    return word << (8 * (size - 3))


def target_to_bits(target: int) -> int:
    if target <= 0:
        raise ValueError("target must be positive")
    size = (target.bit_length() + 7) // 8
    if size <= 3:
        compact = target << (8 * (3 - size))
    else:
        compact = target >> (8 * (size - 3))
    if compact & 0x00800000:
        compact >>= 8
        size += 1
    return compact | (size << 24)


def trunc_div(a: int, b: int) -> int:
    """Integer division truncated toward zero (C++ signed division)."""
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b > 0) else -q


def asert_target(anchor_target: int, time_delta: int, height_delta: int,
                 spacing: int, halflife: int, pow_limit: int,
                 division: str = "trunc") -> int:
    """Return raw next target (clamped to [1, pow_limit]) per aserti3-2d."""
    numerator = (time_delta - spacing * (height_delta + 1)) * RADIX
    if division == "trunc":
        exponent = trunc_div(numerator, halflife)
    elif division == "floor":
        exponent = numerator // halflife
    else:
        raise ValueError(division)

    # Arithmetic right shift = floor division by 2^16.
    num_shifts = exponent >> 16
    frac = exponent - num_shifts * RADIX  # 0 <= frac < 65536
    assert 0 <= frac < 65536

    # Cubic approximation of 2^(frac/65536), scaled by 65536.
    factor = ((195_766_423_245_049 * frac
               + 971_821_376 * frac * frac
               + 5_127 * frac * frac * frac
               + (1 << 47)) >> 48) + RADIX
    next_target = anchor_target * factor
    if num_shifts < 0:
        next_target >>= -num_shifts
    else:
        next_target <<= num_shifts
    next_target >>= 16

    if next_target == 0:
        return 1
    if next_target > pow_limit:
        return pow_limit
    return next_target


def next_bits(anchor_bits: int, anchor_parent_time: int, anchor_height: int,
              height: int, block_time: int, spacing: int, halflife: int,
              max_bits: int, division: str = "trunc") -> int:
    pow_limit = bits_to_target(max_bits)
    anchor_target = bits_to_target(anchor_bits)
    target = asert_target(
        anchor_target,
        block_time - anchor_parent_time,
        height - anchor_height,
        spacing,
        halflife,
        pow_limit,
        division,
    )
    if target == 1:
        return target_to_bits(1)
    return target_to_bits(target)


# ---------------------------------------------------------------------------
# 1. BCH official sampled vectors (spacing 600, half-life 172800, max 0x1d00ffff)
# Source: BCHN qa-assets test_vectors/aserti3-2d runs 1, 3, 5, 8.
# ---------------------------------------------------------------------------
BCH_VECTORS = [
    ("run1 - 600 s blocks at the limit target", 0x1D00FFFF, 0, 1, [
        (2, 1200, 0x1D00FFFF), (3, 1800, 0x1D00FFFF), (11, 6600, 0x1D00FFFF),
    ]),
    ("run3 - 600 s blocks at the minimum target 0x01010000", 0x01010000, 0, 1, [
        (2, 1200, 0x01010000), (6, 3600, 0x01010000), (11, 6600, 0x01010000),
    ]),
    ("run5 - jumps of one half-life in height without time advance", 0x1D00FFFF, 0, 1, [
        (2, 0, 0x1D00FEC5), (290, 0, 0x1C7F62C0), (578, 0, 0x1C3FB160),
        (866, 0, 0x1C1FD8B0), (1154, 0, 0x1C0FEC58), (1442, 0, 0x1C07F62C),
        (1730, 0, 0x1C03FB16), (2018, 0, 0x1C01FD8B), (2306, 0, 0x1C00FEC5),
        (2594, 0, 0x1B7F62C0), (2882, 0, 0x1B3FB160), (3170, 0, 0x1B1FD8B0),
    ]),
    ("run8 - pseudo-random solve times, decreasing hashrate", 0x1802AEE8, 0, 1, [
        (2, 1200, 0x1802AEE8), (3, 1310, 0x1802AD91), (4, 1327, 0x1802ABF8),
        (5, 1739, 0x1802AB73), (6, 2219, 0x1802AB20), (7, 2604, 0x1802AA89),
        (8, 2746, 0x1802A94B), (9, 7099, 0x1802B39C), (10, 7099, 0x1802B1F2),
        (11, 7657, 0x1802B1D4), (12, 9595, 0x1802B58D),
    ]),
]


def check_bch_vectors(division: str = "trunc") -> tuple:
    passed = total = 0
    failures = []
    for desc, bits, parent_time, anchor_height, rows in BCH_VECTORS:
        for height, t, want in rows:
            total += 1
            got = next_bits(bits, parent_time, anchor_height, height, t,
                            600, 172800, 0x1D00FFFF, division)
            if got == want:
                passed += 1
            else:
                failures.append((desc, height, t, got, want))
    return passed, total, failures


# ---------------------------------------------------------------------------
# 2. FAIRBIT proposed parameters (spacing 60, half-life 7200, max 0x1d00ffff)
# Anchor: genesis height 0, anchor bits 0x1d00ffff, synthetic parent time = 0
# for vector presentation (relative times only).
# These vectors are generated by this reference and require independent
# implementation cross-check before they become consensus test vectors.
# ---------------------------------------------------------------------------
FAIRBIT_SPACING = 60
FAIRBIT_HALFLIFE = 7200
FAIRBIT_MAX_BITS = 0x1D00FFFF

# Vector time base. Anchor block is genesis at height 0 with nTime = ANCHOR_TIME.
# Its synthetic parent time is ANCHOR_TIME - spacing, so block height h on the
# ideal schedule has nTime = ANCHOR_TIME + h * spacing and returns anchor bits.
ANCHOR_TIME = 1_700_000_000
ANCHOR_PARENT_TIME = ANCHOR_TIME - FAIRBIT_SPACING


def make_fairbit_vectors() -> list:
    vectors = []
    anchor_bits = 0x1D00FFFF
    anchor_height = 0
    apt = ANCHOR_PARENT_TIME

    # Steady 60 s blocks at pow limit (neutral schedule).
    for h in [1, 2, 10, 100]:
        t = ANCHOR_TIME + h * 60
        vectors.append(("steady 60 s at pow limit", anchor_bits, apt,
                        anchor_height, h, t))

    # Fast blocks: 30 s spacing, target should decrease (harder) until clamp.
    for h in [1, 2, 10, 120, 240]:
        t = ANCHOR_TIME + h * 30
        vectors.append(("fast 30 s blocks", anchor_bits, apt,
                        anchor_height, h, t))

    # Slow blocks: 120 s spacing, target should increase until pow limit clamp.
    for h in [1, 10, 120, 240]:
        t = ANCHOR_TIME + h * 120
        vectors.append(("slow 120 s blocks", anchor_bits, apt,
                        anchor_height, h, t))

    # One-half-life timestamp offsets from the ideal schedule.
    for h, off in [(1, 7200), (10, 7200), (100, 7200), (1, -7200), (10, -7200)]:
        t = ANCHOR_TIME + h * 60 + off
        vectors.append(("half-life offset", anchor_bits, apt,
                        anchor_height, h, t))

    # Zero time delta and long-stalled chains (difficulty increases).
    for h in [1, 2, 100, 288, 1000000]:
        t = ANCHOR_TIME
        vectors.append(("zero time delta", anchor_bits, apt,
                        anchor_height, h, t))

    # Minimum target clamp.
    vectors.append(("minimum target clamp", 0x01010000, apt, 0, 10, ANCHOR_TIME + 600))
    # Mid target from BCH run8 anchor for diversity.
    for h, off in [(10, 0), (100, 0), (100, 7200), (100, -7200)]:
        t = ANCHOR_TIME + h * 60 + off
        vectors.append(("mid target anchor", 0x1802AEE8, apt, 0, h, t))

    out = []
    for desc, ab, apt2, ah, h, t in vectors:
        bits = next_bits(ab, apt2, ah, h, t, FAIRBIT_SPACING, FAIRBIT_HALFLIFE,
                         FAIRBIT_MAX_BITS)
        target = bits_to_target(bits)
        out.append((desc, ab, apt2, ah, h, t, bits, target))
    return out


def main() -> None:
    print("=== BCH official sampled vectors (truncating division, C++ semantics) ===")
    p, n, fail = check_bch_vectors("trunc")
    print(f"passed {p}/{n}")
    for f in fail:
        print("FAIL:", f)

    print("\n=== Same vectors with floor division (to show semantic difference) ===")
    p2, n2, fail2 = check_bch_vectors("floor")
    print(f"passed {p2}/{n2}")
    for f in fail2[:5]:
        print("DIFF:", f)

    print("\n=== FAIRBIT proposed-parameter vectors (spacing=60, half-life=7200) ===")
    print(f"anchor_parent_time = {ANCHOR_PARENT_TIME} (anchor height 0, anchor nTime = {ANCHOR_TIME})")
    print("Description | anchor_bits | anchor_parent_time | anchor_height | height | time | next_bits | next_target_hex")
    for desc, ab, apt, ah, h, t, bits, target in make_fairbit_vectors():
        print(f"{desc} | 0x{ab:08x} | {apt} | {ah} | {h} | {t} | 0x{bits:08x} | 0x{target:064x}")

    # Sanity: neutral timing returns exact anchor bits for all 3 anchors tested.
    print("\n=== Neutral-schedule invariant checks ===")
    for ab in [0x1D00FFFF, 0x1802AEE8, 0x1A2B3C4D]:
        for h in [1, 10, 1000]:
            t = ANCHOR_TIME + h * FAIRBIT_SPACING
            got = next_bits(ab, ANCHOR_PARENT_TIME, 0, h, t, FAIRBIT_SPACING,
                            FAIRBIT_HALFLIFE, FAIRBIT_MAX_BITS)
            print(f"anchor 0x{ab:08x}, height {h}: got 0x{got:08x}, {'OK' if got == ab else 'DIFF'}")


if __name__ == "__main__":
    main()
