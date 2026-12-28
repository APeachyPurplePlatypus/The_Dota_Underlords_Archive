#pragma once
// src: RTTI CDAC_Modifier_Viper_Corrosive_Skin (base CDAC_Modifier); value names from the strings that its OnCreated reads
#include "dac_modifier.h"

class CDAC_Modifier_Viper_Corrosive_Skin : public CDAC_Modifier {
public:
    CModifierFunctionResult OnTakeDamage(const CModifierParams& params); // server.dll:0xfa160

    int32_t m_nAttackSlow;      // +0x840 str "attack_slow"
    float m_flDotDuration;      // +0x844 str "dot_duration"
    int32_t m_nMagicResistance; // +0x848 str "magic_resistance"
};
static_assert(offsetof(CDAC_Modifier_Viper_Corrosive_Skin, m_nMagicResistance) == 0x848, "CDAC_Modifier_Viper_Corrosive_Skin::m_nMagicResistance");
static_assert(sizeof(CDAC_Modifier_Viper_Corrosive_Skin) == 0x850, "CDAC_Modifier_Viper_Corrosive_Skin size");
