#include "../server.dll/include/dac_modifier_events.h"
#include "ability_unit_filter_callers.cpp"
#include "source2/server_dac_ability_shadow_shaman_voodoo.h"

// src: RTTI CDAC_Ability_ShadowShamanVoodoo, slot 219, server.dll:0x12a300.
// src: guess - reject targets already hexed before filtering enemies.
// The unused type mask follows sibling ability filters and is removed by LTCG.
bool CDAC_Ability_ShadowShamanVoodoo::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (HasModifierState(pTarget, MODIFIER_STATE_HEXED))
        return false;

    return FUN_0ca640(pTarget, 2, 0x37, 0, GetAbilityCaster(this)->m_iTeamNum) == 0;
}
