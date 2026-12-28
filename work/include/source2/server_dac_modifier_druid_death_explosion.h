#pragma once
// src: RTTI CDAC_Modifier_Druid_Death_Explosion (base CDAC_Modifier); value names from its OnCreated (server.dll:0x245c50)
#include "dac_modifier.h"

class CDAC_Modifier_Druid_Death_Explosion : public CDAC_Modifier {
public:
    CModifierFunctionResult OnDeath(const CModifierParams& params); // server.dll:0x245cd0, registered at +0x600 by 0x245cb9

    float m_flHealPctPerSecond; // +0x840 str "heal_pct_per_second"
    float m_flHealDuration;     // +0x844 str "heal_duration"
    int32_t m_nRangeInCells;    // +0x848 str "range_in_cells"
};
static_assert(offsetof(CDAC_Modifier_Druid_Death_Explosion, m_nRangeInCells) == 0x848, "CDAC_Modifier_Druid_Death_Explosion::m_nRangeInCells");
static_assert(sizeof(CDAC_Modifier_Druid_Death_Explosion) == 0x850, "CDAC_Modifier_Druid_Death_Explosion size");
