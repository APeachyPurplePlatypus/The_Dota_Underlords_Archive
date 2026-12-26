#pragma once
// src: RTTI CDAC_Modifier_Elves_StartInvisible; str evasion_pct and windwalk_start particle.
#include "source2/server_dac_modifier_jull_happyhour.h"
#include "source2/server_dac_particlemgr.h"
class CDAC_Modifier_Elves_StartInvisible : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
    int32_t m_nEvasionPct; // +0x840, evasion_pct converted from float to integer
};
static_assert(offsetof(CDAC_Modifier_Elves_StartInvisible, m_nEvasionPct) == 0x840, "evasion offset");
