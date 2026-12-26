// src: host.dll loader keys "projectileName" (DAC_ModifierData_t +0xb8) and "projectile_model" (DACUnitDef +0x50); str "<none>"
#include "source2/client_dac_npc.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_modifier_data.h"
#include "source2/client_modifier_names.h"

// Entry of a per-level list for a 1-based level, clamped to the last entry. guess: name
inline const CUtlString& GetStringForLevel(const CUtlVector<CUtlString>& vecStrings, int nLevel) {
    int nIndex = nLevel - 1;
    if (vecStrings.Count() == 0)
        return CUtlString::GetEmptyString();
    nIndex = (nIndex < vecStrings.Count() - 1) ? nIndex : (vecStrings.Count() - 1);
    if (nIndex < 0)
        return vecStrings[0];
    return vecStrings[nIndex];
}

// src: guess - client.dll:0x627490 selects the first active projectile override.
const char* C_DAC_NPC::GetProjectileModel() {
    for (const C_DAC_NPC_Modifier_t* pModifier : m_vecModifiers) {
        const DAC_ModifierData_t* pModifierData = g_pDACGameManager->FindModifierDefinitionByName(GetModifierName(pModifier->m_nModifierNameID));
        if (!pModifierData)
            continue;
        const CUtlString& strProjectile = GetStringForLevel(pModifierData->m_vecProjectileName, pModifier->m_nLevel);
        if (!strProjectile.IsEmpty())
            return strProjectile.Get();
    }
    return m_pUnitDef->m_strProjectileModel.Get();
}
