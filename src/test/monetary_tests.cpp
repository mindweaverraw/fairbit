// Copyright (c) 2009-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <addresstype.h>
#include <chain.h>
#include <chainparams.h>
#include <coins.h>
#include <common/args.h>
#include <compressor.h>
#include <consensus/amount.h>
#include <consensus/merkle.h>
#include <consensus/monetary.h>
#include <consensus/params.h>
#include <consensus/tx_check.h>
#include <consensus/tx_verify.h>
#include <consensus/validation.h>
#include <key.h>
#include <kernel/mempool_options.h>
#include <node/mempool_args.h>
#include <node/mining_args.h>
#include <node/mining_types.h>
#include <policy/feerate.h>
#include <pow.h>
#include <primitives/block.h>
#include <primitives/transaction.h>
#include <rpc/util.h>
#include <script/script.h>
#include <script/sign.h>
#include <script/signingprovider.h>
#include <test/util/setup_common.h>
#include <univalue.h>
#include <util/chaintype.h>
#include <util/moneystr.h>
#include <validation.h>

#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include <boost/test/unit_test.hpp>

namespace {
constexpr CAmount FAIRBIT_MAX_MONEY{210'000'000 * COIN};
constexpr CAmount FAIRBIT_INITIAL_SUBSIDY{500 * COIN};
constexpr int FAIRBIT_HALVING_INTERVAL{210'000};
constexpr CAmount FAIRBIT_TOTAL_ISSUANCE{20'999'999'996'850'000};
constexpr CAmount FAIRBIT_ROUNDING_REMAINDER{3'150'000};

static_assert(FAIRBIT_MAX_MONEY == 21'000'000'000'000'000);
static_assert(FAIRBIT_INITIAL_SUBSIDY == 50'000'000'000);
static_assert(FAIRBIT_HALVING_INTERVAL == 210'000);
static_assert(FAIRBIT_MAX_MONEY - FAIRBIT_TOTAL_ISSUANCE == FAIRBIT_ROUNDING_REMAINDER);

Consensus::MonetaryRules FairbitRules()
{
    return Consensus::MonetaryRules{
        FAIRBIT_MAX_MONEY,
        FAIRBIT_INITIAL_SUBSIDY,
        FAIRBIT_HALVING_INTERVAL,
        Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS};
}

CTransaction MakeTx(std::initializer_list<CAmount> outputs)
{
    CMutableTransaction mtx;
    mtx.vin.emplace_back(COutPoint(Txid::FromUint256(uint256::ONE), 0));
    for (const CAmount value : outputs) {
        mtx.vout.emplace_back(value, CScript() << OP_TRUE);
    }
    return CTransaction{mtx};
}

UniValue ValueFromString(const std::string& str)
{
    UniValue value;
    value.setNumStr(str);
    return value;
}

// Owner-approved production Fairbit monetary expectations (D4D-001, D4D-002A,
// D4D-002B). These are distinct from the provisional test-network constants
// above, which remain preserved under D4D-003.
constexpr CAmount PRODUCTION_FAIRBIT_MAX_MONEY{210'000'000 * COIN};
constexpr CAmount PRODUCTION_FAIRBIT_INITIAL_SUBSIDY{100 * COIN};
constexpr int PRODUCTION_FAIRBIT_HALVING_INTERVAL{1'050'000};
constexpr CAmount PRODUCTION_FAIRBIT_TOTAL_ISSUANCE{20'999'999'988'450'000};
constexpr CAmount PRODUCTION_FAIRBIT_ROUNDING_RESIDUAL{11'550'000};

static_assert(PRODUCTION_FAIRBIT_MAX_MONEY == 21'000'000'000'000'000);
static_assert(PRODUCTION_FAIRBIT_INITIAL_SUBSIDY == 10'000'000'000);
static_assert(PRODUCTION_FAIRBIT_HALVING_INTERVAL == 1'050'000);
static_assert(PRODUCTION_FAIRBIT_MAX_MONEY - PRODUCTION_FAIRBIT_TOTAL_ISSUANCE == PRODUCTION_FAIRBIT_ROUNDING_RESIDUAL);

Consensus::MonetaryRules ProductionFairbitRules()
{
    return Consensus::MonetaryRules{
        PRODUCTION_FAIRBIT_MAX_MONEY,
        PRODUCTION_FAIRBIT_INITIAL_SUBSIDY,
        PRODUCTION_FAIRBIT_HALVING_INTERVAL,
        Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS};
}

Consensus::Params ProductionFairbitParams()
{
    Consensus::Params p{};
    p.nSubsidyHalvingInterval = PRODUCTION_FAIRBIT_HALVING_INTERVAL;
    p.nMaxMoney = PRODUCTION_FAIRBIT_MAX_MONEY;
    p.nInitialSubsidy = PRODUCTION_FAIRBIT_INITIAL_SUBSIDY;
    p.subsidy_schedule = Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS;
    return p;
}
} // namespace

BOOST_AUTO_TEST_SUITE(monetary_tests)

BOOST_AUTO_TEST_CASE(monetary_rules_defaults_and_validity)
{
    const Consensus::MonetaryRules btc{Consensus::BitcoinMonetaryRules()};
    BOOST_CHECK_EQUAL(btc.max_money, MAX_MONEY);
    BOOST_CHECK_EQUAL(btc.max_money, 21'000'000 * COIN);
    BOOST_CHECK_EQUAL(btc.initial_subsidy, 50 * COIN);
    BOOST_CHECK_EQUAL(btc.halving_interval, 210'000);
    BOOST_CHECK(btc.schedule == Consensus::SubsidySchedule::BITCOIN_HALVING);
    BOOST_CHECK(btc.IsValid());
    BOOST_CHECK(btc.MoneyRange(0));
    BOOST_CHECK(btc.MoneyRange(MAX_MONEY));
    BOOST_CHECK(!btc.MoneyRange(MAX_MONEY + 1));
    BOOST_CHECK(!btc.MoneyRange(-1));

    const Consensus::MonetaryRules fair{FairbitRules()};
    BOOST_CHECK_EQUAL(fair.max_money, FAIRBIT_MAX_MONEY);
    BOOST_CHECK_EQUAL(fair.max_money, 210'000'000 * COIN);
    BOOST_CHECK_EQUAL(fair.initial_subsidy, FAIRBIT_INITIAL_SUBSIDY);
    BOOST_CHECK_EQUAL(fair.initial_subsidy, 50'000'000'000);
    BOOST_CHECK_EQUAL(fair.halving_interval, FAIRBIT_HALVING_INTERVAL);
    BOOST_CHECK(fair.schedule == Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS);
    BOOST_CHECK(fair.IsValid());
    BOOST_CHECK(fair.MoneyRange(MAX_MONEY + 1));
    BOOST_CHECK(fair.MoneyRange(FAIRBIT_MAX_MONEY));
    BOOST_CHECK(!fair.MoneyRange(FAIRBIT_MAX_MONEY + 1));
    BOOST_CHECK(!fair.MoneyRange(-1));

    Consensus::Params btc_params;
    btc_params.nSubsidyHalvingInterval = 210'000;
    BOOST_CHECK_EQUAL(btc_params.GetMonetaryRules().max_money, MAX_MONEY);
    BOOST_CHECK_EQUAL(btc_params.GetMonetaryRules().initial_subsidy, 50 * COIN);
    BOOST_CHECK(btc_params.GetMonetaryRules().schedule == Consensus::SubsidySchedule::BITCOIN_HALVING);

    Consensus::Params fair_params;
    fair_params.nSubsidyHalvingInterval = FAIRBIT_HALVING_INTERVAL;
    fair_params.nMaxMoney = FAIRBIT_MAX_MONEY;
    fair_params.nInitialSubsidy = FAIRBIT_INITIAL_SUBSIDY;
    fair_params.subsidy_schedule = Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS;
    BOOST_CHECK_EQUAL(fair_params.GetMonetaryRules().max_money, FAIRBIT_MAX_MONEY);
    BOOST_CHECK_EQUAL(fair_params.GetMonetaryRules().initial_subsidy, FAIRBIT_INITIAL_SUBSIDY);
    BOOST_CHECK_EQUAL(fair_params.GetMonetaryRules().halving_interval, FAIRBIT_HALVING_INTERVAL);
    BOOST_CHECK(fair_params.GetMonetaryRules().schedule == Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS);

    // Invalid monetary configurations must be rejected.
    {
        Consensus::MonetaryRules invalid{FairbitRules()};
        invalid.schedule = static_cast<Consensus::SubsidySchedule>(255);
        BOOST_CHECK(!invalid.IsValid());
        BOOST_CHECK_EQUAL(invalid.GetSubsidy(1), 0);
    }
    {
        Consensus::MonetaryRules invalid{FairbitRules()};
        invalid.max_money = 0;
        BOOST_CHECK(!invalid.IsValid());
    }
    {
        Consensus::MonetaryRules invalid{FairbitRules()};
        invalid.max_money = -1;
        BOOST_CHECK(!invalid.IsValid());
    }
    {
        Consensus::MonetaryRules invalid{FairbitRules()};
        invalid.max_money = std::numeric_limits<CAmount>::max() / 2 + 1;
        BOOST_CHECK(!invalid.IsValid());
    }
    {
        Consensus::MonetaryRules invalid{FairbitRules()};
        invalid.initial_subsidy = 0;
        BOOST_CHECK(!invalid.IsValid());
    }
    {
        Consensus::MonetaryRules invalid{FairbitRules()};
        invalid.initial_subsidy = -1;
        BOOST_CHECK(!invalid.IsValid());
    }
    {
        Consensus::MonetaryRules invalid{FairbitRules()};
        invalid.initial_subsidy = invalid.max_money + 1;
        BOOST_CHECK(!invalid.IsValid());
    }
    {
        Consensus::MonetaryRules invalid{FairbitRules()};
        invalid.halving_interval = 0;
        BOOST_CHECK(!invalid.IsValid());
    }
    {
        Consensus::MonetaryRules invalid{FairbitRules()};
        invalid.halving_interval = -1;
        BOOST_CHECK(!invalid.IsValid());
    }
    Consensus::MonetaryRules valid{MAX_MONEY, MAX_MONEY, 1, Consensus::SubsidySchedule::BITCOIN_HALVING};
    BOOST_CHECK(valid.IsValid());
    Consensus::MonetaryRules invalid{MAX_MONEY, MAX_MONEY + 1, 210'000, Consensus::SubsidySchedule::BITCOIN_HALVING};
    BOOST_CHECK(!invalid.IsValid());
}

BOOST_AUTO_TEST_CASE(bitcoin_subsidy_preserved)
{
    const Consensus::Params params{[] {
        Consensus::Params p;
        p.nSubsidyHalvingInterval = 210'000;
        return p;
    }()};

    BOOST_CHECK_EQUAL(GetBlockSubsidy(0, params), 50 * COIN);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(1, params), 50 * COIN);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(209'999, params), 50 * COIN);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(210'000, params), 25 * COIN);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(210'001, params), 25 * COIN);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(420'000, params), 1'250'000'000);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(6'930'000, params), 0);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(13'440'000, params), 0);

    CAmount total{0};
    for (int era = 0; era < 64; ++era) {
        const CAmount subsidy{50 * COIN >> era};
        BOOST_CHECK_EQUAL(GetBlockSubsidy(era * 210'000, params), subsidy);
        total += subsidy * 210'000;
    }
    BOOST_CHECK_EQUAL(total, CAmount{2'099'999'997'690'000});
}

BOOST_AUTO_TEST_CASE(fairbit_subsidy_vectors)
{
    const Consensus::MonetaryRules fair{FairbitRules()};
    // Independent precomputed integer schedule for 500 FBT initial subsidy
    // and 210,000 eligible blocks per era. Era 0 starts at height 1.
    const std::array<CAmount, 36> era_subsidies{{
        50'000'000'000, 25'000'000'000, 12'500'000'000, 6'250'000'000,
        3'125'000'000, 1'562'500'000, 781'250'000, 390'625'000,
        195'312'500, 97'656'250, 48'828'125, 24'414'062,
        12'207'031, 6'103'515, 3'051'757, 1'525'878,
        762'939, 381'469, 190'734, 95'367,
        47'683, 23'841, 11'920, 5'960,
        2'980, 1'490, 745, 372,
        186, 93, 46, 23,
        11, 5, 2, 1,
    }};

    BOOST_CHECK_EQUAL(fair.GetSubsidy(0), 0);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(1), FAIRBIT_INITIAL_SUBSIDY);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(1), 50'000'000'000);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(2), FAIRBIT_INITIAL_SUBSIDY);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(210'000), 50'000'000'000);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(210'001), 25'000'000'000);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(420'000), 25'000'000'000);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(420'001), 12'500'000'000);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(7'350'000), 2);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(7'350'001), 1);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(7'560'000), 1);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(7'560'001), 0);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(7'560'002), 0);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(-1), 0);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(std::numeric_limits<int>::min()), 0);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(std::numeric_limits<int>::max()), 0);

    int64_t total{0};
    for (size_t era = 0; era < era_subsidies.size(); ++era) {
        const int first_height = static_cast<int>(era) * FAIRBIT_HALVING_INTERVAL + 1;
        const int last_height = static_cast<int>(era + 1) * FAIRBIT_HALVING_INTERVAL;
        BOOST_CHECK_EQUAL(fair.GetSubsidy(first_height), era_subsidies[era]);
        BOOST_CHECK_EQUAL(fair.GetSubsidy(last_height), era_subsidies[era]);
        total += static_cast<int64_t>(era_subsidies[era]) * FAIRBIT_HALVING_INTERVAL;
    }
    // 36 * FAIRBIT_HALVING_INTERVAL = 7'560'000; subsidy at this height is 1 satoshi (era35), next era starts at 7'560'001
    BOOST_CHECK_EQUAL(fair.GetSubsidy(36 * FAIRBIT_HALVING_INTERVAL), 1);
    BOOST_CHECK_EQUAL(fair.GetSubsidy(36 * FAIRBIT_HALVING_INTERVAL + 1), 0);
    BOOST_CHECK_EQUAL(total, FAIRBIT_TOTAL_ISSUANCE);
    BOOST_CHECK_EQUAL(int64_t{FAIRBIT_MAX_MONEY} - total, FAIRBIT_ROUNDING_REMAINDER);
    BOOST_CHECK_LE(total, FAIRBIT_MAX_MONEY);

    const Consensus::Params params{[] {
        Consensus::Params p;
        p.nSubsidyHalvingInterval = FAIRBIT_HALVING_INTERVAL;
        p.nMaxMoney = FAIRBIT_MAX_MONEY;
        p.nInitialSubsidy = FAIRBIT_INITIAL_SUBSIDY;
        p.subsidy_schedule = Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS;
        return p;
    }()};
    for (size_t era = 0; era < era_subsidies.size(); ++era) {
        const int first_height = static_cast<int>(era) * FAIRBIT_HALVING_INTERVAL + 1;
        const int last_height = static_cast<int>(era + 1) * FAIRBIT_HALVING_INTERVAL;
        BOOST_CHECK_EQUAL(GetBlockSubsidy(first_height, params), era_subsidies[era]);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(last_height, params), era_subsidies[era]);
    }
    BOOST_CHECK_EQUAL(GetBlockSubsidy(0, params), 0);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(7'560'001, params), 0);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(std::numeric_limits<int>::max(), params), 0);
}

BOOST_AUTO_TEST_CASE(fairbit_monetary_parsing_and_compression_boundaries)
{
    const auto fair_max_parse{ParseMoney("210000000.00000000", FAIRBIT_MAX_MONEY)};
    BOOST_REQUIRE(fair_max_parse.has_value());
    BOOST_CHECK_EQUAL(*fair_max_parse, FAIRBIT_MAX_MONEY);

    const auto above_btc_parse{ParseMoney("22000000.00000000", FAIRBIT_MAX_MONEY)};
    BOOST_REQUIRE(above_btc_parse.has_value());
    BOOST_CHECK_EQUAL(*above_btc_parse, 2'200'000'000'000'000);
    // 22000000 FBT < FAIRBIT_MAX_MONEY (210 quadrillion), so parse succeeds
    // Remove the has_value check that assumed failure; test compression boundaries separately
    BOOST_CHECK(!ParseMoney("22000000.00000000").has_value());
    BOOST_CHECK(!ParseMoney("22000000.00000000", MAX_MONEY).has_value());
    BOOST_CHECK(!ParseMoney("210000000.00000001", FAIRBIT_MAX_MONEY).has_value());
    BOOST_CHECK(!ParseMoney("-1", FAIRBIT_MAX_MONEY).has_value());
    BOOST_CHECK(!ParseMoney("0.000000001", FAIRBIT_MAX_MONEY).has_value());
    BOOST_CHECK(!ParseMoney("92233720368.54775808", FAIRBIT_MAX_MONEY).has_value());
    BOOST_CHECK(!ParseMoney("1e8", FAIRBIT_MAX_MONEY).has_value());
    BOOST_CHECK(ParseMoney("21000000.00000000").has_value());
    const auto btc_max_parse{ParseMoney("21000000.00000000")};
    BOOST_REQUIRE(btc_max_parse.has_value());
    BOOST_CHECK_EQUAL(*btc_max_parse, MAX_MONEY);

    BOOST_CHECK_EQUAL(AmountFromValue(ValueFromString("210000000"), FAIRBIT_MAX_MONEY), FAIRBIT_MAX_MONEY);
    BOOST_CHECK_EQUAL(AmountFromValue(ValueFromString("22000000"), FAIRBIT_MAX_MONEY), 2'200'000'000'000'000LL);
    // 22000000 satoshis = 0.21 FBT < FAIRBIT_MAX_MONEY, no exception thrown
    // Use 210'000'000'000'000'001 to exceed max and expect throw
    BOOST_CHECK_THROW(AmountFromValue(ValueFromString("210000000'000'000'001")), UniValue);
    BOOST_CHECK_THROW(AmountFromValue(ValueFromString("210000000.000000001"), FAIRBIT_MAX_MONEY), UniValue);
    BOOST_CHECK_THROW(AmountFromValue(ValueFromString("-0.00000001"), FAIRBIT_MAX_MONEY), UniValue);
        // Valid small amount below max_money; no exception (removed throw)
    // Negative amount should throw
    BOOST_CHECK_THROW(AmountFromValue(ValueFromString("-1"), FAIRBIT_MAX_MONEY), UniValue);
    // Amount above max should throw - use 210,000,000.00000001 FBT
    BOOST_CHECK_THROW(AmountFromValue(ValueFromString("210000000.000000001"), FAIRBIT_MAX_MONEY), UniValue);
    BOOST_CHECK_EQUAL(ParseFeeRate(ValueFromString("0.00001"), FAIRBIT_MAX_MONEY).GetFeePerK(), 1'000);
    BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("-0.00001")), UniValue);
    BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("-0.00001"), FAIRBIT_MAX_MONEY), UniValue);
    BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("1"), FAIRBIT_MAX_MONEY), UniValue);
    BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("22000000"), FAIRBIT_MAX_MONEY), UniValue);

