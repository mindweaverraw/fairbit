// Copyright (c) 2009-2010 Satoshi Nakamoto
// Copyright (c) 2009-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef BITCOIN_CONSENSUS_MONETARY_H
#define BITCOIN_CONSENSUS_MONETARY_H

#include <consensus/amount.h>

#include <cstdint>
#include <limits>

namespace Consensus {

/** Subsidy height convention selected by the chain. */
enum class SubsidySchedule : uint8_t {
    /** Bitcoin: 50 COIN initial subsidy with era = height / interval. */
    BITCOIN_HALVING,
    /** FAIRBIT: height 0 has zero subsidy, era = (height - 1) / interval for height >= 1. */
    FAIRBIT_ELIGIBLE_BLOCKS,
};

/**
 * Lightweight, immutable value describing one chain's monetary rules.
 *
 * This type carries consensus monetary parameters only. It does not carry
 * network identity, genesis data, ports or address encoding.
 */
struct MonetaryRules {
    CAmount max_money{21'000'000 * COIN};
    CAmount initial_subsidy{50 * COIN};
    int halving_interval{210'000};
    SubsidySchedule schedule{SubsidySchedule::BITCOIN_HALVING};

    constexpr bool MoneyRange(CAmount value) const
    {
        return value >= 0 && value <= max_money;
    }

    constexpr bool IsValid() const
    {
        if (max_money <= 0 || max_money > std::numeric_limits<CAmount>::max() / 2) {
            return false;
        }
        if (initial_subsidy <= 0 || initial_subsidy > max_money) {
            return false;
        }
        if (halving_interval <= 0) {
            return false;
        }
        return schedule == SubsidySchedule::BITCOIN_HALVING ||
               schedule == SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS;
    }

    /** Return the subsidy in satoshis for a block at the given height. */
    CAmount GetSubsidy(int height) const
    {
        if (halving_interval <= 0 || initial_subsidy <= 0) {
            return 0;
        }

        if (schedule == SubsidySchedule::BITCOIN_HALVING) {
            if (height < 0) {
                return 0;
            }
            // Preserve the upstream Bitcoin formula for all valid heights.
            const int halvings = height / halving_interval;
            if (halvings >= 64) {
                return 0;
            }
            CAmount subsidy = initial_subsidy;
            subsidy >>= halvings;
            return subsidy;
        }

        if (schedule == SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS) {
            // FAIRBIT Interpretation A: height 0 has no subsidy and era counting
            // starts at height 1.
            if (height <= 0) {
                return 0;
            }
            const int64_t era = (static_cast<int64_t>(height) - 1) / halving_interval;
            if (era >= 64) {
                return 0;
            }
            CAmount subsidy = initial_subsidy;
            subsidy >>= static_cast<int>(era);
            return subsidy;
        }

        // Invalid or unsupported schedule values have no subsidy.
        return 0;
    }
};

/** Bitcoin monetary defaults, preserved unchanged. */
constexpr MonetaryRules BitcoinMonetaryRules()
{
    return MonetaryRules{};
}

static_assert(MonetaryRules{}.IsValid());
static_assert(BitcoinMonetaryRules().max_money == MAX_MONEY);

} // namespace Consensus

#endif // BITCOIN_CONSENSUS_MONETARY_H
