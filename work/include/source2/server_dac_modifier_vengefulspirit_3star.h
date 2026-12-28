#pragma once
// src: RTTI CDAC_Modifier_VengefulSpirit_3star; members: keys that OnCreated reads, size: its modifier factory in server.dll
#include "dac_modifier.h"

class CDAC_Modifier_VengefulSpirit_3star : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_DEATH; registered at +0x600 by 0x2f5a50
    virtual CModifierFunctionResult OnDeath(const CModifierParams& params); // slot 93: server.dll:0x2f5a60

    int32_t m_nDamage; // +0x840 "damage"
    int32_t m_nRadius; // +0x844 "radius"
};
static_assert(sizeof(CDAC_Modifier_VengefulSpirit_3star) == 0x848, "CDAC_Modifier_VengefulSpirit_3star size");
