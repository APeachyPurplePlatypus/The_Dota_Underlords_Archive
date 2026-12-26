// src: RTTI (.?AVCDAC_Modifier_DemonSilence@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_demon_silence.h);
//      str ("bonus_pct_per_demon", "demons", "silence");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_DemonSilence methods (2 RVAs / 216 B):
//   OnCreated (0x3390e0, 107 B)
//   OnRefresh (0x339150, 109 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_demon_silence.h"

// server.dll:0x3390e0 (107 B)
void CDAC_Modifier_DemonSilence::OnCreated(KeyValues* pKV) {
    m_nBonusPctPerDemon = DACJullHappyHourDetail::KVGetInt(pKV, "bonus_pct_per_demon", 0);
    m_nDemons = DACJullHappyHourDetail::KVGetInt(pKV, "demons", 0);
    m_bSilence = (DACJullHappyHourDetail::KVGetInt(pKV, "silence", 1) != 0);
}

// server.dll:0x339150 (109 B)
void CDAC_Modifier_DemonSilence::OnRefresh(KeyValues* pKV) {
    if (!pKV) {
        return;
    }
    m_nBonusPctPerDemon = DACJullHappyHourDetail::KVGetInt(pKV, "bonus_pct_per_demon", 0);
    m_nDemons = DACJullHappyHourDetail::KVGetInt(pKV, "demons", 0);
    m_bSilence = (DACJullHappyHourDetail::KVGetInt(pKV, "silence", 0) != 0);
}
