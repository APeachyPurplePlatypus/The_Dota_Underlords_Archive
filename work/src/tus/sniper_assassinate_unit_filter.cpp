// Keep the shared UnitFilter and its callers visible to LTCG.
#include "ability_unit_filter_callers.cpp"

// src: RTTI CDAC_Ability_Sniper_Assassinate, server.dll 0x0ea730
class CDAC_Ability_Sniper_Assassinate : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - test an enemy target against the caster's team.
// The unused type mask is inferred from sibling unit filters.
bool CDAC_Ability_Sniper_Assassinate::CanCastOnTarget(CDAC_NPC* pTarget)
{
    return FUN_0ca640(pTarget, 2, 0x37, 1 << 25, GetAbilityCaster(this)->m_iTeamNum) == 0;
}
