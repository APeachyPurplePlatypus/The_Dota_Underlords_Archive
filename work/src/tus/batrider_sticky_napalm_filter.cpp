#include "ability_unit_filter_callers.cpp"

// src: RTTI CDAC_Ability_Batrider_StickyNapalm, server.dll:0x0d8d40
class CDAC_Ability_Batrider_StickyNapalm : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - test an enemy target for Sticky Napalm. The unused type mask
// is inferred from sibling callers (cross-platform-views-g6.md section 4.2).
bool CDAC_Ability_Batrider_StickyNapalm::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 2, 0x37, 0x10, pCaster->m_iTeamNum) == 0;
}
