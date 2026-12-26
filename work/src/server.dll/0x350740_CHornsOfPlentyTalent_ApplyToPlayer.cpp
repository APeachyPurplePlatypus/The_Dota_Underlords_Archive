// src: RTTI (.?AVCHornsOfPlentyTalent@@ in server.dll, caller CHornsOfPlentyTalent::Init 0x350600 -> 0x350740);
//      schema (CDACPlayerState::m_vecShopUnits, CDACShopUnitState::m_pUnitDef, m_nGoldCost).
// Reconstructed CHornsOfPlentyTalent::ApplyToPlayer (server.dll:0x350740, 200 B).

#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_dac_talent_horns_of_plenty.h"

void CHornsOfPlentyTalent::ApplyToPlayer()
{
    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerStateForModify(m_nPlayerSlot);
    for (int i = 0; i < pPlayerState->m_vecShopUnits.Count(); ++i)
    {
        CDACShopUnitState& shopUnit = pPlayerState->m_vecShopUnits[i];
        if (!shopUnit.m_pUnitDef)
            continue;

        int32_t nKeyword = m_nSynergyKeyword;
        if (shopUnit.m_pUnitDef->m_vecKeywords.HasElement(nKeyword))
        {
            if (m_nIncreaseAmount != 0)
            {
                int nNewCost = shopUnit.m_nGoldCost + m_nIncreaseAmount;
                if (nNewCost < 0)
                    nNewCost = 0;
                shopUnit.m_nGoldCost = nNewCost;
            }
        }
    }
}
