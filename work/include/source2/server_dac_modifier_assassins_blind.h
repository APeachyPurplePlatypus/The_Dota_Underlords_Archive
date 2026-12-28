#pragma once
// src: RTTI CDAC_Modifier_AssassinsBlind; members: keys that OnCreated reads, size: its modifier factory in server.dll
#include "dac_modifier.h"

class CDAC_Modifier_AssassinsBlind : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_ASSASSIN_LANDED; registered at +0x690 by 0x243ce0
    CModifierFunctionResult OnAssassinLanded(const CModifierParams& params); // server.dll:0x243cf0

    float m_flBlindDuration; // +0x840 "blind_duration"
    int32_t m_nBlindChance; // +0x844 "blind_chance"
    int32_t m_nManaGainReduction; // +0x848 "mana_gain_reduction"
};
static_assert(sizeof(CDAC_Modifier_AssassinsBlind) == 0x850, "CDAC_Modifier_AssassinsBlind size");