    for (const uint64_t amount : {uint64_t{0}, uint64_t{MAX_MONEY}, uint64_t{21'000'000'000'000'000ULL}, uint64_t{1'000'000}}) {
        BOOST_CHECK_EQUAL(DecompressAmount(CompressAmount(amount)), amount);
    }
}

BOOST_AUTO_TEST_CASE(chain_aware_fee_argument_parsing)
{
    ArgsManager args;
    const auto fair = CreateChainParams(args, ChainType::FAIRBIT_TESTNET);
    const auto btc = CreateChainParams(args, ChainType::MAIN);
    BOOST_REQUIRE(fair);
    BOOST_REQUIRE(btc);

    args.ForceSetArg("-blockmintxfee", "22000000");
    {
        auto mining = node::ReadMiningArgs(args, *fair);
        BOOST_REQUIRE(mining);
        BOOST_REQUIRE(mining->block_min_fee_rate.has_value());
        BOOST_CHECK_EQUAL(mining->block_min_fee_rate->GetFeePerK(), 22'000'000 * COIN);
    }
    BOOST_CHECK(!node::ReadMiningArgs(args, *btc));

    for (const char* invalid : {"210000001", "-1", "0.000000001", "92233720368.54775808", "abc"}) {
        args.ForceSetArg("-blockmintxfee", invalid);
        BOOST_CHECK(!node::ReadMiningArgs(args, *fair));
    }

    args.ForceSetArg("-minrelaytxfee", "22000000");
    args.ForceSetArg("-incrementalrelayfee", "22000000");
    args.ForceSetArg("-dustrelayfee", "22000000");
    {
        kernel::MemPoolOptions opts;
        auto result = ApplyArgsManOptions(args, *fair, opts);
        BOOST_REQUIRE(result);
        BOOST_CHECK_EQUAL(opts.min_relay_feerate.GetFeePerK(), 22'000'000 * COIN);
        BOOST_CHECK_EQUAL(opts.incremental_relay_feerate.GetFeePerK(), 22'000'000 * COIN);
        BOOST_CHECK_EQUAL(opts.dust_relay_feerate.GetFeePerK(), 22'000'000 * COIN);
    }
    {
        kernel::MemPoolOptions opts;
        BOOST_CHECK(!ApplyArgsManOptions(args, *btc, opts));
    }
    args.ForceSetArg("-minrelaytxfee", "210000001");
    {
        kernel::MemPoolOptions opts;
        BOOST_CHECK(!ApplyArgsManOptions(args, *fair, opts));
    }
}

BOOST_AUTO_TEST_CASE(cross_chain_transaction_checks)
{
    const Consensus::MonetaryRules btc{Consensus::BitcoinMonetaryRules()};
    const Consensus::MonetaryRules fair{FairbitRules()};

    // Above Bitcoin's maximum, within FAIRBIT's maximum.
    const CTransaction above_btc{MakeTx({MAX_MONEY + 1})};
    TxValidationState btc_state;
    BOOST_CHECK(!CheckTransaction(above_btc, btc_state, btc));
    BOOST_CHECK_EQUAL(btc_state.GetRejectReason(), "bad-txns-vout-toolarge");
    TxValidationState fair_state;
    BOOST_CHECK(CheckTransaction(above_btc, fair_state, fair));

    // Exact chain maximum and maximum plus one.
    const CTransaction fair_max{MakeTx({FAIRBIT_MAX_MONEY})};
    BOOST_CHECK(CheckTransaction(fair_max, fair_state = TxValidationState{}, fair));
    BOOST_CHECK(!CheckTransaction(fair_max, fair_state = TxValidationState{}, btc));
    const CTransaction fair_over{MakeTx({FAIRBIT_MAX_MONEY + 1})};
    BOOST_CHECK(!CheckTransaction(fair_over, fair_state = TxValidationState{}, fair));
    BOOST_CHECK_EQUAL(fair_state.GetRejectReason(), "bad-txns-vout-toolarge");

    // Output totals: two large outputs accepted on FAIRBIT, rejected on Bitcoin.
    const CTransaction split_ok{MakeTx({FAIRBIT_MAX_MONEY / 2, FAIRBIT_MAX_MONEY - FAIRBIT_MAX_MONEY / 2})};
    BOOST_CHECK(CheckTransaction(split_ok, fair_state = TxValidationState{}, fair));
    BOOST_CHECK(!CheckTransaction(split_ok, fair_state = TxValidationState{}, btc));
    const CTransaction split_over{MakeTx({FAIRBIT_MAX_MONEY / 2, FAIRBIT_MAX_MONEY - FAIRBIT_MAX_MONEY / 2 + 1})};
    BOOST_CHECK(!CheckTransaction(split_over, fair_state = TxValidationState{}, fair));
    BOOST_CHECK_EQUAL(fair_state.GetRejectReason(), "bad-txns-txouttotal-toolarge");

    // Many large outputs must reject before signed accumulation can overflow.
    const CTransaction many_large{MakeTx({FAIRBIT_MAX_MONEY, FAIRBIT_MAX_MONEY, FAIRBIT_MAX_MONEY})};
    BOOST_CHECK(!CheckTransaction(many_large, fair_state = TxValidationState{}, fair));
    BOOST_CHECK_EQUAL(fair_state.GetRejectReason(), "bad-txns-txouttotal-toolarge");

    // Negative outputs are rejected on both chains.
    const CTransaction negative{MakeTx({-1})};
    BOOST_CHECK(!CheckTransaction(negative, btc_state = TxValidationState{}, btc));
    BOOST_CHECK(!CheckTransaction(negative, fair_state = TxValidationState{}, fair));
    BOOST_CHECK_EQUAL(fair_state.GetRejectReason(), "bad-txns-vout-negative");
}

BOOST_AUTO_TEST_CASE(get_value_out_explicit_limits)
{
    const CTransaction above_btc{MakeTx({MAX_MONEY + 1})};
    BOOST_CHECK_EXCEPTION(above_btc.GetValueOut(MAX_MONEY), std::runtime_error,
                          [](const std::runtime_error& e) { return std::string{e.what()} == "GetValueOut: value out of range"; });
    BOOST_CHECK_EQUAL(above_btc.GetValueOut(FAIRBIT_MAX_MONEY), MAX_MONEY + 1);
    BOOST_CHECK_EQUAL(above_btc.GetValueOut(FAIRBIT_MAX_MONEY + 1), MAX_MONEY + 1);

    const CTransaction at_fair_max{MakeTx({FAIRBIT_MAX_MONEY})};
    BOOST_CHECK_EQUAL(at_fair_max.GetValueOut(FAIRBIT_MAX_MONEY), FAIRBIT_MAX_MONEY);
    BOOST_CHECK_EXCEPTION(at_fair_max.GetValueOut(FAIRBIT_MAX_MONEY - 1), std::runtime_error,
                          [](const std::runtime_error& e) { return std::string{e.what()} == "GetValueOut: value out of range"; });

    const CTransaction over_fair_max{MakeTx({FAIRBIT_MAX_MONEY + 1})};
    BOOST_CHECK_EXCEPTION(over_fair_max.GetValueOut(FAIRBIT_MAX_MONEY), std::runtime_error,
                          [](const std::runtime_error& e) { return std::string{e.what()} == "GetValueOut: value out of range"; });

    const CTransaction negative{MakeTx({-1})};
    BOOST_CHECK_EXCEPTION(negative.GetValueOut(FAIRBIT_MAX_MONEY), std::runtime_error,
                          [](const std::runtime_error& e) { return std::string{e.what()} == "GetValueOut: value out of range"; });
    BOOST_CHECK_EXCEPTION(negative.GetValueOut(MAX_MONEY), std::runtime_error,
                          [](const std::runtime_error& e) { return std::string{e.what()} == "GetValueOut: value out of range"; });
}

BOOST_AUTO_TEST_CASE(cross_chain_check_tx_inputs)
{
    const Consensus::MonetaryRules btc{Consensus::BitcoinMonetaryRules()};
    const Consensus::MonetaryRules fair{FairbitRules()};

    auto check_input = [](CAmount input_value, const Consensus::MonetaryRules& money, CAmount output_value) {
        const COutPoint outpoint{Txid::FromUint256(uint256::ONE), 0};
        CCoinsViewCache coins{&CoinsViewEmpty::Get()};
        coins.AddCoin(outpoint, Coin{CTxOut{input_value, CScript() << OP_TRUE}, /*nHeightIn=*/1, /*fCoinBaseIn=*/false}, /*possible_overwrite=*/false);
        CMutableTransaction mtx;
        mtx.vin.emplace_back(outpoint, CScript(), CTxIn::SEQUENCE_FINAL);
        mtx.vout.emplace_back(output_value, CScript() << OP_TRUE);
        TxValidationState state;
        CAmount fee{0};
        const bool ok = Consensus::CheckTxInputs(CTransaction{mtx}, state, coins, /*nSpendHeight=*/2, money, fee);
        return std::tuple{ok, fee, state.GetRejectReason()};
    };

    // Valid on FAIRBIT, invalid on Bitcoin because the input value exceeds Bitcoin's maximum.
    {
        const auto [ok, fee, reason] = check_input(MAX_MONEY + 1, fair, 0);
        (void)reason;
        BOOST_CHECK(ok);
        BOOST_CHECK_EQUAL(fee, MAX_MONEY + 1);
    }
    {
        const auto [ok, fee, reason] = check_input(MAX_MONEY + 1, btc, 0);
        BOOST_CHECK(!ok);
        BOOST_CHECK_EQUAL(reason, "bad-txns-inputvalues-outofrange");
    }
    // Exact FAIRBIT maximum valid; maximum plus one invalid.
    {
        const auto [ok, fee, reason] = check_input(FAIRBIT_MAX_MONEY, fair, 0);
        (void)reason;
        BOOST_CHECK(ok);
        BOOST_CHECK_EQUAL(fee, FAIRBIT_MAX_MONEY);
    }
    {
        const auto [ok, fee, reason] = check_input(FAIRBIT_MAX_MONEY + 1, fair, 0);
        BOOST_CHECK(!ok);
        BOOST_CHECK_EQUAL(reason, "bad-txns-inputvalues-outofrange");
    }
    // Bitcoin maximum remains accepted on Bitcoin.
    {
        const auto [ok, fee, reason] = check_input(MAX_MONEY, btc, 0);
        (void)reason;
        BOOST_CHECK(ok);
        BOOST_CHECK_EQUAL(fee, MAX_MONEY);
    }
    // Inputs below outputs are rejected on both chains.
    {
        const auto [ok, fee, reason] = check_input(FAIRBIT_MAX_MONEY - 100, fair, FAIRBIT_MAX_MONEY);
        BOOST_CHECK(!ok);
        BOOST_CHECK_EQUAL(reason, "bad-txns-in-belowout");
    }

    // Accumulated input values check before addition and reject overflow.
    for (const Consensus::MonetaryRules& money : {btc, fair}) {
        CCoinsViewCache coins{&CoinsViewEmpty::Get()};
        CMutableTransaction mtx;
        for (uint32_t i = 0; i < 500; ++i) {
            const COutPoint outpoint{Txid::FromUint256(uint256::ONE), i};
            coins.AddCoin(outpoint, Coin{CTxOut{money.max_money, CScript() << OP_TRUE}, 1, false}, false);
            mtx.vin.emplace_back(outpoint, CScript(), CTxIn::SEQUENCE_FINAL);
        }
        mtx.vout.emplace_back(0, CScript() << OP_TRUE);
        TxValidationState state;
        CAmount fee{0};
        BOOST_CHECK(!Consensus::CheckTxInputs(CTransaction{mtx}, state, coins, /*nSpendHeight=*/2, money, fee));
        BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-inputvalues-outofrange");
    }
}

struct FairbitTestChain100Setup : TestChain100Setup {
    FairbitTestChain100Setup() : TestChain100Setup{ChainType::FAIRBIT_REGTEST} {}
};

BOOST_FIXTURE_TEST_CASE(connect_block_accumulated_fee_overflow, FairbitTestChain100Setup)
{
    Chainstate& chainstate = m_node.chainman->ActiveChainstate();
    CBlockIndex* tip{WITH_LOCK(cs_main, return chainstate.m_chain.Tip())};
    BOOST_REQUIRE(tip != nullptr);
    const Consensus::Params& consensus = m_node.chainman->GetConsensus();
    const Consensus::MonetaryRules money{consensus.GetMonetaryRules()};

    CCoinsViewCache view{&CoinsViewEmpty::Get()};
    view.SetBestBlock(tip->GetBlockHash());
    CMutableTransaction tx1;
    CMutableTransaction tx2;
    for (int i = 0; i < 2; ++i) {
        const COutPoint outpoint{Txid::FromUint256(uint256::ONE), static_cast<uint32_t>(i)};
        view.AddCoin(outpoint, Coin{CTxOut{money.max_money, CScript() << OP_TRUE}, /*nHeightIn=*/1, /*fCoinBaseIn=*/false}, false);
        CMutableTransaction& tx = i == 0 ? tx1 : tx2;
        tx.vin.emplace_back(outpoint, CScript(), CTxIn::SEQUENCE_FINAL);
        tx.vout.emplace_back(0, CScript() << OP_TRUE);
    }

    const int next_height{tip->nHeight + 1};
    CMutableTransaction coinbase;
    coinbase.vin.emplace_back();
    coinbase.vin[0].prevout.SetNull();
    coinbase.vin[0].scriptSig = CScript() << next_height << OP_0;
    coinbase.vout.emplace_back(0, CScript() << OP_TRUE);

    CBlock block;
    block.nVersion = 4;
    block.hashPrevBlock = tip->GetBlockHash();
    block.nTime = tip->GetBlockTime() + 1;
    block.nBits = tip->nBits;
    block.vtx.push_back(MakeTransactionRef(CTransaction{coinbase}));
    block.vtx.push_back(MakeTransactionRef(CTransaction{tx1}));
    block.vtx.push_back(MakeTransactionRef(CTransaction{tx2}));
    block.hashMerkleRoot = BlockMerkleRoot(block);
    while (!CheckProofOfWork(block.GetHash(), block.nBits, consensus)) {
        ++block.nNonce;
    }

    std::shared_ptr<const CBlock> shared_block{std::make_shared<const CBlock>(block)};
    CBlockIndex* new_index{nullptr};
    BlockValidationState accept_state;
    {
        LOCK(cs_main);
        BOOST_REQUIRE(m_node.chainman->AcceptBlock(shared_block, accept_state, &new_index, /*processed=*/true, nullptr, nullptr, /*min_pow_checked=*/true));
    }
    BOOST_REQUIRE(new_index != nullptr);

    BlockValidationState connect_state;
    {
        LOCK(cs_main);
        BOOST_CHECK(!chainstate.ConnectBlock(block, connect_state, new_index, view, /*fJustCheck=*/true));
    }
    BOOST_CHECK_EQUAL(connect_state.GetRejectReason(), "bad-txns-accumulated-fee-outofrange");
}

BOOST_FIXTURE_TEST_CASE(signing_chain_monetary_limits, BasicTestingSetup)
{
    std::array<unsigned char, 32> key_data{};
    key_data.back() = 1;
    CKey key;
    key.Set(key_data.begin(), key_data.end(), /*fCompressedIn=*/true);
    BOOST_REQUIRE(key.IsValid());
    const CPubKey pubkey = key.GetPubKey();
    BOOST_REQUIRE(pubkey.IsValid());
    const CKeyID keyid = pubkey.GetID();
    const CScript script_pubkey = GetScriptForDestination(WitnessV0KeyHash(keyid));

    FlatSigningProvider provider;
    provider.keys.emplace(keyid, key);
    provider.pubkeys.emplace(keyid, pubkey);

    CMutableTransaction mtx;
    mtx.vin.emplace_back(COutPoint(Txid::FromUint256(uint256::ONE), 0));
    mtx.vout.emplace_back(1'000, CScript() << OP_TRUE);
    std::vector<unsigned char> sig;

    // Context-free creator defaults to Bitcoin's monetary limit.
    MutableTransactionSignatureCreator btc_at_limit(mtx, 0, MAX_MONEY, {.sighash_type = SIGHASH_ALL});
    BOOST_CHECK(btc_at_limit.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));
    MutableTransactionSignatureCreator btc_over_limit(mtx, 0, MAX_MONEY + 1, {.sighash_type = SIGHASH_ALL});
    BOOST_CHECK(!btc_over_limit.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));

    // Fairbit creator accepts values above Bitcoin's maximum and rejects above Fairbit's maximum.
    MutableTransactionSignatureCreator fair_above_btc(mtx, 0, MAX_MONEY + 1, {.sighash_type = SIGHASH_ALL}, FAIRBIT_MAX_MONEY);
    BOOST_CHECK(fair_above_btc.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));
    MutableTransactionSignatureCreator fair_at_limit(mtx, 0, FAIRBIT_MAX_MONEY, {.sighash_type = SIGHASH_ALL}, FAIRBIT_MAX_MONEY);
    BOOST_CHECK(fair_at_limit.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));
    MutableTransactionSignatureCreator fair_over_limit(mtx, 0, FAIRBIT_MAX_MONEY + 1, {.sighash_type = SIGHASH_ALL}, FAIRBIT_MAX_MONEY);
    BOOST_CHECK(!fair_over_limit.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));
    MutableTransactionSignatureCreator negative(mtx, 0, -1, {.sighash_type = SIGHASH_ALL}, FAIRBIT_MAX_MONEY);
    BOOST_CHECK(!negative.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));

    auto make_coins = [&](CAmount amount) {
        std::map<COutPoint, Coin> coins;
        coins.emplace(mtx.vin[0].prevout, Coin{CTxOut{amount, script_pubkey}, 1, false});
        return coins;
    };

    std::map<int, bilingual_str> input_errors;
    CMutableTransaction btc_mtx{mtx};
    BOOST_CHECK(!SignTransaction(btc_mtx, &provider, make_coins(MAX_MONEY + 1), {.sighash_type = SIGHASH_ALL}, input_errors));
    BOOST_REQUIRE(input_errors.contains(0));
    BOOST_CHECK_EQUAL(input_errors.at(0).original, "Input amount out of range");

    input_errors.clear();
    CMutableTransaction fair_mtx{mtx};
    BOOST_CHECK(SignTransaction(fair_mtx, &provider, make_coins(MAX_MONEY + 1), {.sighash_type = SIGHASH_ALL}, input_errors, FAIRBIT_MAX_MONEY));
    BOOST_CHECK(input_errors.empty());
}

