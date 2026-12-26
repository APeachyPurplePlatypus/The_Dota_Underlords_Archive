// game/server/dac/dac_modifier_manager.cpp: CDAC_ModifierManager status type collector.
// src: guess - CDAC_ModifierManager_GetModifierStatusTypes (server.dll:0x2a8440, 377 B, 3 chunks);
//      populates vecOut with the unique GetModifierStatusType() values of active modifiers.
#include "source2/server_dac_underlord_thinker.h"

static inline CDAC_Modifier* GetModifier(CDAC_ModifierManager* pManager, int nIndex, bool bIncludeMarkedForDeletion)
{
    if (!pManager->m_modifierlist.IsValidIndex(nIndex))
        return nullptr;
    CDAC_Modifier* pModifier = static_cast<CDAC_Modifier*>(pManager->m_modifierlist[nIndex]);
    if (pModifier && pModifier->m_bMarkedForDeletion && !bIncludeMarkedForDeletion)
        return nullptr;
    return pModifier;
}

void CDAC_ModifierManager_GetModifierStatusTypes(CDAC_ModifierManager* pManager, CUtlVector<int>& vecOut)
{
    vecOut.RemoveAll();
    for (int i = 0; i < pManager->m_modifierlist.Count(); ++i) {
        CDAC_Modifier* pModifier = GetModifier(pManager, i, false);
        if (pModifier) {
            int nStatusType = pModifier->GetModifierStatusType();
            if (vecOut.Find(nStatusType) < 0) {
                vecOut.AddToTail(nStatusType);
            }
        }
    }
}
