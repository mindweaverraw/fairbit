// Copyright (c) 2023-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <util/chaintype.h>

#include <util/check.h>

#include <optional>
#include <string>

std::string ChainTypeToString(ChainType chain)
{
    switch (chain) {
    case ChainType::MAIN:
        return "main";
    case ChainType::TESTNET:
        return "test";
    case ChainType::TESTNET4:
        return "testnet4";
    case ChainType::SIGNET:
        return "signet";
    case ChainType::REGTEST:
        return "regtest";
    case ChainType::FAIRBIT_TESTNET:
        return "fairbit-testnet";
    case ChainType::FAIRBIT_REGTEST:
        return "fairbit-regtest";
    case ChainType::FAIRBIT:
        return "fairbit";
    }
    assert(false);
}

std::optional<ChainType> ChainTypeFromString(std::string_view chain)
{
    if (chain == "main") {
        return ChainType::MAIN;
    } else if (chain == "test") {
        return ChainType::TESTNET;
    } else if (chain == "testnet4") {
        return ChainType::TESTNET4;
    } else if (chain == "signet") {
        return ChainType::SIGNET;
    } else if (chain == "regtest") {
        return ChainType::REGTEST;
    } else if (chain == "fairbit-testnet") {
        return ChainType::FAIRBIT_TESTNET;
    } else if (chain == "fairbit-regtest") {
        return ChainType::FAIRBIT_REGTEST;
    } else if (chain == "fairbit") {
        return ChainType::FAIRBIT;
    } else {
        return std::nullopt;
    }
}
