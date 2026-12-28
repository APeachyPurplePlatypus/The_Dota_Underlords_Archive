#pragma once
// src: RTTI CDAC_Modifier_Puzzle_NoOtherKillerWinCondition (base CDAC_Modifier, no members of its own)
#include "dac_modifier.h"

class CDAC_Modifier_Puzzle_NoOtherKillerWinCondition : public CDAC_Modifier {
public:
    CModifierFunctionResult OnDeath(const CModifierParams& params); // server.dll:0x2f32f0, registered at +0x600 by 0x2f32e0
};
static_assert(sizeof(CDAC_Modifier_Puzzle_NoOtherKillerWinCondition) == 0x840, "CDAC_Modifier_Puzzle_NoOtherKillerWinCondition size");
