#pragma once
// Inline helpers shared by several CDAC_Modifier modifier-function handlers (worker h1, 2026-11-28).
// Include after include/dac_modifier_events.h. Game recipe: 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "dac_modifier_events.h"

// guess: inline health-percentage accessor of a unit (most likely a CDAC_NPC member). The same sequence
//        `GetMaxHealth(); max(.., 1); (int64)m_iHealth * 100 / max` is expanded in server.dll 0x246fe0
//        (GoldOnLastHitHat), 0x26b500 (Hand_Of_Midas) and 0x277680 (MaskOfDeathBuff); the divisor is zero-extended
//        (`mov ecx,eax` before `idiv rcx`), i.e. unsigned.
// src: schema CBaseEntity::m_iHealth (+0x200), CBaseEntity::GetMaxHealth (slot 164)
inline int GetHealthPercent(CDAC_NPC* pUnit)
{
    int nMaxHealth = pUnit->GetMaxHealth();
    uint32_t nDivisor = (uint32_t)((nMaxHealth < 1) ? 1 : nMaxHealth);
    return (int)((int64_t)pUnit->m_iHealth * 100 / nDivisor);
}

// src: Source SDK public/mathlib/mathlib.h RemapVal (expanded in server.dll 0x1313b0: `ucomiss A,B` equal case
//      `val >= B ? D : C`, else `C + (D - C) * (val - A) / (B - A)`)
inline float RemapVal(float val, float A, float B, float C, float D)
{
    if (A == B)
        return val >= B ? D : C;
    return C + (D - C) * (val - A) / (B - A);
}

// ---- Unit search around a point (server.dll:0xcb2d0, 1,0xx B; assert strings "FindUnitsInCellRange",
//      "nCellRange <= DAC_BOARD_CELL_NUM"). Returns the vector BY VALUE: rcx = hidden result, edx = team, r8 = &origin,
//      r9d = cell range, then four ints on the stack; every caller destroys the result inline
//      (~CUtlVector -> Purge, then ~CUtlMemory -> Purge).
// guess: parameter names of the three ints (target team / type / flags as in the Dota FindUnitsInRadius filters; callers
//        pass 2, 0x37, 0x4000010) and of the last int (read as a dword and passed on; callers pass 0).
// src: str "FindUnitsInCellRange" (server.dll:0xd20eb8)
// The last parameter is the enum EUnitFindOrder (macOS build signature; recorded row server.dll:0xcb2d0
// `...HHHHW4EUnitFindOrder@@@Z`, work/src/tus/dac_unit_search.cpp): the one declaration lives in dac_unit_search.h.
#include "dac_unit_search.h"
