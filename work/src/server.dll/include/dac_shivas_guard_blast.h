#pragma once
// src: RTTI CDAC_Modifier_ShivasGuard_Blast, server.dll vtable 0xd9e418.
#include "include/w184_dac_entity_lookup.h"
#include "source2/server_dac_particlemgr.h"

class CDAC_Modifier_ShivasGuard_Blast : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, 0x24a840
    void OnRefresh(KeyValues* pKV) override; // slot 69, 0x24aa10

    // src: guess - OnIntervalThink (0x289810) advances the radius by speed times elapsed time.
    float m_flCurrentRadius;
    float m_flLastThinkTime;
    CUtlVector<CHandle<CDAC_NPC>> m_vecUnitsHit; // src: guess - units already reached by the expanding blast
    int m_nBlastSpeed;
    int m_nBlastRadius;
    int m_nBlastDamage;
    int m_nDebuffMoveSpeed;
    int m_nDebuffAttackSpeed;
    float m_flDebuffDuration;
};
static_assert(offsetof(CDAC_Modifier_ShivasGuard_Blast, m_nBlastSpeed) == 0x860, "blast speed");
static_assert(offsetof(CDAC_Modifier_ShivasGuard_Blast, m_flDebuffDuration) == 0x874, "debuff duration");
