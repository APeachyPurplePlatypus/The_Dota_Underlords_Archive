// src: RTTI (.?AVCDAC_Modifier_TargetDummy_DisableHealing@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_targetdummy_healing.h);
//      str ("defensive_hp", "offensive_explosion");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_TargetDummy_DisableHealing method (1 RVA / 98 B):
//   OnCreated (0x291a50, 98 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_targetdummy_healing.h"

// server.dll:0x291a50 (98 B)
void CDAC_Modifier_TargetDummy_DisableHealing::OnCreated(KeyValues* pKV) {
    m_nDefensiveHP = DACJullHappyHourDetail::KVGetInt(pKV, "defensive_hp", 0);
    m_nOffensiveExplosion = DACJullHappyHourDetail::KVGetInt(pKV, "offensive_explosion", 0);
    SetDuration(-1.0f, true);
}
