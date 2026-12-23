# FAIRBIT — Phase D.1 Remaining Blockers

**Date:** 2026-12-17
**Branch:** `fairbit`
**Baseline HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Status:** Monetary foundation implemented. Phase 4 chain selection stopped at
the owner-approval identity boundary.

## 1. Owner Decisions Required Before a FAIRBIT Chain Can Exist

The Phase D.1 authorization forbids inventing production network identity. The
following remain unapproved and block `ChainType::FAIRBIT`,
`CreateChainParams()`, `CreateBaseChainParams()`, kernel chain parameters,
startup selection and all FAIRBIT integration tests:

1. Production genesis block contents and hash.
2. P2P network magic bytes.
3. P2P and RPC ports.
4. Base58 address prefixes and Bech32 HRP.
5. Extended-key prefixes and BIP44 coin type.
6. DNS seeds, fixed seeds and bootstrap nodes.
7. Whether a separate FAIRBIT regtest/test chain is required and its exact
   non-production identity.
8. Whether FAIRBIT becomes a default chain for branded binaries; currently
   Bitcoin `main` remains default.
9. User-agent string and any other chain-identity strings.
10. Activation/deployment rules and any other non-monetary consensus values.

No placeholder, synthetic production identity or Bitcoin genesis reuse was
introduced. `-chain=fairbit` is not enabled because it would require these
values.

## 2. Not Implemented Because of the Phase 4 Stop Condition

- `ChainType::FAIRBIT` and `ChainType::FAIRBIT_REGTEST`.
- FAIRBIT `CChainParams` construction and explicit FAIRBIT monetary field
  assignment in production chain parameters.
- `CreateBaseChainParams()`, startup/prebuilt parameter lists, CLI/utility/kernel
  chain switches, chainstate selection and magic/network mappings for FAIRBIT.
- FAIRBIT-specific functional tests, mining template integration tests,
  mempool/block integration tests, reorg across era boundary, snapshot loading
  and index accounting under an actual FAIRBIT chain.
- FAIRBIT RPC/wallet integration tests with a selected FAIRBIT chain.

The monetary rules layer is tested independently by constructing
`Consensus::Params`/`MonetaryRules` with explicit FAIRBIT values. This does not
claim that a FAIRBIT node can start yet.

## 3. Remaining Non-Consensus and Future Scope

- **IPC:** build has `ENABLE_IPC=OFF`. `src/ipc/test/ipc_tests.cpp` still has a
  `static_assert` tying the capnp constant to global `MAX_MONEY`. If IPC is
  enabled for FAIRBIT, the IPC schema/API needs a separate chain-aware decision.
- **GUI:** build has `BUILD_GUI=OFF`. GUI source call sites were updated to pass
  selected-chain maximums, but they were not compiled or tested in this phase.
- **Offline `bitcoin-tx` tool:** local amount parsing keeps Bitcoin's
  `MoneyRange()` because the tool has no chain selection; document or extend if
  FAIRBIT offline values above 21,000,000 FBT are required.
- **Compatibility overloads:** single-argument `AmountFromValue()` and
  `ParseMoney()` retain Bitcoin's 21,000,000 limit for legacy, test and offline
  callers. Chain-aware RPC callers use explicit maximums. Future FAIRBIT wallet
  configuration parsing may need explicit chain max passed through all wallet
  argument parsing.
- **Networking fee filter:** `net_processing.cpp` keeps `MAX_MONEY` as a
  non-consensus fee-filter protocol cap. This is not a coin amount limit and
  does not reject valid FAIRBIT outputs, but a full FAIRBIT fee-policy audit is
  still recommended.
- **Fee-rate and fee-policy boundary tests:** fee rate multiplication and
  `FeeFrac` overflow behavior at the 210,000,000 FBT range were not changed or
  fully tested; they are non-consensus policy.
- **Fuzz targets:** source call sites were updated to explicit Bitcoin rules,
  but the fuzz binary was not built in this configuration. No FAIRBIT fuzz
  target exists.
- **Chain parameter validation call:** `MonetaryRules::IsValid()` is provided
  and compile-time checked for defaults, and `GetSubsidy()` guards invalid
  intervals, but no FAIRBIT chain constructor exists yet to call it during
  chain creation. FAIRBIT chain parameter construction must assert/reject
  invalid rules when added.
- **Snapshot/assumeutxo and index integration:** code paths now accept chain
  rules in source (`PopulateAndValidateSnapshot()`, `coinstatsindex` subsidy),
  but production FAIRBIT snapshot metadata and chain-param entries are blocked
  by ownership decisions above.
- **Full functional tests:** not run for FAIRBIT because no FAIRBIT chain can
  be selected. Existing Bitcoin unit suites were run as regression coverage.

## 4. Explicitly Not Started

- ASERT or any difficulty adjustment changes.
- Genesis generation or constants.
- Network identity, magic, ports, seeds, address prefixes or BIP44 coin type.
- Activation/deployment rules.
- Any default-chain change.
- Any commit, push, stage, amend or rebase.
