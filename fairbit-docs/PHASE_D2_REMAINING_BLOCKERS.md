# FAIRBIT — Phase D.2 Remaining Blockers

**Date:** 2026-12-17
**Branch:** `fairbit`
**Baseline HEAD:** `f0ab1465925dae3a0bac3953e0a67793571cd4d0`
**Status:** Isolated provisional testnet/regtest implemented. Not production
mainnet ready.

## 1. Production Mainnet Identity (Deliberately Not Implemented)

Phase D.2 implements only isolated Fairbit testnet and regtest identities.
The following production decisions remain open and block a production mainnet
network:

1. Production genesis block contents, timestamp, proof-of-work target, and
   finalized hash.
2. Production P2P magic bytes, P2P/RPC ports, and network message identity.
3. Production Base58/WIF/extended-key prefixes, Bech32 HRP, and BIP44 coin type.
4. Public DNS seeds, fixed seeds, bootstrap nodes, and peer discovery policy.
5. Production difficulty algorithm (ASERT or other), parameters, and activation
   rules; testnet currently uses Bitcoin-style retargeting and regtest uses no
   retargeting.
6. Production activation/deployment schedule and any production consensus
   values beyond the provisional monetary schedule.
7. Production checkpoints, assumevalid, minimum chainwork, snapshot metadata,
   and release/version policy.
8. Whether Fairbit becomes the default chain for branded binaries; today
   Bitcoin mainnet remains the default.
9. Production subsidy schedule approval: the 500 FBT / 210,000-block schedule
   is provisional test-network configuration and needs explicit production
   approval or replacement.

No production mainnet parameters were invented, and no production launch is
claimed.

## 2. Non-Consensus and Build Gaps

- **GUI:** `BUILD_GUI=OFF` in the configured build. Qt chain-switch and GUI
  source changes were not compiled or tested in this phase.
- **IPC:** `ENABLE_IPC=OFF`. The IPC test static assertion tied to global
  `MAX_MONEY` remains; a chain-aware IPC schema decision is needed before
  Fairbit values above Bitcoin's limit can cross IPC.
- **Fuzz targets:** not built or run. Existing fuzz call sites compile against
  the D.1 signatures where built in prior phases, but no Fairbit fuzz target
  exists.
- **Offline `bitcoin-tx`:** local amount parsing keeps Bitcoin's
  21,000,000 limit because the tool has no chain selection.
- **Compatibility parsing:** single-argument `AmountFromValue()` and
  `ParseMoney()` retain Bitcoin's 21,000,000 limit. Wallet fee-config parsing
  still needs a chain-aware audit.
- **Fee policy:** networking fee-filter cap remains a non-consensus Bitcoin
  `MAX_MONEY` constant. Fee-rate/fee-fraction arithmetic at the 210,000,000
  FBT range has not received a dedicated policy audit.
- **Wallet descriptor/import paths:** upstream deterministic test-wallet keys
  use Bitcoin prefixes and are invalid on Fairbit; functional tests create
  wallets directly. Production wallet backup/restore, hardware-wallet, and
  external signer compatibility are unverified.
- **GUI/CLI branding:** Qt application names and chain switches were updated in
  source but not visually or interactively verified.

## 3. Test Coverage Limits

- No long-running multi-node sync, public testnet bootstrap, or network
  interoperability test exists; both Fairbit test networks are isolated and
  have no public seeds.
- No Fairbit-era boundary reorganisation/mining test spans a 210,000-block
  halving boundary; the schedule is verified by exact unit vectors and
  height-endpoint checks, and functional reorg/no-retargeting tests cover local
  behavior only.
- No snapshot/assumeutxo integration test exists for Fairbit (none are
  configured).
- Full CTest results and functional test scope are recorded in
  `PHASE_D2_TEST_RESULTS.md`.
- No external security audit or production readiness review was performed.

## 4. Support and Security Channels

- `README.md` states that no verified Fairbit security reporting channel is
  configured. A real disclosure address/process must be established before any
  public deployment.
- Upstream Bitcoin Core attribution and MIT license are retained in `README.md`
  and the repository license.
- No release binaries, reproducible-build attestations, signed tags, or
  production deployment process were created.

## 5. Git and Process Constraints

- All changes remain uncommitted and unstaged. No branch switch, commit,
  amend, push, reset, clean, stash, rebase, or deletion was performed.
- The exact final `git status --short`, `git diff --stat`, and
  `git diff --check` state is recorded in the final delivery response and
  `PHASE_D2_TEST_RESULTS.md`.
- Existing Phase B, C, D.0, and D.1 work was preserved.
