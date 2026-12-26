// src: RTTI CDAC_Ability_ShadowFiend_Requiem (vtable server.dll:0xd0f6c0; this function is slot 244, +0x7a0);
//      member names from the strings its recorded Spawn (server.dll:0x0f7700, work/src/tus/dac_ability_spawn_g10.cpp)
//      loads them with ("radius", "line_width_start", "line_width_end", "speed", "damage", "lines");
//      schema CDAC_Ability_ShadowFiend_Requiem::m_nFXIndex (+0x5c8, sizeof 0x5d0); schema class ParticleIndex_t.
// FUN_0f7f20 (server.dll:0x0f7f20, 71 B): ends the requiem effect if one is live, then clears the index.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.
// (A stale unrecorded filler draft for this rva exists as 0xf7f20_CDAC_Ability_ShadowFiend_Requiem_Clear.cpp.)
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"
#include "../../include/source2/server_dac_modifier_batrider_napalm.h"
// ParticleIndex_t comes from server_dac_particlemgr.h (via the batrider header); same definition as include/r4_particle_index.h

using DACBatriderNapalmDetail::IDACParticleManager;
using DACBatriderNapalmDetail::g_pDACParticleManager;

// server.dll:0x722f50 (40 callers): particle-manager call that takes the effect index by value plus a bool
// (true here, false in the modifier versions); name unknown.
void FUN_722f50(IDACParticleManager* pManager, ParticleIndex_t nIndex, bool bFlag);

class CDAC_Ability_ShadowFiend_Requiem : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecRadius;         // +0x538 src: str "radius"
    CUtlVector<int32_t> m_vecLineWidthStart; // +0x550 src: str "line_width_start"
    CUtlVector<int32_t> m_vecLineWidthEnd;   // +0x568 src: str "line_width_end"
    CUtlVector<int32_t> m_vecSpeed;          // +0x580 src: str "speed"
    CUtlVector<int32_t> m_vecDamage;         // +0x598 src: str "damage"
    CUtlVector<int32_t> m_vecLines;          // +0x5b0 src: str "lines"
    ParticleIndex_t m_nFXIndex;              // +0x5c8 src: schema m_nFXIndex; guess: type ParticleIndex_t (schema class,
                                             //        by-value use in the shipped code, include/r4_particle_index.h)

    void FUN_0f7f20(); // vtable slot 244 (+0x7a0)
};
static_assert(offsetof(CDAC_Ability_ShadowFiend_Requiem, m_vecRadius) == 0x538, "m_vecRadius");
static_assert(offsetof(CDAC_Ability_ShadowFiend_Requiem, m_nFXIndex) == 0x5c8, "m_nFXIndex");
static_assert(sizeof(CDAC_Ability_ShadowFiend_Requiem) == 0x5d0, "CDAC_Ability_ShadowFiend_Requiem size");

// src: FUN_0f7f20
void CDAC_Ability_ShadowFiend_Requiem::FUN_0f7f20() {
    if (m_nFXIndex.m_Data != 0xFFFFFFFFu)
        FUN_722f50(g_pDACParticleManager, m_nFXIndex, true);
    m_nFXIndex.m_Data = 0xFFFFFFFFu;
}
