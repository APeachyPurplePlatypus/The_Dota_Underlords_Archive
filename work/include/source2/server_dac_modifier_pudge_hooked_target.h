#pragma once
// src: RTTI CDAC_Modifier_PudgeForceAttackHookedTarget; OnCreated server.dll:0x10a650; size from the allocation in its factory
#include "dac_modifier.h"

class CDAC_Modifier_PudgeForceAttackHookedTarget : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // server.dll:0x10a7d0
    int32_t m_nStartRow;    // +0x840 guess: name; the board cell that OnCreated 0x10a650 stores and OnIntervalThink 0x10a7d0 compares
    int32_t m_nStartColumn; // +0x844
};
static_assert(sizeof(CDAC_Modifier_PudgeForceAttackHookedTarget) == 0x848, "CDAC_Modifier_PudgeForceAttackHookedTarget size");
