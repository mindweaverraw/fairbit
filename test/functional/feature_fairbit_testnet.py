#!/usr/bin/env python3
# Copyright (c) 2009-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Test that the isolated Fairbit testnet starts and reports its own identity."""

from decimal import Decimal

from test_framework.address import ADDRESS_BCRT1_UNSPENDABLE
from test_framework.test_framework import BitcoinTestFramework
from test_framework.util import assert_equal

FAIRBIT_TESTNET_GENESIS = "00000130f4f65445640202435c1544e48d76d804fcf426b30c43a5b3743ec383"


class FairbitTestnetTest(BitcoinTestFramework):
    def set_test_params(self):
        self.chain = "fairbit-testnet"
        self.num_nodes = 1
        self.setup_clean_chain = True
        self.uses_wallet = False
        self.supports_cli = False

    def run_test(self):
        node = self.nodes[0]
        self.log.info("Check Fairbit testnet starts at its own genesis block")
        info = node.getblockchaininfo()
        assert_equal(info["chain"], "fairbit-testnet")
        assert_equal(info["blocks"], 0)
        assert_equal(info["bestblockhash"], FAIRBIT_TESTNET_GENESIS)
        assert_equal(node.getblockhash(0), FAIRBIT_TESTNET_GENESIS)
        assert_equal(node.chain_path.name, "fairbit-testnet")
        genesis = node.getblock(FAIRBIT_TESTNET_GENESIS, 2)
        assert_equal(genesis["height"], 0)
        assert_equal(genesis["tx"][0]["vout"][0]["value"], Decimal("0"))

        self.log.info("Check Fairbit testnet rejects Bitcoin addresses")
        assert_equal(node.validateaddress(ADDRESS_BCRT1_UNSPENDABLE)["isvalid"], False)
        assert_equal(node.validateaddress("1A1zP1eP5QGefi2DMPTfTL5SLmv7DivfNa")["isvalid"], False)


if __name__ == '__main__':
    FairbitTestnetTest(__file__).main()
