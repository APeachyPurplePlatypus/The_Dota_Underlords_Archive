#pragma once
// src: RTTI CDAC_Modifier_Naga_Skin (base CDAC_Modifier); value names from its OnCreated (server.dll:0x244390)
#include "dac_modifier.h"

class CDAC_Modifier_Naga_Skin : public CDAC_Modifier {
public:
    CModifierFunctionResult OnTakeDamage(const CModifierParams& params); // server.dll:0x247750, registered at +0x5d0 by 0x247740

    int32_t m_nDotDamage;  // +0x840 str "dot_damage"
    float m_flDotDuration; // +0x844 str "dot_duration"
};
static_assert(offsetof(CDAC_Modifier_Naga_Skin, m_nDotDamage) == 0x840, "CDAC_Modifier_Naga_Skin::m_nDotDamage");
static_assert(sizeof(CDAC_Modifier_Naga_Skin) == 0x848, "CDAC_Modifier_Naga_Skin size");
