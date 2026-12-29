#include "source2/client_dac_npc.h"
#include "source2/client_modifier_names.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_modifier_data.h"
#include "source2/interfaces/ianimationsystem.h"

// src: guess - per-level selection as in GetProjectileModel (client.dll:0x627490).
static const CUtlString& GetActivityForLevel(const CUtlVector<CUtlString>& activities, int nLevel) {
    int nIndex = nLevel - 1;
    if (nIndex >= activities.Count() - 1)
        nIndex = activities.Count() - 1;
    if (nIndex < 0)
        return activities[0];
    return activities[nIndex];
}

static int GetPriorityForLevel(const CUtlVector<int>& priorities, int nLevel) {
    int nIndex = nLevel - 1;
    if (!priorities.Count())
        return 0;
    if (nIndex >= priorities.Count() - 1)
        nIndex = priorities.Count() - 1;
    if (nIndex < 0)
        return priorities[0];
    return priorities[nIndex];
}

// src: guess - client.dll:0x627250. The last valid activity wins ties in priority.
int32_t C_DAC_NPC::GetModifierActivity() {
    int nBestPriority = -1;
    int nBestActivity = -1;
    for (const C_DAC_NPC_Modifier_t* pModifier : m_vecModifiers) {
        const char* pszModifier = GetModifierName(pModifier->m_nModifierNameID);
        const DAC_ModifierData_t* pData = g_pDACGameManager->FindModifierDefinitionByName(pszModifier);
        if (!pData)
            continue;

        const auto& activities = pData->m_vecActivityOverride;
        const char* pszActivity = !activities.Count() ? "ACT_INVALID"
            : GetActivityForLevel(activities, pModifier->m_nLevel).Get();
        int nActivity = !g_pAnimationSystem ? -1 : g_pAnimationSystem->LookupActivity(pszActivity);
        int nPriority = GetPriorityForLevel(pData->m_vecPriority, pModifier->m_nLevel);
        if (nPriority >= nBestPriority && nActivity != -1) {
            nBestActivity = nActivity;
            nBestPriority = nPriority;
        }
    }
    return nBestActivity;
}
