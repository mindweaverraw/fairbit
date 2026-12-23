# FAIRBIT — Phase B Architectural Assessment

**Status:** Investigation report for owner review. No architectural or consensus
decisions are approved by this document. No Bitcoin Core source file was modified
during Phase B.

**Date:** 2026-12-16
**Baseline:** Bitcoin Core v32.1 at `f0de87f040621468b956f01f526a43a010310501`
**Branch:** `fairbit`

**Status update (2026-12-16, after Phase C):** The owner approved Schedule 1
(100 FBT initial subsidy, 1,050,000 eligible-block halving interval, zero genesis
reward, no premine, integer right-shift with downward rounding). The earlier
4.32% per 43,200-block proposal discussed in this Phase B report was not
approved. The source-audit findings in this report remain valid. See
`PHASE_C_MONETARY_POLICY_OWNER_APPROVAL.md`.

## 1. Scope and Method

This phase inspected the Bitcoin Core v32.1 source tree with read-only operations.
It identifies what FAIRBIT can reuse, what it must modify, and what it must create.
Line references come from the inspected v32.1 tree.

Confirmed by search:

- FAIRBIT-specific consensus code does not exist yet.
- Bitcoin Core v32.1 has no ASERT implementation (search for `asert` in `src/`
  returned no matches). BTC's difficulty logic in `src/pow.cpp` is the periodic
  2016-block retarget.
- The tree still contains only Bitcoin Core networks: `main`, `test`, `testnet4`,
  `signet`, `regtest`.

## 2. Key Files Inspected

| Area | Files |
|---|---|
| Consensus parameters | `src/consensus/params.h` |
| Chain parameters and genesis | `src/kernel/chainparams.cpp`, `src/kernel/chainparams.h`, `src/chainparams.cpp`, `src/chainparams.h` |
| Chain selection and ports | `src/util/chaintype.h`, `src/util/chaintype.cpp`, `src/chainparamsbase.cpp`, `src/chainparamsbase.h`, `src/common/args.cpp` |
| Proof of work | `src/pow.cpp`, `src/pow.h`, `src/arith_uint256.h` |
| Monetary rules | `src/consensus/amount.h`, `src/consensus/consensus.h`, `src/consensus/tx_check.cpp`, `src/validation.cpp` |
| Validation and mining | `src/validation.cpp`, `src/node/miner.cpp`, `src/rpc/mining.cpp` |
| Networking identity | `src/kernel/chainparams.cpp`, `src/kernel/messagestartchars.h`, `src/chainparamsseeds.h` |
| Wallet touchpoints | `src/wallet/wallet.cpp`, `src/wallet/wallet.h`, `src/wallet/coinselection.cpp`, `src/wallet/dump.cpp` |
| Tests | `src/test/pow_tests.cpp`, `src/test/validation_tests.cpp`, `test/functional/test_framework/test_framework.py`, `test/functional/test_framework/test_node.py`, `test/functional/feature_block.py` |
| Documentation | `doc/` layout; upstream docs are preserved and must not be overwritten |

## 3. Component Classification

### 3.1 Reuse without consensus change

These components are Bitcoin-compatible and can be reused as-is once FAIRBIT
parameters are supplied:

- SHA-256 and double SHA-256 primitives (`src/crypto/`).
- Transaction and block serialization, merkle tree logic.
- Script interpreter, signature verification, and conventional Bitcoin-compatible
  signatures (ECDSA/Schnorr/secp256k1).
- UTXO database, block storage, mempool, transaction relay, fee policy.
- Compact block relay, P2P protocol framing and message types.
- RPC server framework and `bitcoin-cli`.
- Wallet database and key management, except hardcoded Bitcoin identity strings
  and network-specific prefix lookups.
- Block weight, sigop, timelock, BIP34/65/66/68/112/113/141/341/342 rule machinery.
- Build system and unit/functional test framework.

### 3.2 Modify for FAIRBIT

