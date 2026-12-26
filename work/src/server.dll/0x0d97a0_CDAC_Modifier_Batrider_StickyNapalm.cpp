// src: RTTI (.?AVCDAC_Modifier_Batrider_StickyNapalm@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_batrider_napalm.h);
//      str ("movement_speed_pct", "turn_rate_pct", "damage");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Batrider_StickyNapalm methods (2 RVAs / 508 B):
//   OnIntervalThink (0x0d97a0, 114 B)
//   OnRefresh       (0x0d9b50, 394 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_batrider_napalm.h"

// server.dll:0x0d97a0 (114 B)
void CDAC_Modifier_Batrider_StickyNapalm::OnIntervalThink() {
    float flCurTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
    if (flCurTime >= m_flHideParticleTime) {
        DACBatriderNapalmDetail::ParticleSetShouldDraw(DACBatriderNapalmDetail::g_pDACParticleManager, m_nStackParticle, false);
        m_flHideParticleTime = -1.0f;
    }
}

// server.dll:0x0d9b50 (394 B)
void CDAC_Modifier_Batrider_StickyNapalm::OnRefresh(KeyValues* pKV) {
    if (pKV) {
        m_nMoveSpeedPct = DACJullHappyHourDetail::KVGetInt(pKV, "movement_speed_pct", 0);
        m_nTurnRatePct = DACJullHappyHourDetail::KVGetInt(pKV, "turn_rate_pct", 0);
        m_nDamage = DACJullHappyHourDetail::KVGetInt(pKV, "damage", 0);
    }
    Vector vCP;
    vCP.x = 1.0f;
    vCP.y = static_cast<float>(GetStackCount()) * 0.1f;
    vCP.z = -1.0f;
    DACBatriderNapalmDetail::ParticleSetControlPoint(DACBatriderNapalmDetail::g_pDACParticleManager, m_nNapalmParticle, 1, &vCP);

    float flStacks = static_cast<float>(GetStackCount());
    int32_t nHasTens = (GetStackCount() > 9) ? 1 : 0;
    vCP.x = static_cast<float>(nHasTens);
    vCP.y = fmodf(flStacks, 10.0f);
    vCP.z = 0.0f;
    DACBatriderNapalmDetail::ParticleSetControlPoint(DACBatriderNapalmDetail::g_pDACParticleManager, m_nStackParticle, 1, &vCP);
    DACBatriderNapalmDetail::ParticleSetShouldDraw(DACBatriderNapalmDetail::g_pDACParticleManager, m_nStackParticle, true);

    float flCurTime = 0.0f;
    if (gpGlobals) {
        flCurTime = gpGlobals->GetCurTime();
    }
    m_flHideParticleTime = flCurTime + 1.0f;
}
