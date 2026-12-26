// src: RTTI (.?AVCDAC_Modifier_Anessix_EnthrallTargeting@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_anessix_enthrall_targeting.h);
//      str ("target");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Anessix_EnthrallTargeting method (1 RVA / 127 B):
//   OnCreated (0x35ead0, 127 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_anessix_enthrall_targeting.h"

// server.dll:0x35ead0 (127 B)
void CDAC_Modifier_Anessix_EnthrallTargeting::OnCreated(KeyValues* pKV) {
    CBaseEntity* pTarget = static_cast<CBaseEntity*>(DACJullHappyHourDetail::KVGetPtr(pKV, "target", nullptr));
    m_hTarget.m_Index = DACJullHappyHourDetail::MakeModifierRefHandle(pTarget);
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    OnIntervalThink();
}
