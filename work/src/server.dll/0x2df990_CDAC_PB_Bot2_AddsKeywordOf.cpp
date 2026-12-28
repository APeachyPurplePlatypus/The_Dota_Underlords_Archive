// src: disasm; schema CDAC_PB_Bot2 (m_unPlayerSlot); mac552 typeinfo "CDACPlayerState::GetUnitKeywords"
#include "source2/dac_definitions.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_dac_pb_bot2.h"

static const int k_nNoEntIndex = -1; // guess: name; the unit is not placed yet

// server.dll:0x2df990 (339 B)
bool CDAC_PB_Bot2::AddsKeywordOf(const DACUnitDef* pUnitDef, const CUtlVector<EUnitKeyword>& vecKeywords)
{
    // The slot is built anew, as in 0x1d86e0 and 0x216bc0: shipped reads it before the game rules pointer.
    CDACPlayerState* pPlayer = g_pDACGameRules->GetPlayerState(PlayerSlot_t{ m_unPlayerSlot.m_Data });
    for (int i = 0; i < vecKeywords.Count(); i++) {
        const bool bHasKeyword = pPlayer->GetUnitKeywords(k_nNoEntIndex, pUnitDef->m_vecKeywords).HasElement(vecKeywords[i]);
        if (bHasKeyword)
            return true;
    }
    return false;
}
