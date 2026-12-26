#include "ability_unit_filter_callers.cpp"
#include "source2/server_dac_ability_viper_viper_strike.h"

// src: RTTI - Viper Strike slot 219 shares server.dll:0x0dbcc0 with Hobgen Explosivo.
// src: guess - enemy target test. The unused type mask follows sibling filters
// (cross-platform-views-g6.md section 4.2) and is removed by LTCG.
bool CDAC_Ability_Viper_ViperStrike::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 2, 0x37, 0, pCaster->m_iTeamNum) == 0;
}
