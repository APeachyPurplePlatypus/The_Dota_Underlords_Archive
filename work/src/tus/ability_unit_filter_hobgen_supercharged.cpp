#include "ability_unit_filter_callers.cpp"
#include "source2/server_abilities.h"

// src: RTTI CDAC_Ability_Hobgen_Supercharged, server.dll:0x38d130
class CDAC_Ability_Hobgen_Supercharged : public CDAC_Ability_Underlord {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - filter friendly targets for Supercharged. The unused type mask
// is inferred from sibling calls (cross-platform-views-g6.md section 4.2).
bool CDAC_Ability_Hobgen_Supercharged::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 1, 0x37, 0x02001000, pCaster->m_iTeamNum) == 0;
}
