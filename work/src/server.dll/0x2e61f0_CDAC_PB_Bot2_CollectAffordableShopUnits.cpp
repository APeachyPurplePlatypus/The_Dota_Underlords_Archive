// src: disasm; schema CDAC_PB_Bot2 and CDACPlayerState (m_vecShopUnits, m_nGold); called by server.dll:0x2e3e70, which compares the
// result with m_nLowestPowerLevel.
#include "source2/server_dac_gamerules_w20.h"

#include "source2/dac_definitions.h"
#include "source2/server_dac_pb_bot2.h"
#include "source2/tier1/utlvector.h"

static int32_t UnitPowerLevel(const DACUnitDef* pUnitDef) {
    return pUnitDef->m_nPowerLevel != 0 ? pUnitDef->m_nPowerLevel : pUnitDef->m_nDraftTier;
}

static CUtlVector<DACBotShopUnit_t> ShopUnitsOf(const CDACPlayerState* pPlayer) {
    CUtlVector<DACBotShopUnit_t> vecUnits;
    for (int i = 0; i < pPlayer->m_vecShopUnits.Count(); ++i) {
        if (const DACUnitDef* pUnitDef = pPlayer->m_vecShopUnits[i].m_pUnitDef)
            vecUnits.AddToTail(DACBotShopUnit_t{ i, pUnitDef });
    }
    return vecUnits;
}

// server.dll:0x2e61f0 (899 B)
int32_t CDAC_PB_Bot2::CollectAffordableShopUnits(CUtlVector<DACBotShopUnit_t>& vecAffordable) {
    const PlayerSlot_t unPlayerSlot{ m_unPlayerSlot };
    const int32_t nGold = g_pDACGameRules->GetPlayerState(unPlayerSlot)->m_nGold;
    int32_t nBestPowerLevel = 0;
    for (DACBotShopUnit_t unit : ShopUnitsOf(g_pDACGameRules->GetPlayerState(unPlayerSlot))) {
        if (!unit.m_pUnitDef || unit.m_nShopIndex < 0)
            continue;
        if (unit.m_pUnitDef->m_nGoldCost > nGold || unit.m_pUnitDef->m_nDraftTier > m_nMaxTier)
            continue;
        if (UnitPowerLevel(unit.m_pUnitDef) > nBestPowerLevel)
            nBestPowerLevel = UnitPowerLevel(unit.m_pUnitDef);
        vecAffordable.AddToTail(unit);
    }
    return nBestPowerLevel;
}
