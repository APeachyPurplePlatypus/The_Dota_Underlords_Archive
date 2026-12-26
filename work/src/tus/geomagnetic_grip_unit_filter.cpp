#include "ability_unit_filter_callers.cpp"

// src: RTTI CDAC_Ability_Earth_Spirit_Geomagnetic_Grip, slot 219 of
// server.dll vtable 0xce34e0 points to 0x162ce0.
class CDAC_Ability_Earth_Spirit_Geomagnetic_Grip : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - require a non-null enemy target passing the ability filter.
// The unused type mask follows sibling calls and is eliminated by LTCG.
bool CDAC_Ability_Earth_Spirit_Geomagnetic_Grip::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget)
        return false;

    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 2, 0x37, 0x10, pCaster->m_iTeamNum) == 0;
}
