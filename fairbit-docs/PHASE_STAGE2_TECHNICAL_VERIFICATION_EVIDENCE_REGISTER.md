# FAIRBIT STAGE 2 — TECHNICAL VERIFICATION EVIDENCE REGISTER

Companion to PHASE_STAGE2_OWNER_DECISION_REGISTER.md.

## ASERT evidence
- Official vectors: BCHN qa-assets, 12 runs (run01..run12), 14,000 vectors total.
- Python reference (fairbit-docs/research/asert_reference.py) passes all 14,000 vectors (verified in this task, in-memory, no repo changes).
- Repository research script checks only 4 runs (1,3,5,8) = 29 sampled vectors. Partial. Full audit passes.
- C++ ASERT implementation: NOT IMPLEMENTED. No evidence.
- Independent Gate E2 review: NOT DONE.
- Overflow-safe arithmetic: NOT SPECIFIED/VERIFIED for C++.

## Genesis evidence
- Genesis construction helper: src/kernel/chainparams.cpp:37-56 (CreateGenesisBlock).
- Coinbase scriptSig limit: 2-100 bytes (src/consensus/tx_check.cpp:57).
- IsUnspendable: src/script/script.h:564-568; UTXO pruning: src/coins.cpp:82.
- nBits validation: src/pow.cpp:146-159 (DeriveTarget).
- Genesis freeze procedure (S2D-011): 7 gates defined. NOT EXECUTED. No genesis data generated.

## PoW evidence
- SHA-256d: src/primitives/block.cpp:14; src/hash.h:118-124.
- CheckProofOfWork: src/pow.cpp:133-138; DeriveTarget: src/pow.cpp:146-159; CheckProofOfWorkImpl: src/pow.cpp:161-170.
- Difficulty functions: src/pow.cpp:15-114.

## Chain type evidence
- No ChainType::FAIRBIT exists yet: src/util/chaintype.h:12-20.
- Provisional chains: src/kernel/chainparams.cpp:686-836.

## Monetary evidence
- Controlling records: PHASE_D4F, PHASE_D4H. Values: 100 FBT, 1,050,000 interval, 210M FBT max, Interpretation A, 60s.

## Verification gates (E1-E6, F1-F4)
See PHASE_STAGE2_OUTSTANDING_ITEMS_AND_CLOSURE_CHECKLIST.md for status. None marked passed without evidence.

## Rule
A gate is not passed because a report recommends it, describes a proposed test, or reports a result from a different implementation.
