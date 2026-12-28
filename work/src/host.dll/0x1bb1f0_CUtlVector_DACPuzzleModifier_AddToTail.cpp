// src: game/shared/dac/dac_defs.cpp (`host.dll:0x1bb1f0..0x1bb359`, 361 B, 1 chunk)
//      caller: host.dll:0x1b5590 (parses KV3 "modifier", "properties", "targets" into 40-byte entry and appends via AddToTail).
// Reconstructed Source 2 Translation Unit: CUtlVector<DACPuzzleModifierDef_t>::AddToTail.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, flags=["/Ob3", "/d2OptimizeMagicStatics-", "/fp:fast", "/Iwork/include"]).

#include <stddef.h>
#include <stdint.h>

#include "source2/modifier_target_filter.h"

struct KeyValues3;

// src: host.dll:0x1b5590, 0x1bb1f0 (40-byte puzzle modifier entry: modifier name, KV3 properties, target filter vector)
// guess: struct name DACPuzzleModifierDef_t
struct DACPuzzleModifierDef_t {
    const char* m_pszModifier;                        // +0x00
    KeyValues3* m_pProperties;                        // +0x08
    CUtlVector<ModifierTargetFilter_t> m_vecTargets;  // +0x10..+0x27
};
static_assert(sizeof(DACPuzzleModifierDef_t) == 0x28, "DACPuzzleModifierDef_t size");
static_assert(offsetof(DACPuzzleModifierDef_t, m_vecTargets) == 0x10, "DACPuzzleModifierDef_t::m_vecTargets");

template int CUtlVector<DACPuzzleModifierDef_t>::AddToTail(const DACPuzzleModifierDef_t&); // src: host.dll:0x1bb1f0 (361 B)
