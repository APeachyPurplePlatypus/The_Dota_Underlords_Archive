// src: RTTI .?AUDACPuzzleDef@@ : IDACGameDefinition (host.dll:0x1dfa70, 821 B, 7 chunks, base vtable 0x33d250);
//      host.dll:0x1bb360 (CUtlVector<DACPuzzleSetup*>::PurgeAndDeleteElements, 343 B, 5 chunks, exact-refs).
// Reconstructed Source 2 Translation Unit: implicit DACPuzzleDef virtual destructor and setup auto-purge helper.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, flags=["/Ob3", "/d2OptimizeMagicStatics-", "/fp:fast", "/Iwork/include", "/Iwork/vendor/protobuf-3.5.1/src", "/Iwork/protos/gen"]).

#include "source2/dac_puzzle_def.h"

inline IDACGameDefinition::~IDACGameDefinition() {}

// Follows existing 0x1ddab0_DACUnitDef_dtor.cpp / 0x1de7c0_DAC_BotPersonality_dtor.cpp idiom:
// shipped host.dll:0x1dfa70 skips the derived vtable store, proving ~DACPuzzleDef() is compiler-synthesized (implicit).
DACPuzzleDef* CreatePuzzleDef() {
    return new DACPuzzleDef();
}
