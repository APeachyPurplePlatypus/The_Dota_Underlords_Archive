// server.dll 0x220190 (427 B)
// src: RTTI .?AVCDAC_GM_Tutorial@@ (vtable slot 42); str "itemName"; schema DACItemChoiceReward(_Choice).
// guess: method name. The tutorial replaces the offered item choices by the first three valid entries of its scripted
// KV3 array.
#include "../../include/source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // Vector / QAngle / Color come from the entity headers above
#include "../../include/source2/tier1/kv3.h"

void CDAC_GM_Tutorial::GetItemChoiceOverride(DACItemChoiceReward* pReward)
{
    if (!m_pItemChoiceOverride) {
        return;
    }
    pReward->m_vecChoices.RemoveAll();
    int nChoices = 0;
    for (int i = 0; i < m_pItemChoiceOverride->GetArrayElementCount(); ++i) {
        if (nChoices >= 3) {
            break;
        }
        KeyValues3* pEntry = m_pItemChoiceOverride->GetArrayElementChecked(i);
        if (!pEntry) {
            continue;
        }
        const char* pszItemName = pEntry->GetMemberStringRaw(CKV3MemberName(0x970ec242, "itemName"), "");
        const DACItemDef* pItem = g_pDACGameManager->FindItemDefinitionByName(pszItemName);
        if (!pItem) {
            continue;
        }
        ++nChoices;
        DACItemChoiceReward_Choice choice;
        choice.m_unItemID.m_Value = pItem->m_nID;
        choice.m_bAvailable = true;
        pReward->m_vecChoices.AddToTail(choice);
    }
}
