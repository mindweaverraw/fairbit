#!/usr/bin/env python3
# Copyright (c) 2009-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Test the isolated Fairbit regtest development network."""

from decimal import Decimal

from test_framework.address import ADDRESS_BCRT1_UNSPENDABLE
from test_framework.blocktools import create_block, create_coinbase
from test_framework.messages import COIN
from test_framework.script import CScript, OP_TRUE
from test_framework.test_framework import BitcoinTestFramework
from test_framework.util import (
    assert_equal,
    assert_not_equal,
    assert_raises_rpc_error,
)

FAIRBIT_REGTEST_GENESIS = "249829b004df19e9e9c404b1afe8d6e8e62448536e6e41921553d11afce0c4ba"
FAIRBIT_REGTEST_P2P_PORT = 19444
FAIRBIT_REGTEST_RPC_PORT = 19443


class FairbitRegtestTest(BitcoinTestFramework):
    def set_test_params(self):
        self.chain = "fairbit-regtest"
        self.num_nodes = 2
        self.setup_clean_chain = True
        self.uses_wallet = True
        self.supports_cli = False
        # Verify wallet fee arguments use Fairbit's monetary range, not Bitcoin's 21M limit.
        self.extra_args = [["-maxtxfee=22000000"], []]

    def import_deterministic_coinbase_privkeys(self):
        # The upstream deterministic keys use Bitcoin testnet prefixes, which
        # are invalid on Fairbit. Create empty wallets instead.
        for i in range(self.num_nodes):
            self.nodes[i].createwallet(self.default_wallet_name, load_on_startup=True)

    def run_test(self):
        node0, node1 = self.nodes
        wallet0 = node0.get_wallet_rpc(self.default_wallet_name)
        wallet1 = node1.get_wallet_rpc(self.default_wallet_name)

        self.log.info("Check Fairbit regtest chain identity and data directory")
        info = node0.getblockchaininfo()
        assert_equal(info["chain"], "fairbit-regtest")
        assert_equal(info["blocks"], 0)
        assert_equal(info["bestblockhash"], FAIRBIT_REGTEST_GENESIS)
        assert_equal(node0.getblockhash(0), FAIRBIT_REGTEST_GENESIS)
        assert_equal(node0.chain_path.name, "fairbit-regtest")
        assert_equal(node1.chain_path.name, "fairbit-regtest")
        assert_equal(node0.chain_path, node0.datadir_path / "fairbit-regtest")
        genesis = node0.getblock(FAIRBIT_REGTEST_GENESIS, 2)
        assert_equal(genesis["height"], 0)
        assert_equal(genesis["tx"][0]["vout"][0]["value"], Decimal("0"))

        self.log.info("Check Fairbit address generation and rejection of Bitcoin addresses")
        fairbit_addr = wallet0.getnewaddress("", "bech32")
        assert_equal(fairbit_addr[:5], "rfbt1")
        assert_equal(node0.validateaddress(fairbit_addr)["isvalid"], True)
        assert_equal(node0.validateaddress(ADDRESS_BCRT1_UNSPENDABLE)["isvalid"], False)
        assert_equal(node0.validateaddress("1A1zP1eP5QGefi2DMPTfTL5SLmv7DivfNa")["isvalid"], False)
        fairbit_taproot = wallet0.getnewaddress("", "bech32m")
        assert_equal(fairbit_taproot[:5], "rfbt1")
        assert_equal(node0.validateaddress(fairbit_taproot)["isvalid"], True)

        self.log.info("Mine Fairbit regtest blocks and check the first coinbase reward")
        first_block_hash = self.generatetoaddress(node0, 1, fairbit_addr)[0]
        first_block = node0.getblock(first_block_hash, 2)
        assert_equal(first_block["height"], 1)
        assert_equal(first_block["tx"][0]["vout"][0]["value"], Decimal("500"))
        assert_equal(first_block["tx"][0]["vout"][0]["n"], 0)
        self.generatetoaddress(node0, 101, fairbit_addr)
        assert_equal(node0.getblockchaininfo()["blocks"], 102)
        assert_equal(node1.getblockchaininfo()["blocks"], 102)

        self.log.info("Check Fairbit block template and RPC monetary boundaries")
        template = node0.getblocktemplate({"rules": ["segwit"]})
        assert_equal(template["height"], 103)
        assert_equal(template["coinbasevalue"], 500 * COIN)
        assert_equal(template["bits"], "207fffff")
        # 22,000,000 FBT is above Bitcoin's 21M limit and within Fairbit's 210M limit.
        raw_high = node0.createrawtransaction([], {fairbit_addr: Decimal("22000000")})
        assert raw_high
        assert_raises_rpc_error(-3, "Amount out of range", node0.createrawtransaction, [], {fairbit_addr: Decimal("210000000.00000001")})
        assert_raises_rpc_error(-3, "Amount out of range", node0.createrawtransaction, [], {fairbit_addr: Decimal("-1")})
        assert_raises_rpc_error(-3, "Invalid amount", node0.createrawtransaction, [], {fairbit_addr: Decimal("0.000000001")})

        self.log.info("Create, relay and confirm a Fairbit wallet transaction")
        assert wallet0.getbalance() > Decimal("0")
        destination = wallet0.getnewaddress("", "bech32")
        txid = wallet0.sendtoaddress(destination, Decimal("1"), "", "", False, fee_rate=1)
        assert txid in node0.getrawmempool()
        confirm_hash = self.generatetoaddress(node0, 1, wallet0.getnewaddress("", "bech32"))[0]
        tx_info = wallet0.gettransaction(txid)
        assert tx_info["confirmations"] >= 1
        assert tx_info["fee"] < Decimal("0")
        coinbase_value = Decimal(node0.getblock(confirm_hash, 2)["tx"][0]["vout"][0]["value"])
        assert_equal(coinbase_value, Decimal("500") - tx_info["fee"])
        assert_equal(node0.getrawmempool(), [])

        self.log.info("Submit a valid Fairbit regtest block with the 500 FBT subsidy")
        tip = int(node0.getbestblockhash(), 16)
        next_height = node0.getblockcount() + 1
        valid_coinbase = create_coinbase(next_height, script_pubkey=CScript([OP_TRUE]))
        valid_coinbase.vout[0].nValue = 500 * COIN
        valid_block = create_block(tip, valid_coinbase, height=next_height, ntime=node0.getblockheader(node0.getbestblockhash())["time"] + 1)
        valid_block.solve()
        assert_equal(node0.submitblock(hexdata=valid_block.serialize().hex()), None)
        assert_equal(node0.getblockcount(), next_height)

        self.log.info("Reject a Fairbit regtest block with an excessive coinbase reward")
        tip = int(node0.getbestblockhash(), 16)
        next_height = node0.getblockcount() + 1
        bad_coinbase = create_coinbase(next_height, script_pubkey=CScript([OP_TRUE]))
        bad_coinbase.vout[0].nValue = 500 * COIN + 1
        bad_block = create_block(tip, bad_coinbase, height=next_height, ntime=node0.getblockheader(node0.getbestblockhash())["time"] + 1)
        bad_block.solve()
        assert_equal(node0.submitblock(hexdata=bad_block.serialize().hex()), "bad-cb-amount")

        self.log.info("Exercise a reorganisation on the Fairbit regtest network")
        self.sync_blocks()
        assert_equal(node0.getbestblockhash(), node1.getbestblockhash())
        self.disconnect_nodes(0, 1)
        addr0 = wallet0.getnewaddress("", "bech32")
        addr1 = wallet1.getnewaddress("", "bech32")
        old_tip = self.generatetoaddress(node0, 1, addr0, sync_fun=self.no_op)[0]
        new_tip_node1 = self.generatetoaddress(node1, 2, addr1, sync_fun=self.no_op)[-1]
        self.connect_nodes(0, 1)
        self.sync_blocks()
        assert_equal(node0.getbestblockhash(), new_tip_node1)
        assert_equal(node1.getbestblockhash(), new_tip_node1)
        assert_not_equal(node0.getbestblockhash(), old_tip)
        assert_equal(node0.getblockheader(old_tip)["confirmations"], -1)

        self.log.info("Exercise Fairbit regtest no-retargeting difficulty behaviour")
        difficulty_before = node0.getblockchaininfo()["difficulty"]
        self.generatetoaddress(node0, 45, wallet0.getnewaddress("", "bech32"), sync_fun=self.no_op)
        assert node0.getblockchaininfo()["blocks"] > 144
        assert_equal(node0.getblockchaininfo()["difficulty"], difficulty_before)

        assert_equal(node0.validateaddress("not-an-address")["isvalid"], False)
        assert_equal(node0.getblockchaininfo()["chain"], "fairbit-regtest")
        assert_equal(node0.chain_path.name, "fairbit-regtest")


if __name__ == '__main__':
    FairbitRegtestTest(__file__).main()