| Component | Location | Required change | Status |
|---|---|---|---|
| Consensus parameter struct | `src/consensus/params.h` | Add FAIRBIT monetary and ASERT fields; remove or stop using Bitcoin-only halving/retarget fields for FAIRBIT networks | Under investigation |
| Chain parameters | `src/kernel/chainparams.cpp` | Add FAIRBIT chain definition(s) with own genesis, magic, ports, prefixes, DNS/fixed seeds, deployment heights, chainwork/assumevalid values | Under investigation |
| Network identity selection | `src/util/chaintype.*`, `src/common/args.cpp`, `src/chainparamsbase.cpp` | Add FAIRBIT chain type and default ports/data directories | Under investigation |
| Genesis construction | `src/kernel/chainparams.cpp` | Add FAIRBIT genesis builder if custom coinbase scriptSig/output are needed. Bitcoin's helper hardcodes the timestamp message and `486604799` (`0x1d00ffff`) in the coinbase scriptSig | Under investigation |
| Block subsidy | `src/validation.cpp` `GetBlockSubsidy()` | Replace Bitcoin halving formula and hardcoded `50 * COIN` with the approved FAIRBIT integer schedule | Not implemented |
| Money range | `src/consensus/amount.h` `MAX_MONEY` | Bitcoin uses `21'000'000 * COIN`. FAIRBIT proposes 210,000,000 FBT. `MAX_MONEY` must not be below the approved supply or coins above 21M FBT become invalid consensus outputs | Under investigation |
| Difficulty algorithm | `src/pow.cpp`, `src/pow.h`, `src/validation.cpp` | Add ASERT and connect it to `GetNextWorkRequired` / contextual header validation / block template generation. Existing retarget logic and `PermittedDifficultyTransition()` are tied to periodic Bitcoin retargets | Under investigation |
| Difficulty checks in headers sync | `src/pow.h` call sites | Header sync checks assume retarget intervals and factor-4 limits (`PermittedDifficultyTransition`). ASERT rule needs a replacement check or a defined bypass | Under investigation |
| Client identity | CMake/client version strings and `COPYRIGHT_HOLDERS` | FAIRBIT name/version/user agent. Preserve upstream copyright and license notices | Under investigation |
| Wallet constants/identity | `src/wallet/*`, `src/key_io.cpp` | Address prefixes and Bech32 HRP come from chain params. Wallet dump magic and other user-visible Bitcoin strings need separate review without breaking wallet file compatibility unless approved | Under investigation |
| Seed data | `src/chainparamsseeds.h` | FAIRBIT DNS seeds and fixed seeds. Upstream seed lists must not be reused | Not started |
| Tests with Bitcoin constants | `src/test/pow_tests.cpp`, `src/test/validation_tests.cpp`, functional tests | Add FAIRBIT vectors and adjust tests that assert Bitcoin genesis, supply, retarget values | Not started |

### 3.3 Create new

- FAIRBIT monetary policy implementation with integer-only arithmetic and tests.
- FAIRBIT ASERT implementation with fixed-point/integer arithmetic and test vectors.
- FAIRBIT genesis construction helper or configuration path, plus a reproducible
  genesis-generation and verification tool.
- FAIRBIT chain parameter tests and issuance simulation tests.
- FAIRBIT mining/block-template and wallet integration tests.
- Documentation for approved protocol rules.
- Later phases: mining pool and block-explorer integration are outside core scope.

## 4. Detailed Findings by Subsystem

### 4.1 Chain Parameters and Network Identity

`CChainParams` (`src/kernel/chainparams.h`) holds both consensus and non-consensus
configuration:

- Consensus: `Consensus::Params` from `src/consensus/params.h`.
- Network identity: `pchMessageStart` (4 bytes), `nDefaultPort`.
- Addressing: `base58Prefixes[PUBKEY_ADDRESS, SCRIPT_ADDRESS, SECRET_KEY,
  EXT_PUBLIC_KEY, EXT_SECRET_KEY]`, `bech32_hrp`.
- Discovery: `vSeeds`, `vFixedSeeds`.
- Bootstrap metadata: `nMinimumChainWork`, `defaultAssumeValid`,
  `m_assumeutxo_data`, `chainTxData`, headers sync params.
- Test behavior: `fDefaultConsistencyChecks`, `m_is_mockable_chain`,
  `fPowAllowMinDifficultyBlocks`, `fPowNoRetargeting`.

