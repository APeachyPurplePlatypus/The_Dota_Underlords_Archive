// src: RTTI (.?AVCDAC_Modifier_Meepo_Poof_Teleport@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_meepo_poof.h);
//      str ("damage", "radius");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Meepo_Poof_Teleport method (1 RVA / 103 B):
//   OnCreated (0x2ffb20, 103 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_meepo_poof.h"

// server.dll:0x2ffb20 (103 B)
void CDAC_Modifier_Meepo_Poof_Teleport::OnCreated(KeyValues* pKV) {
    DACMeepoPoofDetail::BaseVanishOnCreated(this, pKV);
    SetDuration(0.05f, true);
    m_nDamage = DACJullHappyHourDetail::KVGetInt(pKV, "damage", 0);
    m_nRadius = DACJullHappyHourDetail::KVGetInt(pKV, "radius", 0);
}
