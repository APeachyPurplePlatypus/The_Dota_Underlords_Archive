// src: schema enum modifierfunction MODIFIER_PROPERTY_FORCE_ATTACK_TARGET; callee 0x2a6e50 collects the modifiers
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "0x2a6e50_CDAC_ModifierManager_CollectModifiersWithPositiveValue.cpp"
#include "include/gm1_dac_unit_def.h"

extern CModifierParams g_DefaultModifierParams; // src: server.dll:0x11efc50

// The callee is included with its body: only then the compiler knows that the list does not leave this function.
// server.dll:0x2bc160 (434 B). guess: name; most likely a CDAC_NPC member in the shipped source.
// The modifier with the highest priority decides, among equal ones the newest.
CDAC_NPC* DAC_GetForceAttackTarget(CDAC_NPC* pUnit)
{
    const DACUnitDef* pUnitDef = GetUnitDef(pUnit);
    if (!pUnitDef || !pUnitDef->m_bIncreasesKillCounts)
        return nullptr;
    CDAC_ModifierManager* pManager = pUnit->m_pModifierManager;
    if (!pManager || !pManager->HasFunctionHandlers(MODIFIER_PROPERTY_FORCE_ATTACK_TARGET))
        return nullptr;

    CUtlVector<CDAC_Modifier*> vecModifiers;
    pManager->CollectModifiersWithPositiveValue(vecModifiers, MODIFIER_PROPERTY_FORCE_ATTACK_TARGET, g_DefaultModifierParams);
    CDAC_Modifier* pDominant = nullptr;
    int nHighestPriority = -1;
    float flNewestCreation = -1.0f;
    for (CDAC_Modifier* pModifier : vecModifiers) {
        int nPriority = pModifier->GetPriority();
        float flCreation = pModifier->m_flCreationTime;
        if (!pDominant || nHighestPriority < nPriority || (nPriority == nHighestPriority && flCreation > flNewestCreation)) {
            pDominant = pModifier;
            nHighestPriority = nPriority;
            flNewestCreation = flCreation;
        }
    }
    return pDominant ? pDominant->GetForceAttackTarget() : nullptr;
}
