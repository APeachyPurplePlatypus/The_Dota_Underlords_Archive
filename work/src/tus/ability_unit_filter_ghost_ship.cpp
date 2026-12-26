#include "ability_unit_filter_callers.cpp"

// src: RTTI CDAC_Ability_Kunkka_GhostShip, server.dll:0x129820
class CDAC_Ability_Kunkka_GhostShip : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - validate an enemy target using Ghost Ship's filter flags.
// The unused type mask is inferred from sibling abilities and eliminated by LTCG.
bool CDAC_Ability_Kunkka_GhostShip::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 2, 0x37, 0x400210, pCaster->m_iTeamNum) == 0;
}