`ChainType` is a closed enum in `src/util/chaintype.h`. Adding a network touches:

- `src/util/chaintype.cpp` (string conversion).
- `src/common/args.cpp` (argument parsing, `-chain` selection).
- `src/chainparamsbase.cpp` (RPC port and data directory).
- `src/chainparams.cpp` (construction switch).
- `src/bitcoin-cli.cpp`, `src/bitcoin-util.cpp`, GUI files, and tests that switch
  over `ChainType`.
- `GetNetworkForMagic()` in `src/kernel/chainparams.cpp`.

Architectural decision needed: add a new FAIRBIT chain type next to Bitcoin
networks, replace `main`/test parameters, or use a separate fork with FAIRBIT as
`main`. This affects test compatibility and must be approved before Phase D.

### 4.2 Genesis Block

Bitcoin Core builds genesis inside `src/kernel/chainparams.cpp` using static helpers:

- `CreateGenesisBlock(pszTimestamp, genesisOutputScript, nTime, nNonce, nBits,
  nVersion, genesisReward)`.
- The coinbase `scriptSig` always contains `486604799`, `CScriptNum(4)`, and the
  timestamp text. `486604799` equals `0x1d00ffff` compact bits.
- The genesis reward is passed as `50 * COIN` in every Bitcoin network.
- Genesis hash and merkle root are asserted against hardcoded constants.
- A comment states that genesis output cannot be spent because it did not exist in
  the UTXO database. This behavior must be understood when defining FAIRBIT's
  genesis issuance model.
- Genesis header is identified by `consensus.hashGenesisBlock` and
  `CChainParams::GenesisBlock()`.

FAIRBIT needs independently generated genesis parameters approved by the owner.
No genesis values were generated or chosen in Phase B.

Open questions requiring approval:

- Genesis timestamp, message, output script, reward, and whether genesis reward is
  spendable or unspendable.
- Initial difficulty target (`nBits`) and nonce, plus reproducible generation tool.
- Initial block reward and whether genesis block counts toward maximum supply.
- Genesis coinbase consistency with the final monetary policy.

### 4.3 Proof of Work and Difficulty

`src/pow.cpp` implements:

- `GetNextWorkRequired()`: returns previous `nBits` except at each
  `DifficultyAdjustmentInterval()` boundary; handles testnet min-difficulty blocks.
- `CalculateNextWorkRequired()`: clamped-timespan periodic retarget with factor-4
  limits and `powLimit` clamp.
- `CheckProofOfWork()` / `CheckProofOfWorkImpl()` / `DeriveTarget()`: compact
  target parsing with overflow/negative/range checks.
- `PermittedDifficultyTransition()`: enforces periodic retarget and factor-4 bounds.

Integration points that assume Bitcoin retarget rules:

- `ContextualCheckBlockHeader()` in `src/validation.cpp` requires
  `block.nBits == GetNextWorkRequired(...)`.
- `BlockAssembler::CreateNewBlock()` in `src/node/miner.cpp` sets `nBits` using
  `GetNextWorkRequired()`.
- `solominer.cpp` / `generateBlocks` / RPC `generatetoaddress` use
  `CheckProofOfWork()`.
- Header sync chainwork validation uses `PermittedDifficultyTransition()`.
- `node::GetMinimumTime()` and BIP94 timewarp checks use
  `DifficultyAdjustmentInterval()`.
- `sanity_check_chainparams()` in `src/test/pow_tests.cpp` checks target timespan
  divisibility and overflow assumptions from the Bitcoin retarget.

ASERT findings:

- There is no existing ASERT code in v32.1. It must be implemented as new code.
- ASERT changes difficulty every block, so the periodic retarget bypass, min-difficulty
  testnet path, BIP94 interval checks, `PermittedDifficultyTransition()` assumptions,
  and `DifficultyAdjustmentInterval()` semantics must be reviewed together.
- Required parameters and behavior are unresolved: anchor height, anchor timestamp,
  anchor target bits, half-life (proposed 7,200 seconds), integer precision,
  target clamping, maximum target, early-chain behavior before anchor, test-network
  behavior, timestamp rule interactions, reorg behavior, and genesis/first-block
  special cases.
