// Keep UnitFilter and its other callers visible for LTCG.
#include "ability_unit_filter_callers.cpp"

// src: RTTI CDAC_Ability_VengefulSpirit_WaveOfTerror, server.dll 0x11c610
class CDAC_Ability_VengefulSpirit_WaveOfTerror : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - reject missing targets and require an enemy of the caster.
// The unused type mask is inferred from sibling unit filters.
bool CDAC_Ability_VengefulSpirit_WaveOfTerror::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget)
        return false;

    return FUN_0ca640(pTarget, 2, 0x37, 0, GetAbilityCaster(this)->m_iTeamNum) == 0;
}
