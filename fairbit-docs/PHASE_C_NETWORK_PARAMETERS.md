# FAIRBIT — Phase C Network Parameters and Architecture

**Status:** Proposal for owner review. No network value is final. All values
are **Proposed** and **Owner approval required**.
**Date:** 2026-12-16
**Branch:** `fairbit`

## 1. Architecture Options Compared

Upstream v32.1 has a closed `ChainType` enum (`src/util/chaintype.h`) with
`MAIN`, `TESTNET`, `SIGNET`, `REGTEST`, `TESTNET4`. Network identity lives in
`CChainParams` (`src/kernel/chainparams.h`, `src/kernel/chainparams.cpp`),
chain selection strings/arguments in `src/util/chaintype.cpp`,
`src/common/args.cpp`, and RPC port/datadir mapping in `src/chainparamsbase.cpp`.

### Option 1 — Add FAIRBIT as a new chain type, preserve Bitcoin networks (Recommended)

- Add `ChainType::FAIRBIT` (plus possibly `FAIRBIT_TESTNET` / `FAIRBIT_REGTEST`
  or reuse generic regtest style under a FAIRBIT-specific chain type).
- Keep existing Bitcoin chain types for upstream compatibility and shared unit
  tests. Change the default network selection for FAIRBIT-branded binaries to
  FAIRBIT after owner approval.
- Add FAIRBIT entries in `GetNetworkForMagic()`, argument parsing, base
  chain params (RPC port and data directory), CLI/GUI switch statements, and
  tests.
- **Pros:** least invasive; keeps upstream test harness and history usable;
  easy to review; avoids rerunning/rewriting every Bitcoin-specific test at
  once; distinct magic/ports/prefixes prevent cross-network connection.
- **Cons:** binary still contains Bitcoin network code unless disabled;
  default chain and `-chain` UX must be clearly changed; must ensure no Bitcoin
  mainnet bootstrap value leaks into FAIRBIT params.

### Option 2 — Replace Bitcoin's `main` parameters with FAIRBIT

- Overwrite `CMainParams` with FAIRBIT consensus and network identity.
- **Pros:** no new chain type; default main is automatically FAIRBIT.
- **Cons:** breaks many upstream unit/functional tests that assert Bitcoin
  genesis/supply/retarget/addresses; complicates future upstream merges;
  increases risk of accidental mixing of Bitcoin assumptions into FAIRBIT
  consensus; Bitcoin network code becomes unreachable/confusing.
- **Assessment:** not recommended.

### Option 3 — Separate FAIRBIT fork layout with its own network selection

- Remove or heavily rewrite Bitcoin network definitions and chain selection so
  the client is FAIRBIT-only.
- **Pros:** clean product identity; no Bitcoin networks shipped.
- **Cons:** largest divergence from upstream; every upstream test touching
  `main`/test networks needs adaptation; upstream merge burden is highest; more
  code to audit before Phase D.
- **Assessment:** acceptable only if the owner explicitly wants no Bitcoin
  network support in the binary and accepts the maintenance cost.

**Recommendation:** Option 1 — add FAIRBIT chain type(s), preserve upstream
Bitcoin nodes for shared tests/history, and make FAIRBIT the default production
chain in FAIRBIT binaries (owner approval required). Do not copy Bitcoin
genesis, magic, ports, seeds, prefixes, assume-valid, or chainwork values into
any FAIRBIT chain.

## 2. Proposed FAIRBIT Mainnet Network Identity

All values below are **Proposed**, not finalized, and **must not reuse
Bitcoin's production network identity values** (`F9 BE B4 D9`, port 8333, RPC
8332, datadir default, `bc` HRP, `1`/`3` Base58 prefixes, `xpub`/`xprv`
prefixes).

| Parameter | Proposed value | Notes |
|---|---|---|
| Chain type string | `fairbit` | Argument `-chain=fairbit`; whether a `-fairbit` flag is also added is **Unresolved**. |
| P2P magic | `0x46 0x42 0x54 0x01` | ASCII "FBT" plus version byte 0x01. Verify no collision with known networks and existing implementations before approval. |
| Default P2P port | 9377 | Must verify availability/registration conventions before launch. Not a Bitcoin port. |
| Default RPC port | 9376 | Same verification requirement. |
| Data directory name | `fairbit` | Under the user's application data directory. |
| Configuration filename | `fairbit.conf` | Separate from `bitcoin.conf`. |
| Binary names | `fairbitd`, `fairbit-cli`, `fairbit-tx`, `fairbit-util`, `fairbit-wallet`, `fairbit` | Proposed; whether compatibility aliases are kept is **Unresolved**. |
| User agent | `/FAIRBIT:0.1.0/` | Version number to be set by release policy; must not claim Bitcoin Core identity. |
| Base58 P2PKH prefix | `0xE5` | Typically yields addresses starting with `F`; verify with address encode/decode vectors before approval. |
| Base58 P2SH prefix | `0xB1` | Typically yields addresses starting with `B`; verify with vectors. |
| Base58 WIF prefix | `0xE6` | Verify WIF text prefix and round-trip with vectors. |
| Extended public key prefix | `0x04 0x46 0x42 0x54` | 4-byte BIP32 version prefix; must differ from Bitcoin's `0x0488B21E`. Text prefix to be verified with encoding vectors. |
| Extended private key prefix | `0x04 0x46 0x42 0x55` | 4-byte BIP32 version prefix; must differ from Bitcoin's `0x0488ADE4`. |
| Bech32 HRP | `fbt` | Lowercase; must differ from `bc`, `tb`, `bcrt`, etc. Verify with BIP173/BIP350 test checks. |
| Coin type (BIP44) | **Unresolved** | No SLIP-0044 allocation is claimed or invented in Phase C. Wallet derivation paths need owner decision and, if public SLIP-0044 registration is desired, external registration before adoption. |

