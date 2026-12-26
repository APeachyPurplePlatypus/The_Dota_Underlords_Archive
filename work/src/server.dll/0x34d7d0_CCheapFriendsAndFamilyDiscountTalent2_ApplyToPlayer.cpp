// CCheapFriendsAndFamilyDiscountTalent2::ApplyToPlayer: discounts every shop unit by 1 gold and returns the last slot's unit to the pool.
// src: RTTI .?AVCCheapFriendsAndFamilyDiscountTalent2@@ (called by Init server.dll:0x34d780)
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_dac_talent.h"
#include "../../include/source2/tier0/basetypes.h"

// server.dll:0x34d7d0
void CCheapFriendsAndFamilyDiscountTalent2::ApplyToPlayer()
{
    CDACGameRules* pGameRules = g_pDACGameRules;
    CDACPlayerState* pPlayerState = pGameRules->GetPlayerStateForModify(m_nPlayerSlot);
    for (CDACShopUnitState& shopUnit : pPlayerState->m_vecShopUnits) {
        shopUnit.m_nGoldCost = Max(0, shopUnit.m_nGoldCost - 1);
    }

    CDACShopUnitState& lastUnit = pPlayerState->m_vecShopUnits[pPlayerState->m_vecShopUnits.Count() - 1];
    if (lastUnit.m_pUnitDef) {
        pGameRules->ReturnUnitsToPool(lastUnit.m_pUnitDef->m_nID, 1);
        lastUnit.m_pUnitDef = nullptr;
        lastUnit.m_nGoldCost = 0;
    }
}
