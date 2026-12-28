// src: RTTI CDAC_Ability_Jull_Punchtron, slot 219, server.dll:0x398480 (361 B)
#include "ability_unit_filter_callers.cpp"

class CDAC_Ability_Jull_Punchtron : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// An enemy at most one cell beyond the attack range of the caster.
// src: guess - the unused type mask 0x37 is the one of the sibling abilities, the linker drops the argument
bool CDAC_Ability_Jull_Punchtron::CanCastOnTarget(CDAC_NPC* pTarget)
{
    const int k_nExtraRange = 1;
    if (!pTarget || !GetAbilityCaster(this)->IsTargetInRange(pTarget, k_nExtraRange))
        return false;
    return FUN_0ca640(pTarget, 2, 0x37, 0, GetAbilityCaster(this)->m_iTeamNum) == 0;
}