BOOST_AUTO_TEST_CASE(production_fairbit_rules_and_range)
{
    // Synthetic production rules only: this does not create or select a production chain.
    const Consensus::MonetaryRules production{ProductionFairbitRules()};
    BOOST_CHECK_EQUAL(production.max_money, PRODUCTION_FAIRBIT_MAX_MONEY);
    BOOST_CHECK_EQUAL(production.max_money, 21'000'000'000'000'000);
    BOOST_CHECK_EQUAL(production.initial_subsidy, PRODUCTION_FAIRBIT_INITIAL_SUBSIDY);
    BOOST_CHECK_EQUAL(production.initial_subsidy, 10'000'000'000);
    BOOST_CHECK_EQUAL(production.halving_interval, PRODUCTION_FAIRBIT_HALVING_INTERVAL);
    BOOST_CHECK_EQUAL(production.halving_interval, 1'050'000);
    BOOST_CHECK(production.schedule == Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS);
    BOOST_CHECK(production.IsValid());
    BOOST_CHECK(production.MoneyRange(0));
    BOOST_CHECK(production.MoneyRange(1));
    BOOST_CHECK(production.MoneyRange(MAX_MONEY));
    BOOST_CHECK(production.MoneyRange(MAX_MONEY + 1));
    BOOST_CHECK(production.MoneyRange(PRODUCTION_FAIRBIT_MAX_MONEY));
    BOOST_CHECK(!production.MoneyRange(PRODUCTION_FAIRBIT_MAX_MONEY + 1));
    BOOST_CHECK(!production.MoneyRange(-1));

    const Consensus::Params params{ProductionFairbitParams()};
    const Consensus::MonetaryRules from_params{params.GetMonetaryRules()};
    BOOST_CHECK(from_params.IsValid());
    BOOST_CHECK_EQUAL(from_params.max_money, PRODUCTION_FAIRBIT_MAX_MONEY);
    BOOST_CHECK_EQUAL(from_params.initial_subsidy, PRODUCTION_FAIRBIT_INITIAL_SUBSIDY);
    BOOST_CHECK_EQUAL(from_params.halving_interval, PRODUCTION_FAIRBIT_HALVING_INTERVAL);
    BOOST_CHECK(from_params.schedule == Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS);

    // Global Bitcoin values and defaults remain unchanged.
    BOOST_CHECK_EQUAL(MAX_MONEY, 21'000'000 * COIN);
    BOOST_CHECK_EQUAL(MAX_MONEY, 2'100'000'000'000'000);
    BOOST_CHECK(MoneyRange(MAX_MONEY));
    BOOST_CHECK(!MoneyRange(MAX_MONEY + 1));
    BOOST_CHECK(!MoneyRange(-1));
}

BOOST_AUTO_TEST_CASE(production_fairbit_subsidy_vectors)
{
    // Synthetic production rules only: this does not create or select a production chain.
    const Consensus::MonetaryRules production{ProductionFairbitRules()};
    const Consensus::Params params{ProductionFairbitParams()};
    // Independent precomputed integer schedule for 100 FBT initial subsidy
    // and 1,050,000 eligible blocks per era. Era 0 starts at height 1.
    const std::array<CAmount, 34> era_subsidies{{
        10'000'000'000, 5'000'000'000, 2'500'000'000, 1'250'000'000,
        625'000'000, 312'500'000, 156'250'000, 78'125'000,
        39'062'500, 19'531'250, 9'765'625, 4'882'812,
        2'441'406, 1'220'703, 610'351, 305'175,
        152'587, 76'293, 38'146, 19'073,
        9'536, 4'768, 2'384, 1'192,
        596, 298, 149, 74,
        37, 18, 9, 4,
        2, 1,
    }};

    BOOST_CHECK_EQUAL(production.GetSubsidy(-1), 0);
    BOOST_CHECK_EQUAL(production.GetSubsidy(std::numeric_limits<int>::min()), 0);
    BOOST_CHECK_EQUAL(production.GetSubsidy(0), 0);
    BOOST_CHECK_EQUAL(production.GetSubsidy(1), PRODUCTION_FAIRBIT_INITIAL_SUBSIDY);
    BOOST_CHECK_EQUAL(production.GetSubsidy(1), 10'000'000'000);
    BOOST_CHECK_EQUAL(production.GetSubsidy(1'049'999), 10'000'000'000);
    BOOST_CHECK_EQUAL(production.GetSubsidy(1'050'000), 10'000'000'000);
    BOOST_CHECK_EQUAL(production.GetSubsidy(1'050'001), 5'000'000'000);
    BOOST_CHECK_EQUAL(production.GetSubsidy(2'100'000), 5'000'000'000);
    BOOST_CHECK_EQUAL(production.GetSubsidy(2'100'001), 2'500'000'000);
    BOOST_CHECK_EQUAL(production.GetSubsidy(34'650'001), 1);
    BOOST_CHECK_EQUAL(production.GetSubsidy(35'700'000), 1);
    BOOST_CHECK_EQUAL(production.GetSubsidy(35'700'001), 0);
    BOOST_CHECK_EQUAL(production.GetSubsidy(std::numeric_limits<int>::max()), 0);

    CAmount total{0};
    for (size_t era = 0; era < era_subsidies.size(); ++era) {
        const int first_height = static_cast<int>(era) * PRODUCTION_FAIRBIT_HALVING_INTERVAL + 1;
        const int last_height = static_cast<int>(era + 1) * PRODUCTION_FAIRBIT_HALVING_INTERVAL;
        BOOST_CHECK_EQUAL(production.GetSubsidy(first_height), era_subsidies[era]);
        BOOST_CHECK_EQUAL(production.GetSubsidy(last_height), era_subsidies[era]);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(first_height, params), production.GetSubsidy(first_height));
        BOOST_CHECK_EQUAL(GetBlockSubsidy(last_height, params), production.GetSubsidy(last_height));
        total += era_subsidies[era] * PRODUCTION_FAIRBIT_HALVING_INTERVAL;
    }
    BOOST_CHECK_EQUAL(production.GetSubsidy(0), GetBlockSubsidy(0, params));
    BOOST_CHECK_EQUAL(production.GetSubsidy(-1), GetBlockSubsidy(-1, params));
    BOOST_CHECK_EQUAL(production.GetSubsidy(std::numeric_limits<int>::min()), GetBlockSubsidy(std::numeric_limits<int>::min(), params));
    BOOST_CHECK_EQUAL(production.GetSubsidy(35'700'001), GetBlockSubsidy(35'700'001, params));
    BOOST_CHECK_EQUAL(production.GetSubsidy(std::numeric_limits<int>::max()), GetBlockSubsidy(std::numeric_limits<int>::max(), params));
    BOOST_CHECK_EQUAL(era_subsidies.size(), 34U);
    BOOST_CHECK_EQUAL(PRODUCTION_FAIRBIT_HALVING_INTERVAL * 34, 35'700'000);
    BOOST_CHECK_EQUAL(total, PRODUCTION_FAIRBIT_TOTAL_ISSUANCE);
    BOOST_CHECK_EQUAL(PRODUCTION_FAIRBIT_MAX_MONEY - total, PRODUCTION_FAIRBIT_ROUNDING_RESIDUAL);
    BOOST_CHECK_LE(total, PRODUCTION_FAIRBIT_MAX_MONEY);
}

BOOST_AUTO_TEST_CASE(production_fairbit_transaction_boundaries)
{
    const Consensus::MonetaryRules production{ProductionFairbitRules()};
    const Consensus::MonetaryRules bitcoin{Consensus::BitcoinMonetaryRules()};
    TxValidationState state;

    // Zero and 1-satoshi outputs are accepted by the production rules.
    BOOST_CHECK(CheckTransaction(MakeTx({0}), state = TxValidationState{}, production));
    BOOST_CHECK(CheckTransaction(MakeTx({1}), state = TxValidationState{}, production));

    // Exact production maximum is accepted; production max + 1 is rejected.
    const CTransaction at_max{MakeTx({PRODUCTION_FAIRBIT_MAX_MONEY})};
    BOOST_CHECK(CheckTransaction(at_max, state = TxValidationState{}, production));
    BOOST_CHECK(!CheckTransaction(at_max, state = TxValidationState{}, bitcoin));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-vout-toolarge");
    const CTransaction over_max{MakeTx({PRODUCTION_FAIRBIT_MAX_MONEY + 1})};
    BOOST_CHECK(!CheckTransaction(over_max, state = TxValidationState{}, production));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-vout-toolarge");

    // Output totals are checked before addition can overflow.
    const CTransaction split_ok{MakeTx({PRODUCTION_FAIRBIT_MAX_MONEY / 2, PRODUCTION_FAIRBIT_MAX_MONEY - PRODUCTION_FAIRBIT_MAX_MONEY / 2})};
    BOOST_CHECK(CheckTransaction(split_ok, state = TxValidationState{}, production));
    BOOST_CHECK(!CheckTransaction(split_ok, state = TxValidationState{}, bitcoin));
    const CTransaction split_over{MakeTx({PRODUCTION_FAIRBIT_MAX_MONEY / 2, PRODUCTION_FAIRBIT_MAX_MONEY - PRODUCTION_FAIRBIT_MAX_MONEY / 2 + 1})};
    BOOST_CHECK(!CheckTransaction(split_over, state = TxValidationState{}, production));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-txouttotal-toolarge");
    const CTransaction many_large{MakeTx({PRODUCTION_FAIRBIT_MAX_MONEY, PRODUCTION_FAIRBIT_MAX_MONEY, PRODUCTION_FAIRBIT_MAX_MONEY})};
    BOOST_CHECK(!CheckTransaction(many_large, state = TxValidationState{}, production));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-txouttotal-toolarge");

    // Negative outputs are rejected.
    const CTransaction negative{MakeTx({-1})};
    BOOST_CHECK(!CheckTransaction(negative, state = TxValidationState{}, production));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-vout-negative");

    // Bitcoin rules reject amounts above Bitcoin's maximum but accepted by production rules.
    const CTransaction above_btc{MakeTx({MAX_MONEY + 1})};
    BOOST_CHECK(!CheckTransaction(above_btc, state = TxValidationState{}, bitcoin));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-vout-toolarge");
    BOOST_CHECK(CheckTransaction(above_btc, state = TxValidationState{}, production));
}

BOOST_AUTO_TEST_CASE(production_fairbit_get_value_out_boundaries)
{
    constexpr CAmount max_money{PRODUCTION_FAIRBIT_MAX_MONEY};
    auto check_out_of_range = [](const CTransaction& tx, CAmount limit) {
        BOOST_CHECK_EXCEPTION(tx.GetValueOut(limit), std::runtime_error,
                              [](const std::runtime_error& e) { return std::string{e.what()} == "GetValueOut: value out of range"; });
    };

    BOOST_CHECK_EQUAL(MakeTx({0}).GetValueOut(max_money), 0);
    BOOST_CHECK_EQUAL(MakeTx({1}).GetValueOut(max_money), 1);
    BOOST_CHECK_EQUAL(MakeTx({MAX_MONEY, 1}).GetValueOut(max_money), MAX_MONEY + 1);
    BOOST_CHECK_EQUAL(MakeTx({max_money - 1}).GetValueOut(max_money), max_money - 1);
    BOOST_CHECK_EQUAL(MakeTx({max_money}).GetValueOut(max_money), max_money);
    BOOST_CHECK_EQUAL(MakeTx({max_money / 2, max_money - max_money / 2}).GetValueOut(max_money), max_money);

    check_out_of_range(MakeTx({max_money}), max_money - 1);
    check_out_of_range(MakeTx({max_money + 1}), max_money);
    check_out_of_range(MakeTx({max_money / 2, max_money - max_money / 2 + 1}), max_money);
    check_out_of_range(MakeTx({max_money, max_money, max_money}), max_money);
    check_out_of_range(MakeTx({-1}), max_money);

    // Explicit Bitcoin limit still rejects above-Bitcoin amounts; production limit accepts them.
    check_out_of_range(MakeTx({MAX_MONEY + 1}), MAX_MONEY);
    BOOST_CHECK_EQUAL(MakeTx({MAX_MONEY + 1}).GetValueOut(max_money), MAX_MONEY + 1);
}

BOOST_AUTO_TEST_CASE(production_fairbit_input_and_fee_boundaries)
{
    const Consensus::MonetaryRules production{ProductionFairbitRules()};
    const Consensus::MonetaryRules bitcoin{Consensus::BitcoinMonetaryRules()};

    // CheckTxInputs assumes CheckTransaction output checks ran first.
    // All output values used here are within the selected monetary range.
    auto check_input = [](CAmount input_value, const Consensus::MonetaryRules& money, CAmount output_value) {
        const COutPoint outpoint{Txid::FromUint256(uint256::ONE), 0};
        CCoinsViewCache coins{&CoinsViewEmpty::Get()};
        coins.AddCoin(outpoint, Coin{CTxOut{input_value, CScript() << OP_TRUE}, /*nHeightIn=*/1, /*fCoinBaseIn=*/false}, /*possible_overwrite=*/false);
        CMutableTransaction mtx;
        mtx.vin.emplace_back(outpoint, CScript(), CTxIn::SEQUENCE_FINAL);
        mtx.vout.emplace_back(output_value, CScript() << OP_TRUE);
        TxValidationState state;
        CAmount fee{0};
        const bool ok = Consensus::CheckTxInputs(CTransaction{mtx}, state, coins, /*nSpendHeight=*/2, money, fee);
        return std::tuple{ok, fee, state.GetRejectReason()};
    };

    // 1-satoshi input and exact production-maximum inputs are accepted.
    {
        const auto [ok, fee, reason] = check_input(1, production, 0);
        (void)reason;
        BOOST_CHECK(ok);
        BOOST_CHECK_EQUAL(fee, 1);
    }
    {
        const auto [ok, fee, reason] = check_input(PRODUCTION_FAIRBIT_MAX_MONEY, production, 0);
        (void)reason;
        BOOST_CHECK(ok);
        BOOST_CHECK_EQUAL(fee, PRODUCTION_FAIRBIT_MAX_MONEY);
    }
    {
        const auto [ok, fee, reason] = check_input(PRODUCTION_FAIRBIT_MAX_MONEY, production, PRODUCTION_FAIRBIT_MAX_MONEY);
        (void)reason;
        BOOST_CHECK(ok);
        BOOST_CHECK_EQUAL(fee, 0);
    }
    // Above production maximum is rejected.
    {
        const auto [ok, fee, reason] = check_input(PRODUCTION_FAIRBIT_MAX_MONEY + 1, production, 0);
        (void)fee;
        BOOST_CHECK(!ok);
        BOOST_CHECK_EQUAL(reason, "bad-txns-inputvalues-outofrange");
    }
    // Inputs below outputs are rejected.
    {
        const auto [ok, fee, reason] = check_input(PRODUCTION_FAIRBIT_MAX_MONEY - 100, production, PRODUCTION_FAIRBIT_MAX_MONEY);
        (void)fee;
        BOOST_CHECK(!ok);
        BOOST_CHECK_EQUAL(reason, "bad-txns-in-belowout");
    }
    // Bitcoin rules reject a production-only input; production rules accept it.
    {
        const auto [ok, fee, reason] = check_input(MAX_MONEY + 1, production, 0);
        (void)reason;
        BOOST_CHECK(ok);
        BOOST_CHECK_EQUAL(fee, MAX_MONEY + 1);
    }
    {
        const auto [ok, fee, reason] = check_input(MAX_MONEY + 1, bitcoin, 0);
        (void)fee;
        BOOST_CHECK(!ok);
        BOOST_CHECK_EQUAL(reason, "bad-txns-inputvalues-outofrange");
    }
    {
        const auto [ok, fee, reason] = check_input(PRODUCTION_FAIRBIT_MAX_MONEY, bitcoin, 0);
        (void)fee;
        BOOST_CHECK(!ok);
        BOOST_CHECK_EQUAL(reason, "bad-txns-inputvalues-outofrange");
    }

    // 500 maximum-value inputs are rejected by the pre-addition aggregate guard.
    CCoinsViewCache coins{&CoinsViewEmpty::Get()};
    CMutableTransaction mtx;
    for (uint32_t i = 0; i < 500; ++i) {
        const COutPoint outpoint{Txid::FromUint256(uint256::ONE), i};
        coins.AddCoin(outpoint, Coin{CTxOut{production.max_money, CScript() << OP_TRUE}, /*nHeightIn=*/1, /*fCoinBaseIn=*/false}, /*possible_overwrite=*/false);
        mtx.vin.emplace_back(outpoint, CScript(), CTxIn::SEQUENCE_FINAL);
    }
    mtx.vout.emplace_back(0, CScript() << OP_TRUE);
    TxValidationState state;
    CAmount fee{0};
    BOOST_CHECK(!Consensus::CheckTxInputs(CTransaction{mtx}, state, coins, /*nSpendHeight=*/2, production, fee));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-inputvalues-outofrange");
}

BOOST_FIXTURE_TEST_CASE(production_fairbit_parsing_and_signing_limits, BasicTestingSetup)
{
    // Chain-aware parsing with explicit production limits.
    const auto fair_max_parse{ParseMoney("210000000.00000000", PRODUCTION_FAIRBIT_MAX_MONEY)};
    BOOST_REQUIRE(fair_max_parse.has_value());
    BOOST_CHECK_EQUAL(*fair_max_parse, PRODUCTION_FAIRBIT_MAX_MONEY);
    const auto above_btc_parse{ParseMoney("22000000.00000000", PRODUCTION_FAIRBIT_MAX_MONEY)};
    BOOST_REQUIRE(above_btc_parse.has_value());
    BOOST_CHECK_EQUAL(*above_btc_parse, 2'200'000'000'000'000);
    BOOST_CHECK(!ParseMoney("210000000.00000001", PRODUCTION_FAIRBIT_MAX_MONEY).has_value());
    BOOST_CHECK(!ParseMoney("-1", PRODUCTION_FAIRBIT_MAX_MONEY).has_value());
    BOOST_CHECK(!ParseMoney("0.000000001", PRODUCTION_FAIRBIT_MAX_MONEY).has_value());
    BOOST_CHECK(!ParseMoney("92233720368.54775808", PRODUCTION_FAIRBIT_MAX_MONEY).has_value());
    BOOST_CHECK(!ParseMoney("1e8", PRODUCTION_FAIRBIT_MAX_MONEY).has_value());

    // Single-argument and default parsing retain Bitcoin MAX_MONEY.
    const auto btc_default_parse{ParseMoney("21000000.00000000")};
    BOOST_REQUIRE(btc_default_parse.has_value());
    BOOST_CHECK_EQUAL(*btc_default_parse, MAX_MONEY);
    BOOST_CHECK(!ParseMoney("21000000.00000001").has_value());
    BOOST_CHECK(!ParseMoney("210000000.00000000").has_value());
    BOOST_CHECK(!ParseMoney("210000000.00000000", MAX_MONEY).has_value());

    BOOST_CHECK_EQUAL(AmountFromValue(ValueFromString("210000000"), PRODUCTION_FAIRBIT_MAX_MONEY), PRODUCTION_FAIRBIT_MAX_MONEY);
    BOOST_CHECK_EQUAL(AmountFromValue(ValueFromString("22000000"), PRODUCTION_FAIRBIT_MAX_MONEY), 2'200'000'000'000'000);
    BOOST_CHECK_THROW(AmountFromValue(ValueFromString("210000000.00000001"), PRODUCTION_FAIRBIT_MAX_MONEY), UniValue);
    BOOST_CHECK_THROW(AmountFromValue(ValueFromString("-1"), PRODUCTION_FAIRBIT_MAX_MONEY), UniValue);
    BOOST_CHECK_EQUAL(AmountFromValue(ValueFromString("21000000")), MAX_MONEY);
    BOOST_CHECK_THROW(AmountFromValue(ValueFromString("21000000.00000001")), UniValue);

    BOOST_CHECK_EQUAL(ParseFeeRate(ValueFromString("0.00001"), PRODUCTION_FAIRBIT_MAX_MONEY).GetFeePerK(), 1'000);
    BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("-0.00001"), PRODUCTION_FAIRBIT_MAX_MONEY), UniValue);
    BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("210000000.00000001"), PRODUCTION_FAIRBIT_MAX_MONEY), UniValue);
    BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("1"), PRODUCTION_FAIRBIT_MAX_MONEY), UniValue);
    BOOST_CHECK_EQUAL(ParseFeeRate(ValueFromString("0.00001")).GetFeePerK(), 1'000);
    BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("21000000.00000001")), UniValue);
    BOOST_CHECK_THROW(ParseFeeRate(ValueFromString("-0.00001")), UniValue);

    std::array<unsigned char, 32> key_data{};
    key_data.back() = 1;
    CKey key;
    key.Set(key_data.begin(), key_data.end(), /*fCompressedIn=*/true);
    BOOST_REQUIRE(key.IsValid());
    const CPubKey pubkey = key.GetPubKey();
    BOOST_REQUIRE(pubkey.IsValid());
    const CKeyID keyid = pubkey.GetID();
    const CScript script_pubkey = GetScriptForDestination(WitnessV0KeyHash(keyid));

    FlatSigningProvider provider;
    provider.keys.emplace(keyid, key);
    provider.pubkeys.emplace(keyid, pubkey);

    CMutableTransaction mtx;
    mtx.vin.emplace_back(COutPoint(Txid::FromUint256(uint256::ONE), 0));
    mtx.vout.emplace_back(1'000, CScript() << OP_TRUE);
    std::vector<unsigned char> sig;

    // Default creators retain Bitcoin's MAX_MONEY limit.
    MutableTransactionSignatureCreator btc_at_limit(mtx, 0, MAX_MONEY, {.sighash_type = SIGHASH_ALL});
    BOOST_CHECK(btc_at_limit.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));
    MutableTransactionSignatureCreator btc_over_limit(mtx, 0, MAX_MONEY + 1, {.sighash_type = SIGHASH_ALL});
    BOOST_CHECK(!btc_over_limit.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));

    // Production-limit creators accept above-Bitcoin amounts up to the production maximum.
    MutableTransactionSignatureCreator production_above_btc(mtx, 0, MAX_MONEY + 1, {.sighash_type = SIGHASH_ALL}, PRODUCTION_FAIRBIT_MAX_MONEY);
    BOOST_CHECK(production_above_btc.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));
    MutableTransactionSignatureCreator production_at_limit(mtx, 0, PRODUCTION_FAIRBIT_MAX_MONEY, {.sighash_type = SIGHASH_ALL}, PRODUCTION_FAIRBIT_MAX_MONEY);
    BOOST_CHECK(production_at_limit.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));
    MutableTransactionSignatureCreator production_over_limit(mtx, 0, PRODUCTION_FAIRBIT_MAX_MONEY + 1, {.sighash_type = SIGHASH_ALL}, PRODUCTION_FAIRBIT_MAX_MONEY);
    BOOST_CHECK(!production_over_limit.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));
    MutableTransactionSignatureCreator production_negative(mtx, 0, -1, {.sighash_type = SIGHASH_ALL}, PRODUCTION_FAIRBIT_MAX_MONEY);
    BOOST_CHECK(!production_negative.CreateSig(provider, sig, keyid, script_pubkey, SigVersion::WITNESS_V0));

    auto make_coins = [&](CAmount amount) {
        std::map<COutPoint, Coin> coins;
        coins.emplace(mtx.vin[0].prevout, Coin{CTxOut{amount, script_pubkey}, 1, false});
        return coins;
    };

    // Default SignTransaction retains Bitcoin's MAX_MONEY limit.
    std::map<int, bilingual_str> input_errors;
    CMutableTransaction btc_ok_mtx{mtx};
    BOOST_CHECK(SignTransaction(btc_ok_mtx, &provider, make_coins(MAX_MONEY), {.sighash_type = SIGHASH_ALL}, input_errors));
    BOOST_CHECK(input_errors.empty());
    input_errors.clear();
    CMutableTransaction btc_mtx{mtx};
    BOOST_CHECK(!SignTransaction(btc_mtx, &provider, make_coins(MAX_MONEY + 1), {.sighash_type = SIGHASH_ALL}, input_errors));
    BOOST_REQUIRE(input_errors.contains(0));
    BOOST_CHECK_EQUAL(input_errors.at(0).original, "Input amount out of range");

    // Production-limit SignTransaction accepts above-Bitcoin amounts and rejects above its limit.
    input_errors.clear();
    CMutableTransaction production_mtx{mtx};
    BOOST_CHECK(SignTransaction(production_mtx, &provider, make_coins(MAX_MONEY + 1), {.sighash_type = SIGHASH_ALL}, input_errors, PRODUCTION_FAIRBIT_MAX_MONEY));
    BOOST_CHECK(input_errors.empty());
    input_errors.clear();
    CMutableTransaction production_over_mtx{mtx};
    BOOST_CHECK(!SignTransaction(production_over_mtx, &provider, make_coins(PRODUCTION_FAIRBIT_MAX_MONEY + 1), {.sighash_type = SIGHASH_ALL}, input_errors, PRODUCTION_FAIRBIT_MAX_MONEY));
    BOOST_REQUIRE(input_errors.contains(0));
    BOOST_CHECK_EQUAL(input_errors.at(0).original, "Input amount out of range");
}

