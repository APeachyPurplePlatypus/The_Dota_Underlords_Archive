#include "ability_unit_filter_callers.cpp"

// src: server.dll:0x298c50, same declaration as server_dac_modifier_combat_ops.h
CDAC_Modifier* Server_DACFindModifierByName(CDAC_ModifierManager* pMgr, const char* pszName, CDAC_NPC* pCaster);

// src: RTTI CDAC_Thunder_Lizard_Bloodlust, server.dll:0x13a3d0
class CDAC_Thunder_Lizard_Bloodlust : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - accept friendly targets that do not already have Bloodlust.
// The unused type mask follows the other UnitFilter callers in this group.
bool CDAC_Thunder_Lizard_Bloodlust::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget)
        return false;

    if (FUN_0ca640(pTarget, 1, 0x37, 0x1000, GetAbilityCaster(this)->m_iTeamNum) != 0)
        return false;

    if (Server_DACFindModifierByName(pTarget->m_pModifierManager, "modifier_thunder_lizard_bloodlust", nullptr))
        return false;

    return true;
}