- Proposed target spacing is 60 seconds. Bitcoin retarget constants such as
  `nPowTargetTimespan = 14 days` and 2016-block interval do not fit ASERT and must
  not be left as active retarget rules by accident.

### 4.4 Monetary Issuance

Current Bitcoin consensus code:

- `GetBlockSubsidy()` in `src/validation.cpp`:
  - Divides height by `nSubsidyHalvingInterval`.
  - Returns 0 after 64 halvings.
  - Hardcodes initial subsidy as `50 * COIN` and uses right shift by halvings.
- `ConnectBlock()` computes `blockReward = nFees + GetBlockSubsidy(height)` and
  rejects coinbase output above this (`bad-cb-amount`).
- Miner coinbase creation in `src/node/miner.cpp` uses the same function.
- RPC and index code expose subsidy through the same function.
- `MAX_MONEY` in `src/consensus/amount.h` is `21'000'000 * COIN` and is used by
  transaction output checks, fee checks, wallet selection, and RPC bounds.
- `COIN` is `100'000'000` atomic units per coin in `src/consensus/amount.h`.
- `MAX_BLOCK_WEIGHT` etc. are in `src/consensus/consensus.h`.

Important finding: FAIRBIT's proposed 210,000,000 FBT maximum is ten times Bitcoin's
21,000,000 cap. `MAX_MONEY` must be reviewed and, if the approved supply exceeds
`21'000'000 * COIN`, changed to a value that safely covers it. `CAmount` is
`int64_t`; 210,000,000 * 100,000,000 = 21,000,000,000,000,000, which fits in int64.

The current `GetBlockSubsidy()` cannot express FAIRBIT's proposed schedule:
it is halving-based, hardcodes 50 COIN, and does not use the epoch multiplier
(4.32% per 43,200 blocks). It must be replaced or generalized behind an approved
consensus schedule with exact integer rounding and a hard cap.

Block interval and reward schedule interaction: the proposed 60-second interval
means 43,200 blocks is about 30 days, not a fixed calendar guarantee. Block time is
probabilistic; issuance is defined by block height only.

### 4.5 Coinbase Maturity

- `COINBASE_MATURITY` is a compile-time constant `100` in
  `src/consensus/consensus.h`.
- Used in `Consensus::CheckTxInputs()` and mempool checks (`src/validation.cpp`,
  `src/consensus/tx_verify.cpp`), wallet depth calculations
  (`src/wallet/wallet.cpp`), and tests.
- Proposed FAIRBIT maturity is 100 blocks, which equals the current constant. If
  the owner approves 100, no change is needed. If it changes later, it must become
  a consensus parameter and every use site must use the chain parameter rather than
  a compile-time constant; wallet UI and tests must be updated too.

### 4.6 Networking

Network identity pieces:

- P2P magic: `pchMessageStart` set per network in `src/kernel/chainparams.cpp`.
  Bitcoin mainnet uses `f9 be b4 d9`; testnet uses `0b 11 09 07`; testnet4 uses
  `1c 16 3f 28`; regtest uses `fa bf b5 da`. Signet derives its 4-byte message
  start from the challenge hash. Use the exact chain parameter values when
  implementing; do not copy assumptions.

- Default P2P ports are in `src/kernel/chainparams.cpp` (`nDefaultPort`).
- RPC ports and datadir names are in `src/chainparamsbase.cpp`.
- DNS seeds: `vSeeds` in chain params, assembled into `src/chainparamsseeds.h`.
- Fixed seeds: `vFixedSeeds` byte arrays from `chainparamsseeds.h`.
- Peer discovery, address manager, banman, and message processing are generic and
  reusable once magic and seeds are set.
- `GetNetworkForMagic()` maps message start to `ChainType`; must include FAIRBIT.

FAIRBIT needs unique magic bytes, P2P port, RPC port, datadir name, DNS/fixed seeds,
and user agent identity. None are chosen yet.

### 4.7 Mining Interfaces

- Block template assembly is in `src/node/miner.cpp` (`BlockAssembler::CreateNewBlock`).
  It uses chain consensus for subsidy, versionbits, difficulty, and coinbase rules.
