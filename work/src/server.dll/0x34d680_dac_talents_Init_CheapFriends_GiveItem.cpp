// Talents whose Init override changes the owning player's state
// src: RTTI .?AVCCheapFriendsAndFamilyDiscountTalent@@, .?AVCGiveItemTalent@@ (slot 3 of CDAC_Talent); str "itemName"
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_dac_talent.h"
#include "../../include/source2/tier1/keyvalues.h"
#include "../../include/source2/tier0/basetypes.h"

// server.dll:0x34d680. The first unit of the player's shop costs m_nDiscount less (never below zero).
void CCheapFriendsAndFamilyDiscountTalent::Init(PlayerSlot_t unPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef)
{
    CDAC_Talent::Init(unPlayerSlot, pDef);

    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerStateForModify(m_nPlayerSlot);
    if (pPlayerState->m_vecShopUnits.Count() > 0) {
        pPlayerState->m_vecShopUnits[0].m_nGoldCost = Max(0, pPlayerState->m_vecShopUnits[0].m_nGoldCost - m_nDiscount);
    }
}

// server.dll:0x34dd70. Gives the player the item the talent's "itemName" key names.
void CGiveItemTalent::Init(PlayerSlot_t unPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef)
{
    CDAC_Talent::Init(unPlayerSlot, pDef);

    const char* pszItemName = m_pTalentKV->GetString("itemName", "");
    const DACItemDef* pItemDef = g_pDACGameManager->FindItemDefinitionByName(pszItemName);
    if (!pItemDef)
        return;

    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerStateForModify(unPlayerSlot);
    pPlayerState->FUN_329970(pItemDef->m_nID);
}
