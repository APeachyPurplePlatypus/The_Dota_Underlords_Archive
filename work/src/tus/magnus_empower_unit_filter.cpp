// Keep the other ability callers together so LTCG sees the shared unit filter.
#include "ability_unit_filter_callers.cpp"
#include "source2/server_dac_ability_magnus_empower.h"
#include "source2/server_dac_gamerules_w20.h"

// src: server.dll:0x298c50, shared signature in server_dac_modifier_combat_ops.h
CDAC_Modifier* Server_DACFindModifierByName(CDAC_ModifierManager* pMgr, const char* pszName, CDAC_NPC* pCaster);

// src: guess - read the specified state bit from the unit state mask.
static bool HasUnitState(const CDAC_NPC* pUnit, modifierstate eState)
{
    return ((static_cast<uint64_t>(pUnit->m_nUnitState64) >> eState) & 1) != 0;
}

// src: RTTI CDAC_Ability_Magnus_Empower slot 219, server.dll:0x1564f0
// src: guess - require a friendly unit able to attack and without Empower.
// Unused type mask inferred from sibling ability filters.
bool CDAC_Ability_Magnus_Empower::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget || FUN_0ca640(pTarget, 1, 0x37, 0, GetAbilityCaster(this)->m_iTeamNum))
        return false;
    if (Server_DACFindModifierByName(pTarget->m_pModifierManager, "modifier_magnus_empower", nullptr))
        return false;
    if (g_pDACGameRules->m_bSuppressAttacks || !pTarget->IsAlive())
        return false;
    if (HasUnitState(pTarget, MODIFIER_STATE_STUNNED))
        return false;
    if (HasUnitState(pTarget, MODIFIER_STATE_DISARMED))
        return false;
    const DACUnitDef* pDef = g_pDACGameRules ? g_pDACGameManager->FindUnitDefinition(pTarget->m_nUnitID) : nullptr;
    if (pDef->m_bDisableAttack)
        return false;
    return true;
}
