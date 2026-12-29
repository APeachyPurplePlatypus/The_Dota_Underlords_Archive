#pragma once
// src: RTTI CDAC_Modifier_Primordial_Bonus; size from the allocation in its factory, members from the strings its methods read
#include "dac_modifier.h"

class CDAC_Modifier_Primordial_Bonus : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage" (0xd00c0)
    float m_flMaleficeDuration; // +0x844 "malefice_duration" (0xd00c0)
    float m_flTickRate; // +0x848 "tick_rate" (0xd00c0)
    float m_flStunDuration; // +0x84c "stun_duration" (0xd00c0)
};
static_assert(sizeof(CDAC_Modifier_Primordial_Bonus) == 0x850, "CDAC_Modifier_Primordial_Bonus size");