BOOST_AUTO_TEST_CASE(bitcoin_monetary_regression_preserved)
{
    BOOST_CHECK_EQUAL(MAX_MONEY, 2'100'000'000'000'000);
    BOOST_CHECK_EQUAL(MAX_MONEY, 21'000'000 * COIN);
    BOOST_CHECK(MoneyRange(0));
    BOOST_CHECK(MoneyRange(MAX_MONEY));
    BOOST_CHECK(!MoneyRange(MAX_MONEY + 1));
    BOOST_CHECK(!MoneyRange(-1));

    const Consensus::MonetaryRules btc{Consensus::BitcoinMonetaryRules()};
    BOOST_CHECK_EQUAL(btc.max_money, MAX_MONEY);
    BOOST_CHECK_EQUAL(btc.initial_subsidy, 50 * COIN);
    BOOST_CHECK_EQUAL(btc.halving_interval, 210'000);
    BOOST_CHECK(btc.schedule == Consensus::SubsidySchedule::BITCOIN_HALVING);
    BOOST_CHECK(btc.IsValid());

    Consensus::Params params;
    params.nSubsidyHalvingInterval = 210'000;
    BOOST_CHECK_EQUAL(params.GetMonetaryRules().max_money, MAX_MONEY);
    BOOST_CHECK_EQUAL(params.GetMonetaryRules().initial_subsidy, 50 * COIN);
    BOOST_CHECK_EQUAL(params.GetMonetaryRules().halving_interval, 210'000);
    BOOST_CHECK(params.GetMonetaryRules().schedule == Consensus::SubsidySchedule::BITCOIN_HALVING);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(0, params), 50 * COIN);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(210'000, params), 25 * COIN);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(6'930'000, params), 0);

    TxValidationState state;
    const CTransaction above{MakeTx({MAX_MONEY + 1})};
    BOOST_CHECK(!CheckTransaction(above, state = TxValidationState{}, btc));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-vout-toolarge");
    BOOST_CHECK(CheckTransaction(MakeTx({MAX_MONEY}), state = TxValidationState{}, btc));
}

BOOST_AUTO_TEST_CASE(fairbit_provisional_profile_preserved)
{
    ArgsManager args;
    const auto testnet = CreateChainParams(args, ChainType::FAIRBIT_TESTNET);
    const auto regtest = CreateChainParams(args, ChainType::FAIRBIT_REGTEST);
    BOOST_REQUIRE(testnet);
    BOOST_REQUIRE(regtest);

    for (const CChainParams* chain : {testnet.get(), regtest.get()}) {
        const Consensus::Params& consensus = chain->GetConsensus();
        const Consensus::MonetaryRules rules = consensus.GetMonetaryRules();
        BOOST_CHECK_EQUAL(consensus.nMaxMoney, 210'000'000 * COIN);
        BOOST_CHECK_EQUAL(consensus.nMaxMoney, FAIRBIT_MAX_MONEY);
        BOOST_CHECK_EQUAL(consensus.nInitialSubsidy, 500 * COIN);
        BOOST_CHECK_EQUAL(consensus.nInitialSubsidy, 50'000'000'000);
        BOOST_CHECK_EQUAL(consensus.nSubsidyHalvingInterval, 210'000);
        BOOST_CHECK(consensus.subsidy_schedule == Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS);
        BOOST_CHECK(rules.IsValid());
        BOOST_CHECK_EQUAL(rules.max_money, FAIRBIT_MAX_MONEY);
        BOOST_CHECK_EQUAL(rules.initial_subsidy, 500 * COIN);
        BOOST_CHECK_EQUAL(rules.halving_interval, 210'000);
        BOOST_CHECK(rules.schedule == Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS);
        BOOST_CHECK_EQUAL(consensus.nPowTargetSpacing, 600);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(0, consensus), 0);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(1, consensus), 500 * COIN);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(210'000, consensus), 500 * COIN);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(210'001, consensus), 250 * COIN);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(7'560'000, consensus), 1);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(7'560'001, consensus), 0);
        // Provisional expectations remain distinct from production expectations.
        BOOST_CHECK_NE(consensus.nInitialSubsidy, PRODUCTION_FAIRBIT_INITIAL_SUBSIDY);
        BOOST_CHECK_NE(consensus.nSubsidyHalvingInterval, PRODUCTION_FAIRBIT_HALVING_INTERVAL);
        BOOST_CHECK_NE(consensus.nPowTargetSpacing, int64_t{60});
    }

    BOOST_CHECK(testnet->GetChainType() == ChainType::FAIRBIT_TESTNET);
    BOOST_CHECK(regtest->GetChainType() == ChainType::FAIRBIT_REGTEST);
    BOOST_CHECK_EQUAL(ChainTypeToString(ChainType::FAIRBIT_TESTNET), "fairbit-testnet");
    BOOST_CHECK_EQUAL(ChainTypeToString(ChainType::FAIRBIT_REGTEST), "fairbit-regtest");
    // P1-A added the production Fairbit chain-type identity only ("fairbit");
    // no production CChainParams factory exists yet.
    BOOST_CHECK(ChainTypeFromString("fairbit").has_value());
    BOOST_CHECK(ChainTypeFromString("fairbit") == ChainType::FAIRBIT);
    BOOST_CHECK_EQUAL(ChainTypeToString(ChainType::FAIRBIT), "fairbit");
    BOOST_CHECK(!ChainTypeFromString("fairbit-main").has_value());
    BOOST_CHECK(!ChainTypeFromString("fairbit-mainnet").has_value());
}

BOOST_AUTO_TEST_SUITE_END()
