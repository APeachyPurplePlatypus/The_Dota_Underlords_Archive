#include "ability_unit_filter_callers.cpp"
#include "source2/server_abilities.h"

// src: RTTI CDAC_Ability_Anessix_Enthrall, server.dll:0x35e0b0
class CDAC_Ability_Anessix_Enthrall : public CDAC_Ability_Underlord {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - test an enemy against Enthrall's target restrictions.
// The unused type mask is inferred from sibling calls (cross-platform-views-g6.md section 4.2).
bool CDAC_Ability_Anessix_Enthrall::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 2, 0x37, 0x2401010, pCaster->m_iTeamNum) == 0;
}
