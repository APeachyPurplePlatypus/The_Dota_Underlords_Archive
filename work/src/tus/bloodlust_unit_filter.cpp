// Keep the unit filter and its other callers visible for LTCG.
#include "ability_unit_filter_callers.cpp"
#include "source2/server_dac_gamerules_w20.h"

// src: server.dll:0x298c50, modifier lookup by name with an optional caster.
CDAC_Modifier* Server_DACFindModifierByName(CDAC_ModifierManager* pManager, const char* pszName, CDAC_NPC* pCaster);

// src: guess - check a state bit in the target unit's modifier mask.
static bool HasUnitState(const CDAC_NPC* pUnit, modifierstate eState)
{
    return ((static_cast<uint64_t>(pUnit->m_nUnitState64) >> eState) & 1) != 0;
}

// src: RTTI CDAC_Ogre_Magi_Bloodlust, server.dll:0x108dc0
class CDAC_Ogre_Magi_Bloodlust : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - Bloodlust requires a friendly unit that can attack and lacks the buff.
// The unused type mask is inferred from sibling unit filters.
bool CDAC_Ogre_Magi_Bloodlust::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget)
        return false;
    if (FUN_0ca640(pTarget, 1, 0x37, 1 << 22, GetAbilityCaster(this)->m_iTeamNum))
        return false;
    if (Server_DACFindModifierByName(pTarget->m_pModifierManager, "modifier_ogre_magi_bloodlust", nullptr))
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
