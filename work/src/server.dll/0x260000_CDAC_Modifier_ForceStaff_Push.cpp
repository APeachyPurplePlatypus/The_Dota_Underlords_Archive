// src: RTTI (.?AVCDAC_Modifier_ForceStaff_Push@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_forcestaff_push.h);
//      str ("leap_duration", "support_stun", "offensive_damage");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_ForceStaff_Push method (1 RVA / 109 B):
//   OnCreated (0x260000, 109 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_forcestaff_push.h"

// server.dll:0x260000 (109 B)
void CDAC_Modifier_ForceStaff_Push::OnCreated(KeyValues* pKV) {
    (void)DACJullHappyHourDetail::KVGetFloat(pKV, "leap_duration", 0.0f);
    m_flSupportStun = DACJullHappyHourDetail::KVGetFloat(pKV, "support_stun", 0.0f);
    m_nOffensiveDamage = static_cast<int32_t>(DACJullHappyHourDetail::KVGetFloat(pKV, "offensive_damage", 0.0f));
    OnLeapBaseCreated(pKV);
}
