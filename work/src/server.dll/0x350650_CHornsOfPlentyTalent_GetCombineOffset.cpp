// src: RTTI CHornsOfPlentyTalent, slot 10 of its vtable; str "combine_offset", "keyword" (LoadKV server.dll:0x350590)
#include "source2/dac_definitions.h"
#include "source2/dac_unit_state.h"
#include "source2/server_dac_talent_horns_of_plenty.h"
#include "source2/server_gamemodes.h"

// guess: name; the only rank whose units combine earlier
static const int k_nCombineOffsetRank = 1;

// server.dll:0x350650 (233 B)
int32_t CHornsOfPlentyTalent::GetCombineOffset(const CDACUnitState* pUnitState, int nRank)
{
    if (nRank != k_nCombineOffsetRank)
        return 0;
    const bool bHasKeyword = pUnitState->m_pPlayerState->GetUnitKeywords(pUnitState->m_nEntIndex, pUnitState->m_pUnitDef->m_vecKeywords)
                                 .HasElement(static_cast<EUnitKeyword>(m_nSynergyKeyword));
    if (bHasKeyword)
        return m_nCombineOffset;
    return 0;
}
