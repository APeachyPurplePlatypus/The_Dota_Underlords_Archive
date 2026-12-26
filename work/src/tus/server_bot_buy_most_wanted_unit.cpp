// src: disasm; schema CDAC_PB_Bot2; called by server.dll:0x2e42e0 when the bench is full
// One-member link: the object build stores m_bNeedsUnitRemap before it loads the offset of the guard epoch, shipped after it.
#include "source2/server_dac_gamerules_w20.h"

#include "source2/dac_definitions.h"
#include "source2/server_dac_pb_bot2.h"
#include "source2/tier0/basetypes.h"
#include "source2/tier1/utlvector.h"

static int32_t UnitPowerLevel(const DACUnitDef* pUnitDef) {
    return pUnitDef->m_nPowerLevel != 0 ? pUnitDef->m_nPowerLevel : pUnitDef->m_nDraftTier;
}

// guess: name. src: server.dll:0x1299da8, one static for all functions that expand it
inline const DACBoardPosition_t& InvalidBoardPosition() {
    static const DACBoardPosition_t s_InvalidPosition(-1, -1);
    return s_InvalidPosition;
}

// server.dll:0x2e85b0 (452 B)
void CDAC_PB_Bot2::BuyMostWantedUnit(const CUtlVector<DACBotShopUnit_t>& vecUnits) {
    const CDACPlayerState* pPlayer = g_pDACGameRules->GetPlayerState(PlayerSlot_t{ m_unPlayerSlot });
    DACBotShopUnit_t best;
    if (m_vecUnitIDs.Count() > 0) {
        int nBestIndex = 99;
        for (DACBotShopUnit_t unit : vecUnits) {
            const int nIndex = m_vecUnitIDs.Find(unit.m_pUnitDef->m_nID);
            if (nIndex < nBestIndex)
                best = unit;
            nBestIndex = Min(nIndex, nBestIndex);
        }
    } else {
        int nBestPowerLevel = -1;
        for (DACBotShopUnit_t unit : vecUnits) {
            const int nPowerLevel = UnitPowerLevel(unit.m_pUnitDef);
            if (nPowerLevel > nBestPowerLevel)
                best = unit;
            nBestPowerLevel = Max(nPowerLevel, nBestPowerLevel);
        }
    }
    m_bNeedsUnitRemap = true;
    g_pDACGameRules->BuyUnit(m_unPlayerSlot, best.m_nShopIndex, pPlayer->m_unShopGenerationID, InvalidBoardPosition());
    ++m_nUnitsBoughtThisRound;
}
