// src: guess - per-unit target filter, server.dll:0x0ca640. The third parameter is unused
// even on mac552, where callers still supply it (cross-platform-views-g6.md section 4.2).
// Keep the shared symbol from include/dac_unit_search.h for the unit search callers.
#include "include/nc1_dac_npc_callees.h"
#include "../../include/source2/server_gamemodes.h"

extern CModifierParams g_DefaultModifierParams; // src: server.dll:0x11efc50

// src: guess - visibility test with the viewing team supplied directly, as in 0x2bb410.
inline bool IsInvisibleToTeam(CDAC_NPC* pUnit, int nTeam)
{
    if (pUnit->m_iTeamNum == nTeam)
        return false;
    if (HasModifierState(pUnit, MODIFIER_STATE_TRUESIGHT_IMMUNE) || !HasTruesightForTeam(pUnit->m_pModifierManager, nTeam))
        return HasModifierState(pUnit, MODIFIER_STATE_INVISIBLE);
    return false;
}

// src: guess - select the highest positive motion priority, keeping the first modifier on ties.
inline CDAC_Modifier* GetMotionController(CDAC_ModifierManager* pManager)
{
    CDAC_Modifier* pBest = nullptr;
    float flPriority = 0.0f;
    if (pManager->HasFunctionHandlers(MODIFIER_PROPERTY_MODIFY_MOTION)) {
        auto& handlers = pManager->GetFunctionHandlers(MODIFIER_PROPERTY_MODIFY_MOTION);
        auto* pEnd = handlers.Base() + handlers.Count();
        for (auto* p = handlers.Base(); p != pEnd; ++p) {
            float flValue = (p->m_pModifier->*p->m_pfnHandler)(g_DefaultModifierParams).m_flValue;
            if (flValue > flPriority) {
                pBest = p->m_pModifier;
                flPriority = flValue;
            }
        }
    }
    return pBest;
}

// src: guess - UnitFilter, returning zero for a valid target and the first failure code otherwise.
int FUN_0ca640(CDAC_NPC* pUnit, int nTeamFilter, int nTypeFilter, int nFlagFilter, int nTeam)
{
    if (!pUnit)
        return 1;
    int nUnitTeam = pUnit->m_iTeamNum;
    if (nUnitTeam == nTeam) {
        if (!(nTeamFilter & 1))
            return 2;
    } else if (!(nTeamFilter & 2))
        return 3;

    if (pUnit->m_bIsPlaceableItem && !(nFlagFilter & (1 << 24)))
        return 9;
    if ((nFlagFilter & (1 << 13)) && FUN_2b1cd0(pUnit))
        return 11;
    if ((nFlagFilter & (1 << 12)) && EntityFromHandle(pUnit->m_hSummonOwner) && !pUnit->m_bSpecialSummon)
        return 12;
    if ((nFlagFilter & (1 << 11)) && HasModifierState(pUnit, MODIFIER_STATE_DOMINATED))
        return 13;
    if ((nFlagFilter & 2) && FUN_2b0a60(pUnit) == 1)
        return 14;
    if ((nFlagFilter & 4) && FUN_2b0a60(pUnit) != 1)
        return 15;
    if ((nFlagFilter & (1 << 25)) && g_pDACGameRulesGM) {
        const DACUnitDef* pDef = g_pDACGameManager->FindUnitDefinition(pUnit->m_nUnitID);
        if (pDef && pDef->m_bIsUnderlord)
            return 30;
    }
    if ((nFlagFilter & (1 << 15)) && pUnit->m_flMaxMana == 0.0f)
        return 24;
    if (!(nFlagFilter & 8) && !pUnit->IsAlive())
        return 16;
    if (nUnitTeam != nTeam) {
        if (!(nFlagFilter & 16) && HasModifierState(pUnit, MODIFIER_STATE_MAGIC_IMMUNE))
            return 18;
    } else if ((nFlagFilter & 32) && HasModifierState(pUnit, MODIFIER_STATE_MAGIC_IMMUNE))
        return 17;
    if (!(nFlagFilter & 64) && HasModifierState(pUnit, MODIFIER_STATE_INVULNERABLE))
        return 19;
    if (nUnitTeam != nTeam && (nFlagFilter & (1 << 8)) &&
        (IsInvisibleToTeam(pUnit, nTeam) || HasModifierState(pUnit, MODIFIER_STATE_UNSELECTABLE)))
        return 21;
    if (!(nFlagFilter & (1 << 26)) && HasModifierState(pUnit, MODIFIER_STATE_UNTARGETABLE))
        return 31;
    if ((nFlagFilter & (1 << 14)) && HasModifierState(pUnit, MODIFIER_STATE_ATTACK_IMMUNE))
        return 23;
    if (!(nFlagFilter & (1 << 18)) && HasModifierState(pUnit, MODIFIER_STATE_OUT_OF_GAME))
        return 20;
    if ((nFlagFilter & (1 << 19)) && HasModifierState(pUnit, MODIFIER_STATE_NIGHTMARED))
        return 28;
    if ((nFlagFilter & (1 << 22)) && pUnit->m_pGameSceneNode->GetAbsOrigin().z > 1.0f)
        return 25;
    if ((nFlagFilter & (1 << 23)) && GetMotionController(pUnit->m_pModifierManager))
        return 9;
    return 0;
}
