// src: RTTI (.?AVCDAC_Modifier_Charges@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_charges.h);
//      str ("charges", "cooldown");
//      reads server_dac_modifier_batrider_napalm.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Charges method (1 RVA / 104 B):
//   OnCreated (0x29d1c0, 104 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_charges.h"

// server.dll:0x29d1c0 (104 B)
void CDAC_Modifier_Charges::OnCreated(KeyValues* pKV) {
    SetStackCount(DACJullHappyHourDetail::KVGetInt(pKV, "charges", 0));
    m_nCooldown = DACJullHappyHourDetail::KVGetInt(pKV, "cooldown", 0);
    m_flThinkInterval = 0.1f;
    m_flThinkTimeAccumulator = 0.0f;
}
