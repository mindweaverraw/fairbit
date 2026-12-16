# FAIRBIT — Verified Baseline

**Status:** Verified repository baseline. This document records only facts checked
against the repository or supplied as verified baseline evidence. It does not
approve any FAIRBIT consensus rule.

**Date of verification:** 2026-12-16

## 1. Project Identity (Proposed)

| Item | Value | Status |
|---|---|---|
| Name | FAIRBIT | Proposed |
| Ticker | FBT | Proposed |
| Repository | https://github.com/mindweaverraw/fairbit | Established |
| Primary branch | `fairbit` | Established |
| Upstream foundation | Bitcoin Core v32.1 | Verified |
| Project owner | Mindweaver RAW | Established |

No FAIRBIT consensus changes have been implemented at this baseline. The source
tree is unchanged from Bitcoin Core v32.1.

## 2. Repository State

Checked in WSL2 Ubuntu 24.04 at `/home/fairbitdev/projects/fairbit` on 2026-12-16.

| Item | Verified value |
|---|---|
| Current branch | `fairbit` (tracks `origin/fairbit`) |
| HEAD commit | `f0de87f040621468b956f01f526a43a010310501` |
| HEAD subject | `Merge bitcoin/bitcoin#36658: [32.x] Finalise 32.1` |
| HEAD commit date | 2026-10-26 18:57:47 +0100 |
| Local tag at HEAD | `v32.1` (annotated tag object `94f59fa45ea443882655625f4a647608274453e2`, matching the upstream `v32.1` tag ref) |
| `git describe --tags --always --dirty` | `v32.1` |
| History depth at HEAD | 50657 commits |
| Working tree before Phase A commit | Clean except untracked `fairbit-docs/` |

Remotes:

| Remote | URL | Purpose |
|---|---|---|
| `origin` | `https://github.com/mindweaverraw/fairbit.git` | FAIRBIT project repository |
| `upstream` | `https://github.com/bitcoin/bitcoin.git` | Bitcoin Core upstream |

The baseline commit equals the upstream `v32.1` tag commit. Per the supplied
baseline record, the upstream tag signature was verified with signer Michael
Ford and primary fingerprint
`E777299FC265DD04793070EB944D35F9AC3DB76A`. This signature check was not
repeated during the Phase A repository inspection.

## 3. Build Environment

| Tool | Verified version |
|---|---|
| OS | Ubuntu 24.04 under WSL2 |
| C/C++ compiler | GCC/G++ 13.3.0 (`g++ (Ubuntu 13.3.0-6ubuntu2~24.04.2) 13.3.0`) |
| CMake | 3.28.3 |
| Python | 3.12.3 |
| Boost | 1.83.0 (from CMake cache) |
| SQLite | 3.45.1 (from CMake cache) |

## 4. Build Configuration and Output

Build directory: `build/` (ignored by Git; present in the workspace).

CMake configuration in `build/CMakeCache.txt`:

| Option | Value |
|---|---|
| `CMAKE_BUILD_TYPE` | `RelWithDebInfo` |
| `BUILD_GUI` | `OFF` |
| `ENABLE_IPC` | `OFF` |
| `ENABLE_WALLET` | `ON` |
| `BUILD_TESTS` | `ON` |
| `BUILD_DAEMON` | `ON` |
| `BUILD_CLI` | `ON` |
| `BUILD_TX` | `ON` |
| `BUILD_UTIL` | `ON` |
| `BUILD_WALLET_TOOL` | `ON` |
| `BUILD_BENCH` | `OFF` |
| `BUILD_FUZZ_BINARY` | `OFF` |
| `CMAKE_PROJECT_VERSION` | `32.1.0` |

Configure command recorded for this build:

```bash
cmake -B build -DBUILD_GUI=OFF -DENABLE_IPC=OFF
```

Build command recorded for this build:

```bash
cmake --build build -j2
```

Built binaries verified in `build/bin/`:

- `bitcoind`
- `bitcoin-cli`
- `bitcoin-tx`
- `bitcoin-util`
- `bitcoin-wallet`
- `bitcoin`
- `test_bitcoin`

Version checks run during Phase A:

```text
./build/bin/bitcoind --version
Bitcoin Core daemon version v32.1 bitcoind

./build/bin/bitcoin-cli --version
Bitcoin Core RPC client version v32.1
```

## 5. Test Baseline

Test discovery run during Phase A:

```bash
ctest --test-dir build -N
```

Result: **374 tests discovered**.

Supplied verified baseline run (`ctest --test-dir build --output-on-failure`):

| Item | Result |
|---|---|
| Tests discovered | 374 |
| Passed | 100% |
| Failures | 0 |
| Skipped | 1 (`script_assets_tests`) |
| Total runtime | Approximately 342 seconds |

The full test suite was not re-run during Phase A because the source tree has
not changed since the recorded baseline run. This result confirms that the
unmodified Bitcoin Core v32.1 baseline builds and passes its own test suite. It
does not validate any future FAIRBIT consensus changes.

## 6. Documentation Baseline

| Path | Status |
|---|---|
| `doc/` (upstream Bitcoin Core docs) | Present, unmodified. Do not overwrite. |
| `fairbit-docs/` | Created for FAIRBIT-specific documentation. |
| `fairbit-docs/BASELINE.md` | This document. |

## 7. Scope of Phase A

Phase A only inspected the repository and documented the verified baseline. No
Bitcoin Core source files were modified. No consensus parameters were approved
or implemented.