- RPC mining commands are in `src/rpc/mining.cpp`: `getblocktemplate`,
  `getblockchaininfo`, `getnetworkhashps`, `generatetoaddress`, etc.
- `GenerateBlock()` uses SHA-256d header hashing and `CheckProofOfWork()`.
- Stratum, pool share accounting, payouts, and ASIC integration are not part of
  Bitcoin Core. CKPool integration must be evaluated later, including licensing and
  whether it supports `getblocktemplate` and FAIRBIT-specific network identity.
- `getblocktemplate` output includes network-specific rules, block version, coinbase
  value, target, and transactions. It must be tested after consensus changes.

### 4.8 Wallet and Key Encoding

- Address encoding uses `CChainParams::Base58Prefix()` and `Bech32HRP()`
  (`src/key_io.cpp`), so FAIRBIT prefixes/HRP are data-driven through chain params.
- Extended key prefixes (`EXT_PUBLIC_KEY`, `EXT_SECRET_KEY`) are in chain params.
- Wallet logic uses `COIN`, `MAX_MONEY`, `COINBASE_MATURITY`, and chain params
  target spacing. It also contains Bitcoin-specific strings and wallet dump magic
  (`BITCOIN_CORE_WALLET_DUMP` in `src/wallet/dump.cpp`).
- Bitcoin Core wallets rely on descriptors and standard script types. Keeping
  conventional Bitcoin-compatible signatures and script rules reduces work.
- Decision needed: FAIRBIT address prefixes, Bech32 HRP, extended key version bytes,
  and whether existing Bitcoin wallet files or descriptors should be importable.

### 4.9 Tests and Test Infrastructure

- Unit test suites: 374 tests discovered in baseline build; 19 test files reference
  chain params or `Params()`.
- `src/test/validation_tests.cpp` contains Bitcoin-specific monetary tests:
  - `block_subsidy_test` asserts halving behavior with initial 50 COIN.
  - `supply_limit_test` asserts total of `2099999997690000` atomic units.
- `src/test/pow_tests.cpp` contains Bitcoin mainnet retarget vectors and
  `sanity_check_chainparams` checks tied to periodic retarget timespans.
- Functional tests default to `regtest` in
  `test/functional/test_framework/test_framework.py` and many rely on Bitcoin
  regtest genesis, subsidy, address prefixes, and difficulty behavior.
- Some test data hardcodes Bitcoin mainnet genesis hash.
- Requirements for FAIRBIT: new issuance unit tests with exact integer simulations,
  ASERT unit vectors, genesis verification tests, chain parameter sanity tests,
  and functional tests for mining, maturity, difficulty changes, reorgs, and supply
  cap. Existing Bitcoin tests must remain meaningful where rules are shared, and
  Bitcoin-specific expectations must be separated from FAIRBIT expectations rather
  than deleted silently.

### 4.10 Build, Packaging and Identity

- CMake version is 32.1.0, project name BitcoinCore.
- `clientversion.h` uses `CLIENT_VERSION_*` and `COPYRIGHT_YEAR` from build
  configuration.
- User agent uses Bitcoin Core client name unless changed.
- Upstream copyright notices, MIT license, and third-party attributions must remain.
- Decision needed: binary names (`bitcoind`, `bitcoin-cli` vs `fairbitd`,
  `fairbit-cli`), datadir name, config file name, version string, and whether to
  keep Bitcoin RPC/CLI compatibility aliases.

## 5. Technical Risks

1. **Consensus divergence by partial change.** Changing only `GetBlockSubsidy()`
   while leaving `MAX_MONEY`, miner coinbase construction, RPC indexing, and tests
   untouched creates invalid or inconsistent behavior.
2. **ASERT is not a parameter edit.** Adding a half-life field to existing retarget
   code would not implement ASERT. Periodic retarget, min-difficulty, BIP94,
   `PermittedDifficultyTransition`, and header sync validation all assume Bitcoin
   difficulty rules.
3. **Genesis mismatch.** Any mismatch between generated genesis hash, merkle root,
   `nBits`, chainwork, magic, and persisted chain parameters makes a fork unusable
   or causes nodes to reject each other.