**Warning:** the Base58 and extended-key values above are proposals derived
from this design work. Their resulting textual prefixes were checked only for
general form; full Base58Check/Bech32 round-trip vectors must be generated and
verified in Phase D before locking them into chain parameters.

## 3. Seeds, Peer Discovery, and Bootstrap Values

**Proposed:** launch with no DNS seeds and no fixed seeds.

- `vSeeds`: empty initially.
- `vFixedSeeds`: empty initially (do not reuse upstream `chainparamsseeds.h`).
- No seed hostnames/operators are invented or claimed to exist. Domain names
  and operator consent must be real and approved before adding any seed.
- Peer bootstrapping at launch uses operator-provided seed nodes via
  `-seednode=` or `-addnode=` configuration. A public DNS seed and generated
  fixed-seed list can be added later after real infrastructure exists and the
  owner approves it.
- `nMinimumChainWork`: propose `0` at launch (no invented chainwork).
- `defaultAssumeValid`: propose empty/null at launch (no assumed-valid block).
- `m_assumeutxo_data`: empty at launch.
- `chainTxData`: zero/placeholder values until real chain statistics exist.
- `fDefaultConsistencyChecks = false`, `m_is_mockable_chain = false`.
- Consensus difficulty flags: `fPowAllowMinDifficultyBlocks = false`,
  `fPowNoRetargeting = false`, `enforce_BIP94 = false` for mainnet ASERT.
- `nPruneAfterHeight`: proposed 100,000 (same shape as upstream mainnet; owner
  approval required if changed).
- `m_assumed_blockchain_size` / `m_assumed_chain_state_size`: proposed initial
  small values for a new chain (exact values **Unresolved**; no fake historical
  size data).
- Deployments: mainnet `vDeployments` entries inactive for v1 (no BIP9
  activation campaign); exact construction to be verified in Phase D.

Bootstrap constants must never be copied from Bitcoin. They must come from
real FAIRBIT chain data after launch, with owner approval.

## 4. Test-Network Parameters (Proposal Outline)

If a FAIRBIT testnet or regtest chain is implemented under Option 1:

- Use distinct magic, ports, datadir, and prefixes from FAIRBIT mainnet and
  from every Bitcoin network.
- Do not reuse Bitcoin testnet/regtest magic (`0b110907`, `1c163f28`,
  `fabfb5da`), ports (`18333`, `48333`, `18443`, `18444`), or HRPs (`tb`,
  `bcrt`).
- Proposed test chain names/values are **Unresolved** in Phase C. A future
  Phase D design should pick values with the same collision-check process.
- For functional tests, a deterministic regression-style chain with fixed
  difficulty (`fPowNoRetargeting = true`) is proposed, plus separate ASERT
  functional tests with real ASERT difficulty. The exact test chain layout is
  **Unresolved**.
- No test-network identity values are finalized in Phase C.

## 5. Source Touchpoints for Phase D (Reference Only)

These locations were inspected in Phase B and are listed for planning; no
changes were made in Phase C:

- `src/util/chaintype.h`, `src/util/chaintype.cpp`: add FAIRBIT chain type(s)
  and string conversion.
- `src/common/args.cpp`: chain argument handling.
- `src/chainparamsbase.cpp`: RPC port and data directory.
- `src/kernel/chainparams.cpp`: FAIRBIT `CChainParams` definition, genesis,
  magic, ports, prefixes, seeds, deployment heights, bootstrap values,
  `GetNetworkForMagic()`.
- `src/chainparams.cpp` / `src/chainparams.h`: construction switch.
- `src/bitcoin-cli.cpp`, `src/bitcoin-util.cpp`, GUI and test switches over
  `ChainType`.
- `src/wallet/wallet.cpp`, `src/wallet/dump.cpp`, `src/key_io.cpp` for
  identity strings and network-specific behavior (wallet dump magic change
  requires explicit approval because it changes wallet file compatibility).
- `src/chainparamsseeds.h`: only add FAIRBIT seeds if real ones are approved.
- `CMakeLists.txt` / build identity strings for binary names, version, and
  user agent, preserving upstream copyright/license notices.

## 6. Owner Approval Required

1. Architecture option (Recommended: Option 1, new FAIRBIT chain type with
   FAIRBIT default for FAIRBIT binaries).
2. Every proposed mainnet identity value: magic, ports, datadir, config file,
   binary names, user agent, Base58 prefixes, Bech32 HRP, extended key prefixes.
3. BIP44 coin type and wallet derivation policy.
4. Seed strategy (Recommended: empty at launch; operator seed nodes only), and
   any future real DNS/fixed seed infrastructure.
5. Launch chainwork, assume-valid, assume-UTXO, and chain-size metadata values.
6. Testnet/regtest chain identity and test difficulty policy.
7. Wallet identity/string changes and any compatibility aliases.
