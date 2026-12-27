#pragma once
// src: RTTI CDAC_Modifier_HealingAura, CDAC_Modifier_HealingAura_Old; members: keys that OnCreated reads, sizes: modifier factories of server.dll
#include "dac_modifier.h"

class CDAC_Modifier_HealingAura_Old : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // slot 67: server.dll:0x251f50

    int32_t m_nHealthRegen; // +0x840 "health_regen"
    int32_t m_nHealRange; // +0x844 "heal_range"
};
static_assert(sizeof(CDAC_Modifier_HealingAura_Old) == 0x848, "CDAC_Modifier_HealingAura_Old size");

class CDAC_Modifier_HealingAura : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // slot 67: server.dll:0x26d260

    int32_t m_nHealthRegen; // +0x840 "health_regen"
    int32_t m_nDefensiveHealthRegen; // +0x844 "defensive_health_regen"
    float m_flOffensiveAspdMultiplier; // +0x848 "offensive_aspd_multiplier"
    int32_t m_nHealRange; // +0x84c "heal_range"
};
static_assert(sizeof(CDAC_Modifier_HealingAura) == 0x850, "CDAC_Modifier_HealingAura size");