4. **MAX_MONEY vs supply.** Bitcoin's `MAX_MONEY` is lower than the proposed FAIRBIT
   supply. Failure to update it would reject legitimate FAIRBIT outputs above
   21,000,000 FBT.
5. **Test suite breakage.** Many upstream tests encode Bitcoin consensus values.
   A blanket modification of the existing `main` network may break unit and
   functional tests; a new FAIRBIT chain type plus explicit test targets is safer
   but needs an approved design.
6. **Rounding and precision.** A 4.32% reduction per epoch cannot be done with
   binary shifts. Integer rounding, residual dust, terminal subsidy, and total cap
   must be precisely defined before implementation.
7. **Differences in network parameters.** Reusing Bitcoin ports, magic bytes, seeds,
   or address prefixes risks accidental cross-network connections or address
   confusion.
8. **Documentation drift.** Upstream `doc/` must stay intact; FAIRBIT rules must be
   recorded in `fairbit-docs/` with explicit proposed/approved/implemented/tested
   labels.

## 6. Dependencies and Ordering

Phase B findings confirm this dependency order:

1. Owner approves monetary policy, max supply, rounding, and genesis rules.
2. Owner approves ASERT parameters and full difficulty rule set.
3. Owner approves network identity (magic, ports, address prefixes, seeds).
4. Owner approves chain structure decision: new FAIRBIT chain type vs replacing
   Bitcoin network parameters.
5. Phase C produces the complete consensus specification with test vectors and
   exact issuance simulation.
6. Phase D implements only approved rules and adds tests.

Mining pool, ASIC, and explorer work depends on stable Phase D consensus and
`getblocktemplate` behavior.

## 7. Decisions Requiring Owner Approval Before Phase D

1. **Maximum supply:** confirm 210,000,000 FBT and atomic unit precision.
2. **Emission schedule:** define exact epoch length, initial reward, reduction
   method, integer rounding, dust behavior, and terminal reward. Provide simulation.
3. **Genesis block:** timestamp, message/scriptSig, output script, reward,
   spendability, initial `nBits`, nonce, hash, merkle root.
4. **MAX_MONEY:** confirm new value and its relation to approved maximum supply.
5. **Block interval:** confirm 60 seconds.
6. **ASERT:** anchor height/timestamp/target, half-life, precision, clamping,
   test-network and early-chain rules, retarget-function replacement scope.
7. **Timestamp rules:** keep BIP94/timewarp rules or define FAIRBIT equivalents.
8. **Coinbase maturity:** confirm 100 blocks and whether it becomes a parameter.
9. **Network identity:** magic bytes, default P2P/RPC ports, datadir/config names,
   binary names, user agent.
10. **Address/key encoding:** Base58 prefixes, Bech32 HRP, extended key prefixes.
11. **Seeds/peer discovery:** DNS seeds, fixed seeds, bootstrap values.
12. **Chain layout:** add FAIRBIT chain type(s), keep Bitcoin test networks, and
    decide how upstream tests are handled.
13. **Activation rules:** whether BIP34/BIP65/BIP66/CSV/Segwit/Taproot are active
    from genesis or at a height, and which deployments remain.
14. **Wallet compatibility:** new wallet identity vs import of Bitcoin-format
    wallets/descriptors.
15. **Mining interface:** exact `getblocktemplate` expectations and later CKPool
    integration scope.

## 8. Suggested Phase C Contents

- Complete protocol specification with approved or explicitly marked-unapproved
  parameters.
- Exact integer subsidy algorithm and issuance simulation script with test vectors,
  including cap and dust edge cases.
- ASERT specification with anchor assumptions, fixed-point math, clamp behavior,
  early-chain cases, and reference test vectors.
- Genesis design proposal with reproducible generation method (no values committed
  without approval).
- Network parameter proposal table.
- Test plan mapping each rule to unit and functional tests.

## 9. Phase B Command Record (Read-Only Inspection)

Commands used were read-only: Git state checks, file searches, file reads, line
counts, and grep checks in `src/`, `test/`, and `doc/`. No build or consensus test
was rerun in Phase B because no source changed. No Bitcoin Core source files were
modified.
