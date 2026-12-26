#pragma once
// src: RTTI (.?AVCDAC_Modifier_Batrider_StickyNapalm@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("movement_speed_pct", "turn_rate_pct", "damage");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_Batrider_StickyNapalm header.

#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"
#include "server_dac_particlemgr.h"

namespace DACBatriderNapalmDetail {

// Legacy names of the particle manager stand-ins (2026-11-28, i4): the one declaration is CDAC_ParticleManager /
// CDACParticleCreateInfo in server_dac_particlemgr.h. New code should use those names directly.
typedef ::CDACParticleCreateInfo CParticleCreateDesc;
typedef ::CDAC_ParticleManager IDACParticleManager;
using ::g_pDACParticleManager;

void ParticleSetControlPoint(IDACParticleManager* pMgr, int32_t nIndex, int32_t nCP, const Vector* pVec); // src: server.dll:0x723500
void ParticleSetShouldDraw(IDACParticleManager* pMgr, int32_t nIndex, bool bDraw);                         // src: server.dll:0x726770
void ModifierAddParticle(CDAC_Modifier* pMod, int32_t nIndex, bool bDestroyImmediately, bool bStatusEffect, int32_t nPriority, bool bHeroEffect, bool bOverheadEffect); // src: server.dll:0x2a3a20

// GetStackCount / SetStackCount (slots 29 / 30) are declared on the real CDAC_Modifier (dac_modifier.h). The alias
// keeps worker headers that named the former slot stand-in (work/src/server.dll/include/w30_entity_scene_config_ops.h)
// compiling unchanged.
using CDACModifierStackBase = CDAC_Modifier;

} // namespace DACBatriderNapalmDetail

// ---- CDAC_Modifier_Batrider_StickyNapalm (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Batrider_StickyNapalm : public CDAC_Modifier {
public:
    void OnIntervalThink();        // server.dll:0x0d97a0 (114 B)
    void OnRefresh(KeyValues* pKV);// server.dll:0x0d9b50 (394 B)
    void OnCreated(KeyValues* pKV);// server.dll:0x0d9820 (805 B; slot 68; link-time caller of CDAC_Modifier::AddParticle)
    // modifierfunction handlers (registered by the slot-75 DeclareFunctions FUN_d9ce0); types in dac_modifier_events.h
    CModifierFunctionResult GetModifierMoveSpeedBonus_Percentage(const CModifierParams& params); // server.dll:0x0d9d20 (+0x148)
    CModifierFunctionResult FUN_da3e0(const CModifierParams& params);                            // server.dll:0x0da3e0 (MODIFIER_PROPERTY_TOOLTIP, +0x6a0)

    int32_t m_nMoveSpeedPct;       // +0x840
    int32_t m_nTurnRatePct;        // +0x844
    int32_t m_nDamage;             // +0x848
    int32_t m_nNapalmParticle;     // +0x84c
    int32_t m_nStackParticle;      // +0x850
    float m_flHideParticleTime;    // +0x854
};
static_assert(offsetof(CDAC_Modifier_Batrider_StickyNapalm, m_nMoveSpeedPct) == 0x840, "m_nMoveSpeedPct");
static_assert(offsetof(CDAC_Modifier_Batrider_StickyNapalm, m_nStackParticle) == 0x850, "m_nStackParticle");
static_assert(offsetof(CDAC_Modifier_Batrider_StickyNapalm, m_flHideParticleTime) == 0x854, "m_flHideParticleTime");
static_assert(sizeof(CDAC_Modifier_Batrider_StickyNapalm) == 0x858, "size");
