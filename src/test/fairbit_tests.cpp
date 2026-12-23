// Copyright (c) 2009-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <addresstype.h>
#include <chainparams.h>
#include <chainparamsbase.h>
#include <coins.h>
#include <common/args.h>
#include <consensus/amount.h>
#include <consensus/monetary.h>
#include <consensus/params.h>
#include <consensus/tx_check.h>
#include <consensus/tx_verify.h>
#include <consensus/validation.h>
#include <key.h>
#include <key_io.h>
#include <pow.h>
#include <primitives/transaction.h>
#include <script/script.h>
#include <test/util/setup_common.h>
#include <util/chaintype.h>
#include <validation.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <memory>
#include <set>
#include <string>
#include <variant>
#include <vector>

#include <boost/test/unit_test.hpp>

namespace {
constexpr CAmount FAIRBIT_MAX_MONEY{210'000'000 * COIN};
constexpr CAmount FAIRBIT_INITIAL_SUBSIDY{500 * COIN};
constexpr int FAIRBIT_HALVING_INTERVAL{210'000};

std::unique_ptr<const CChainParams> MakeParams(ChainType chain_type)
{
    ArgsManager args;
    return CreateChainParams(args, chain_type);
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

void CheckFairbitGenesis(const CChainParams& params, const uint256& expected_hash, const uint256& expected_merkle)
{
    const CBlock& genesis = params.GenesisBlock();
    const Consensus::Params& consensus = params.GetConsensus();

    BOOST_REQUIRE_EQUAL(genesis.vtx.size(), 1U);
    BOOST_CHECK(genesis.vtx[0]->IsCoinBase());
    BOOST_REQUIRE_EQUAL(genesis.vtx[0]->vout.size(), 1U);
    BOOST_CHECK_EQUAL(genesis.vtx[0]->vout[0].nValue, 0);
    BOOST_CHECK(genesis.vtx[0]->vout[0].scriptPubKey.IsUnspendable());
    BOOST_CHECK(genesis.hashMerkleRoot == expected_merkle);
    BOOST_CHECK(consensus.hashGenesisBlock == expected_hash);
    BOOST_CHECK(genesis.GetHash() == expected_hash);
    BOOST_CHECK(CheckProofOfWork(genesis.GetHash(), genesis.nBits, consensus));
    BOOST_CHECK(genesis.GetHash() != MakeParams(ChainType::MAIN)->GenesisBlock().GetHash());
}
} // namespace

BOOST_FIXTURE_TEST_SUITE(fairbit_tests, BasicTestingSetup)

BOOST_AUTO_TEST_CASE(fairbit_chain_selection_args)
{
    ArgsManager args;
    args.ForceSetArg("-chain", "fairbit-testnet");
    BOOST_CHECK(args.GetChainType() == ChainType::FAIRBIT_TESTNET);
    BOOST_CHECK_EQUAL(args.GetChainTypeString(), "fairbit-testnet");
    args.ForceSetArg("-chain", "fairbit-regtest");
    BOOST_CHECK(args.GetChainType() == ChainType::FAIRBIT_REGTEST);
    BOOST_CHECK_EQUAL(args.GetChainTypeString(), "fairbit-regtest");
    args.ForceSetArg("-chain", "fairbit");
    BOOST_CHECK(args.GetChainType() == ChainType::FAIRBIT);
    BOOST_CHECK_EQUAL(args.GetChainTypeString(), "fairbit");
    args.ForceSetArg("-chain", "fairbit-unknown");
    BOOST_CHECK_THROW(args.GetChainType(), std::runtime_error);

    SelectParams(ChainType::FAIRBIT_TESTNET);
    BOOST_CHECK(Params().GetChainType() == ChainType::FAIRBIT_TESTNET);
    BOOST_CHECK_EQUAL(BaseParams().DataDir(), "fairbit-testnet");
    SelectParams(ChainType::FAIRBIT_REGTEST);
    BOOST_CHECK(Params().GetChainType() == ChainType::FAIRBIT_REGTEST);
    BOOST_CHECK_EQUAL(BaseParams().DataDir(), "fairbit-regtest");
    SelectParams(ChainType::MAIN);
}

BOOST_AUTO_TEST_CASE(fairbit_network_identity)
{
    const auto testnet = MakeParams(ChainType::FAIRBIT_TESTNET);
    const auto regtest = MakeParams(ChainType::FAIRBIT_REGTEST);
    BOOST_REQUIRE(testnet && regtest);

    BOOST_CHECK(testnet->GetChainType() == ChainType::FAIRBIT_TESTNET);
    BOOST_CHECK(regtest->GetChainType() == ChainType::FAIRBIT_REGTEST);
    BOOST_CHECK_EQUAL(testnet->GetChainTypeString(), "fairbit-testnet");
    BOOST_CHECK_EQUAL(regtest->GetChainTypeString(), "fairbit-regtest");
    BOOST_CHECK_EQUAL(ChainTypeToString(ChainType::FAIRBIT_TESTNET), "fairbit-testnet");
    BOOST_CHECK_EQUAL(ChainTypeToString(ChainType::FAIRBIT_REGTEST), "fairbit-regtest");
    BOOST_CHECK(ChainTypeFromString("fairbit-testnet") == ChainType::FAIRBIT_TESTNET);
    BOOST_CHECK(ChainTypeFromString("fairbit-regtest") == ChainType::FAIRBIT_REGTEST);
    BOOST_CHECK(ChainTypeFromString("fairbit") == ChainType::FAIRBIT);
    BOOST_CHECK(!ChainTypeFromString("unknown").has_value());
    BOOST_CHECK_EQUAL(ChainTypeToString(ChainType::FAIRBIT), "fairbit");
    BOOST_CHECK_EQUAL(LIST_CHAIN_NAMES, "main, test, testnet4, signet, regtest, fairbit-testnet, fairbit-regtest, fairbit");

    // Independent provisional network identity values.
    const MessageStartChars test_magic{{0x46, 0x42, 0x54, 0x02}};
    const MessageStartChars reg_magic{{0x46, 0x42, 0x54, 0x03}};
    BOOST_CHECK(testnet->MessageStart() == test_magic);
    BOOST_CHECK(regtest->MessageStart() == reg_magic);
    BOOST_CHECK(GetNetworkForMagic(test_magic) == ChainType::FAIRBIT_TESTNET);
    BOOST_CHECK(GetNetworkForMagic(reg_magic) == ChainType::FAIRBIT_REGTEST);

    BOOST_CHECK_EQUAL(testnet->GetDefaultPort(), 19377);
    BOOST_CHECK_EQUAL(regtest->GetDefaultPort(), 19444);
    BOOST_CHECK(testnet->DNSSeeds().empty());
    BOOST_CHECK(testnet->FixedSeeds().empty());
    BOOST_CHECK(regtest->DNSSeeds().empty());
    BOOST_CHECK(regtest->FixedSeeds().empty());

    const auto test_base = CreateBaseChainParams(ChainType::FAIRBIT_TESTNET);
    const auto reg_base = CreateBaseChainParams(ChainType::FAIRBIT_REGTEST);
    BOOST_CHECK_EQUAL(test_base->DataDir(), "fairbit-testnet");
    BOOST_CHECK_EQUAL(reg_base->DataDir(), "fairbit-regtest");
    BOOST_CHECK_EQUAL(test_base->RPCPort(), 19376);
    BOOST_CHECK_EQUAL(reg_base->RPCPort(), 19443);

    // All configured networks use unique magic, ports and data directories.
    const std::array<ChainType, 7> all_chains{
        ChainType::MAIN, ChainType::TESTNET, ChainType::TESTNET4, ChainType::SIGNET, ChainType::REGTEST,
        ChainType::FAIRBIT_TESTNET, ChainType::FAIRBIT_REGTEST};
    std::set<std::string> magic_set;
    std::set<uint16_t> p2p_ports;
    std::set<uint16_t> rpc_ports;
    std::set<std::string> data_dirs;
    for (const ChainType chain : all_chains) {
        const auto params = MakeParams(chain);
        const auto base = CreateBaseChainParams(chain);
        const auto magic = params->MessageStart();
        magic_set.emplace(reinterpret_cast<const char*>(magic.data()), magic.size());
        p2p_ports.insert(params->GetDefaultPort());
        rpc_ports.insert(base->RPCPort());
        data_dirs.insert(base->DataDir());
    }
    BOOST_CHECK_EQUAL(magic_set.size(), all_chains.size());
    BOOST_CHECK_EQUAL(p2p_ports.size(), all_chains.size());
    BOOST_CHECK_EQUAL(rpc_ports.size(), all_chains.size());
    BOOST_CHECK_EQUAL(data_dirs.size(), all_chains.size());

    // Fairbit base58 prefixes and Bech32 HRPs do not collide with Bitcoin networks.
    const std::array<ChainType, 5> bitcoin_chains{
        ChainType::MAIN, ChainType::TESTNET, ChainType::TESTNET4, ChainType::SIGNET, ChainType::REGTEST};
    for (const ChainType fair_chain : {ChainType::FAIRBIT_TESTNET, ChainType::FAIRBIT_REGTEST}) {
        const auto fair = MakeParams(fair_chain);
        BOOST_CHECK_EQUAL(fair->Base58Prefix(CChainParams::PUBKEY_ADDRESS).size(), 1U);
        BOOST_CHECK_EQUAL(fair->Base58Prefix(CChainParams::SCRIPT_ADDRESS).size(), 1U);
        BOOST_CHECK_EQUAL(fair->Base58Prefix(CChainParams::SECRET_KEY).size(), 1U);
        BOOST_CHECK_EQUAL(fair->Base58Prefix(CChainParams::EXT_PUBLIC_KEY).size(), 4U);
        BOOST_CHECK_EQUAL(fair->Base58Prefix(CChainParams::EXT_SECRET_KEY).size(), 4U);
        BOOST_CHECK(!fair->Bech32HRP().empty());
        BOOST_CHECK(fair->Bech32HRP() == "tfbt" || fair->Bech32HRP() == "rfbt");
        for (const ChainType btc_chain : bitcoin_chains) {
            const auto btc = MakeParams(btc_chain);
            BOOST_CHECK(fair->Base58Prefix(CChainParams::PUBKEY_ADDRESS) != btc->Base58Prefix(CChainParams::PUBKEY_ADDRESS));
            BOOST_CHECK(fair->Base58Prefix(CChainParams::SCRIPT_ADDRESS) != btc->Base58Prefix(CChainParams::SCRIPT_ADDRESS));
            BOOST_CHECK(fair->Base58Prefix(CChainParams::SECRET_KEY) != btc->Base58Prefix(CChainParams::SECRET_KEY));
            BOOST_CHECK(fair->Base58Prefix(CChainParams::EXT_PUBLIC_KEY) != btc->Base58Prefix(CChainParams::EXT_PUBLIC_KEY));
            BOOST_CHECK(fair->Base58Prefix(CChainParams::EXT_SECRET_KEY) != btc->Base58Prefix(CChainParams::EXT_SECRET_KEY));
            BOOST_CHECK_NE(fair->Bech32HRP(), btc->Bech32HRP());
            BOOST_CHECK(fair->MessageStart() != btc->MessageStart());
            BOOST_CHECK_NE(fair->GetDefaultPort(), btc->GetDefaultPort());
        }
    }
    BOOST_CHECK_NE(testnet->Bech32HRP(), regtest->Bech32HRP());
    BOOST_CHECK(testnet->Base58Prefix(CChainParams::PUBKEY_ADDRESS) != regtest->Base58Prefix(CChainParams::PUBKEY_ADDRESS));

    // Provisional Fairbit genesis blocks are independently generated with zero reward.
    CheckFairbitGenesis(*testnet,
        uint256{"00000130f4f65445640202435c1544e48d76d804fcf426b30c43a5b3743ec383"},
        uint256{"f836d1031998d283142ac9c896a60ead516f7ca198a8ea1d1512a005d4074372"});
    CheckFairbitGenesis(*regtest,
        uint256{"249829b004df19e9e9c404b1afe8d6e8e62448536e6e41921553d11afce0c4ba"},
        uint256{"bf6b804baa36a285ebc0e1f00b9538ba17b27b98dd1d2817f14efd8d1f9fc609"});

    // Fairbit test-network difficulty and deployment settings.
    const Consensus::Params& test_consensus = testnet->GetConsensus();
    BOOST_CHECK_EQUAL(test_consensus.nPowTargetSpacing, 600);
    BOOST_CHECK_EQUAL(test_consensus.nPowTargetTimespan, 14 * 24 * 60 * 60);
    BOOST_CHECK_EQUAL(test_consensus.DifficultyAdjustmentInterval(), 2016);
    BOOST_CHECK(test_consensus.fPowAllowMinDifficultyBlocks);
    BOOST_CHECK(!test_consensus.fPowNoRetargeting);
    BOOST_CHECK(test_consensus.nMinimumChainWork.IsNull());
    BOOST_CHECK(test_consensus.defaultAssumeValid.IsNull());
    BOOST_CHECK_EQUAL(test_consensus.BIP34Height, 1);
    BOOST_CHECK_EQUAL(test_consensus.SegwitHeight, 1);
    BOOST_CHECK(testnet->GetAvailableSnapshotHeights().empty());

    const Consensus::Params& reg_consensus = regtest->GetConsensus();
    BOOST_CHECK_EQUAL(reg_consensus.nPowTargetSpacing, 600);
    BOOST_CHECK_EQUAL(reg_consensus.nPowTargetTimespan, 24 * 60 * 60);
    BOOST_CHECK_EQUAL(reg_consensus.DifficultyAdjustmentInterval(), 144);
    BOOST_CHECK(reg_consensus.fPowAllowMinDifficultyBlocks);
    BOOST_CHECK(reg_consensus.fPowNoRetargeting);
    BOOST_CHECK(reg_consensus.nMinimumChainWork.IsNull());
    BOOST_CHECK(reg_consensus.defaultAssumeValid.IsNull());
    BOOST_CHECK(regtest->DefaultConsistencyChecks());
    BOOST_CHECK(regtest->IsMockableChain());
    BOOST_CHECK(!testnet->DefaultConsistencyChecks());
    BOOST_CHECK(!testnet->IsMockableChain());

    // Bitcoin network identity and monetary parameters remain unchanged.
    const auto btc_main = MakeParams(ChainType::MAIN);
    const auto btc_test = MakeParams(ChainType::TESTNET);
    const auto btc_reg = MakeParams(ChainType::REGTEST);
    BOOST_CHECK_EQUAL(btc_main->GenesisBlock().GetHash().ToString(), "000000000019d6689c085ae165831e934ff763ae46a2a6c172b3f1b60a8ce26f");
    BOOST_CHECK_EQUAL(btc_test->GenesisBlock().GetHash().ToString(), "000000000933ea01ad0ee984209779baaec3ced90fa3f408719526f8d77f4943");
    BOOST_CHECK_EQUAL(btc_reg->GenesisBlock().GetHash().ToString(), "0f9188f13cb7b2c71f2a335e3a4fc328bf5beb436012afca590b1a11466e2206");
    BOOST_CHECK_EQUAL(btc_main->GetConsensus().nMaxMoney, MAX_MONEY);
    BOOST_CHECK_EQUAL(btc_main->GetConsensus().nInitialSubsidy, 50 * COIN);
    BOOST_CHECK_EQUAL(btc_main->GetConsensus().nSubsidyHalvingInterval, 210'000);
    BOOST_CHECK(btc_main->GetConsensus().subsidy_schedule == Consensus::SubsidySchedule::BITCOIN_HALVING);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(0, btc_main->GetConsensus()), 50 * COIN);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(210'000, btc_main->GetConsensus()), 25 * COIN);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(6'930'000, btc_main->GetConsensus()), 0);
}

BOOST_AUTO_TEST_CASE(fairbit_monetary_schedule_and_supply)
{
    const auto testnet = MakeParams(ChainType::FAIRBIT_TESTNET);
    const auto regtest = MakeParams(ChainType::FAIRBIT_REGTEST);
    for (const CChainParams* params : {testnet.get(), regtest.get()}) {
        const Consensus::Params& consensus = params->GetConsensus();
        const Consensus::MonetaryRules rules = consensus.GetMonetaryRules();
        BOOST_CHECK_EQUAL(consensus.nMaxMoney, FAIRBIT_MAX_MONEY);
        BOOST_CHECK_EQUAL(consensus.nMaxMoney, 21'000'000'000'000'000);
        BOOST_CHECK_EQUAL(consensus.nInitialSubsidy, FAIRBIT_INITIAL_SUBSIDY);
        BOOST_CHECK_EQUAL(consensus.nInitialSubsidy, 50'000'000'000);
        BOOST_CHECK_EQUAL(consensus.nSubsidyHalvingInterval, FAIRBIT_HALVING_INTERVAL);
        BOOST_CHECK(consensus.subsidy_schedule == Consensus::SubsidySchedule::FAIRBIT_ELIGIBLE_BLOCKS);
        BOOST_CHECK(rules.IsValid());
        BOOST_CHECK_EQUAL(GetBlockSubsidy(0, consensus), 0);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(1, consensus), FAIRBIT_INITIAL_SUBSIDY);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(-1, consensus), 0);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(std::numeric_limits<int>::max(), consensus), 0);
    }

    // Independent precomputed integer schedule values for 500 FBT initial
    // subsidy and 210,000 eligible blocks per era.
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
    const auto params = MakeParams(ChainType::FAIRBIT_TESTNET);
    const Consensus::Params& consensus = params->GetConsensus();
    int64_t total{0};
    for (size_t era = 0; era < era_subsidies.size(); ++era) {
        const int first_height = static_cast<int>(era) * FAIRBIT_HALVING_INTERVAL + 1;
        const int last_height = static_cast<int>(era + 1) * FAIRBIT_HALVING_INTERVAL;
        BOOST_CHECK_EQUAL(GetBlockSubsidy(first_height, consensus), era_subsidies[era]);
        BOOST_CHECK_EQUAL(GetBlockSubsidy(last_height, consensus), era_subsidies[era]);
        total += static_cast<int64_t>(era_subsidies[era]) * FAIRBIT_HALVING_INTERVAL;
    }
    BOOST_CHECK_EQUAL(GetBlockSubsidy(7'350'001, consensus), 1);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(7'560'000, consensus), 1);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(7'560'001, consensus), 0);
    BOOST_CHECK_EQUAL(GetBlockSubsidy(7'560'002, consensus), 0);
    BOOST_CHECK_EQUAL(total, int64_t{20'999'999'996'850'000});
    BOOST_CHECK_EQUAL(int64_t{FAIRBIT_MAX_MONEY} - total, int64_t{3'150'000});
    BOOST_CHECK_LE(total, FAIRBIT_MAX_MONEY);
}

BOOST_AUTO_TEST_CASE(fairbit_transaction_and_input_limits)
{
    const auto fair = MakeParams(ChainType::FAIRBIT_TESTNET);
    const auto btc = MakeParams(ChainType::MAIN);
    const Consensus::MonetaryRules fair_money = fair->GetConsensus().GetMonetaryRules();
    const Consensus::MonetaryRules btc_money = btc->GetConsensus().GetMonetaryRules();

    const CTransaction above_btc{MakeTx({MAX_MONEY + 1})};
    TxValidationState state;
    BOOST_CHECK(!CheckTransaction(above_btc, state, btc_money));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-vout-toolarge");
    BOOST_CHECK(CheckTransaction(above_btc, state = TxValidationState{}, fair_money));

    const CTransaction fair_max{MakeTx({FAIRBIT_MAX_MONEY})};
    BOOST_CHECK(CheckTransaction(fair_max, state = TxValidationState{}, fair_money));
    BOOST_CHECK(!CheckTransaction(fair_max, state = TxValidationState{}, btc_money));

    const CTransaction fair_over{MakeTx({FAIRBIT_MAX_MONEY + 1})};
    BOOST_CHECK(!CheckTransaction(fair_over, state = TxValidationState{}, fair_money));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-vout-toolarge");

    // Accumulated outputs over the chain maximum reject before addition.
    const CTransaction fair_split_over{MakeTx({FAIRBIT_MAX_MONEY, 1})};
    BOOST_CHECK(!CheckTransaction(fair_split_over, state = TxValidationState{}, fair_money));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-txouttotal-toolarge");

    // Accumulated inputs check before addition. Use many inputs so a naive
    // post-add check could overflow signed CAmount.
    CMutableTransaction mtx;
    CCoinsViewCache coins{&CoinsViewEmpty::Get()};
    for (uint32_t i = 0; i < 500; ++i) {
        const COutPoint outpoint{Txid::FromUint256(uint256::ONE), i};
        coins.AddCoin(outpoint, Coin{CTxOut{FAIRBIT_MAX_MONEY, CScript() << OP_TRUE}, /*nHeightIn=*/1, /*fCoinBaseIn=*/false}, /*possible_overwrite=*/false);
        mtx.vin.emplace_back(outpoint, CScript(), CTxIn::SEQUENCE_FINAL);
    }
    mtx.vout.emplace_back(0, CScript() << OP_TRUE);
    CAmount fee{0};
    BOOST_CHECK(!Consensus::CheckTxInputs(CTransaction{mtx}, state = TxValidationState{}, coins, /*nSpendHeight=*/2, fair_money, fee));
    BOOST_CHECK_EQUAL(state.GetRejectReason(), "bad-txns-inputvalues-outofrange");
}

BOOST_AUTO_TEST_CASE(fairbit_address_and_wif_separation)
{
    std::array<unsigned char, 32> key_data{};
    key_data.back() = 1;
    CKey key;
    key.Set(key_data.begin(), key_data.end(), /*fCompressedIn=*/true);
    BOOST_REQUIRE(key.IsValid());
    const CPubKey pubkey = key.GetPubKey();
    BOOST_REQUIRE(pubkey.IsValid());

    SelectParams(ChainType::MAIN);
    const std::string btc_p2pkh = EncodeDestination(PKHash(pubkey));
    const std::string btc_wif = EncodeSecret(key);

    SelectParams(ChainType::FAIRBIT_REGTEST);
    const PKHash pkh(pubkey);
    const std::string fair_p2pkh = EncodeDestination(pkh);
    const std::string fair_p2sh = EncodeDestination(ScriptHash(CScript() << OP_TRUE));
    const std::string fair_wif = EncodeSecret(key);
    const std::string fair_bech32 = EncodeDestination(WitnessV0KeyHash(pkh));
    BOOST_CHECK_NE(fair_p2pkh, btc_p2pkh);
    BOOST_CHECK_NE(fair_wif, btc_wif);
    BOOST_CHECK(std::holds_alternative<PKHash>(DecodeDestination(fair_p2pkh)));
    BOOST_CHECK(std::holds_alternative<ScriptHash>(DecodeDestination(fair_p2sh)));
    BOOST_CHECK(std::holds_alternative<WitnessV0KeyHash>(DecodeDestination(fair_bech32)));
    BOOST_CHECK_EQUAL(fair_bech32.substr(0, 5), "rfbt1");
    BOOST_CHECK(!IsValidDestination(DecodeDestination(btc_p2pkh)));
    BOOST_CHECK(!DecodeSecret(btc_wif).IsValid());
    const CKey decoded = DecodeSecret(fair_wif);
    BOOST_CHECK(decoded.IsValid());
    BOOST_CHECK(std::ranges::equal(decoded, key));

    SelectParams(ChainType::FAIRBIT_TESTNET);
    const std::string fair_test_p2pkh = EncodeDestination(pkh);
    const std::string fair_test_bech32 = EncodeDestination(WitnessV0KeyHash(pkh));
    BOOST_CHECK_NE(fair_test_p2pkh, fair_p2pkh);
    BOOST_CHECK_EQUAL(fair_test_bech32.substr(0, 5), "tfbt1");
    BOOST_CHECK(std::holds_alternative<PKHash>(DecodeDestination(fair_test_p2pkh)));
    BOOST_CHECK(std::holds_alternative<WitnessV0KeyHash>(DecodeDestination(fair_test_bech32)));

    SelectParams(ChainType::REGTEST);
    const std::string btc_regtest_p2pkh = EncodeDestination(pkh);
    const std::string btc_regtest_bech32 = EncodeDestination(WitnessV0KeyHash(pkh));
    BOOST_CHECK_NE(fair_p2pkh, btc_regtest_p2pkh);
    BOOST_CHECK_NE(fair_bech32, btc_regtest_bech32);
    BOOST_CHECK(std::holds_alternative<PKHash>(DecodeDestination(btc_regtest_p2pkh)));
    BOOST_CHECK(!std::holds_alternative<PKHash>(DecodeDestination(fair_p2pkh)));
    BOOST_CHECK(!std::holds_alternative<WitnessV0KeyHash>(DecodeDestination(fair_bech32)));
    BOOST_CHECK_EQUAL(btc_regtest_bech32.substr(0, 5), "bcrt1");
}

BOOST_AUTO_TEST_SUITE_END()
