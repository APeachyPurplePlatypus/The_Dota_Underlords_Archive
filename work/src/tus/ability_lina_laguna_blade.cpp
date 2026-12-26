#include "ability_unit_filter_callers.cpp"

// src: guess - server.dll:0x298c50, as declared in server_dac_modifier_combat_ops.h.
CDAC_Modifier* Server_DACFindModifierByName(CDAC_ModifierManager* pMgr, const char* pszName, CDAC_NPC* pCaster);

// src: RTTI CDAC_Ability_Lina_LagunaBlade, server.dll:0x126450
class CDAC_Ability_Lina_LagunaBlade : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - reject enemies already marked by Laguna Blade.
// The unused type mask is inferred from sibling filters and eliminated by LTCG.
bool CDAC_Ability_Lina_LagunaBlade::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget)
        return false;
    if (FUN_0ca640(pTarget, 2, 0x37, 0, GetAbilityCaster(this)->m_iTeamNum) != 0)
        return false;
    if (Server_DACFindModifierByName(pTarget->m_pModifierManager, "modifier_lina_laguna_blade", nullptr))
        return false;
    return true;
}
