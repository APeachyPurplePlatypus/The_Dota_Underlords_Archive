// server.dll 0x21ff10 (637 B)
// src: RTTI .?AVCDAC_GM_Tutorial@@ (vtable slot 41); str "unitName"; schema CDACPlayerState / CDACShopUnitState.
// guess: method name. Replaces the player's shop slots with the scripted units in m_pShopOverride.
#include "../../include/source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // Vector / QAngle / Color come from the entity headers above
#include "../../include/source2/tier1/kv3.h"

bool CDAC_GM_Tutorial::GetShopOverride(CDACPlayerState* pPlayer)
{
    if (!m_pShopOverride) {
        return false;
    }
    for (int i = 0; i < pPlayer->m_vecShopUnits.Count(); ++i) {
        CDACShopUnitState& shopUnit = pPlayer->m_vecShopUnits[i];
        shopUnit = CDACShopUnitState();
        const DACUnitDef* pUnitDef = nullptr;
        if (i < m_pShopOverride->GetArrayElementCount()) {
            KeyValues3* pEntry = m_pShopOverride->GetArrayElementChecked(i);
            if (pEntry) {
                const char* pszUnitName = pEntry->GetMemberStringRaw(CKV3MemberName(0x200fa664, "unitName"), "");
                pUnitDef = g_pDACGameManager->FindUnitDefinitionByName(pszUnitName);
            }
        }
        if (pUnitDef) {
            shopUnit.m_pUnitDef = pUnitDef;
            shopUnit.m_nGoldCost = pUnitDef->m_nGoldCost;
            CUtlVector<EUnitKeyword> vecKeywords = pPlayer->GetUnitKeywords(-1, pUnitDef->m_vecKeywords);
            shopUnit.m_vecKeywords.AddVectorToTail(vecKeywords);
        }
    }
    for (CDACShopUnitState& shopUnit : pPlayer->m_vecShopUnits) {
        shopUnit.m_nGoldCost = 0;
        if (shopUnit.m_pUnitDef) {
            shopUnit.m_nGoldCost = shopUnit.m_pUnitDef->m_nGoldCost + pPlayer->m_nShopCostDelta;
        }
    }
    ++pPlayer->m_unShopGenerationID;
    return true;
}
