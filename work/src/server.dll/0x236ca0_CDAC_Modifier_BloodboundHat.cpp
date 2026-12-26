// src: RTTI (.?AVCDAC_Modifier_BloodboundHat@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_bloodbound_hat.h);
//      str ("health_bonus", "synergy_priority", "keyword_to_add");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_BloodboundHat method (1 RVA / 123 B):
//   OnCreated (0x236ca0, 123 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_bloodbound_hat.h"

// server.dll:0x236ca0 (123 B)
void CDAC_Modifier_BloodboundHat::OnCreated(KeyValues* pKV) {
    m_nHealthBonus = DACJullHappyHourDetail::KVGetInt(pKV, "health_bonus", 0);
    m_nSynergyPriority = DACJullHappyHourDetail::KVGetInt(pKV, "synergy_priority", 0);
    const char* pszSynergy = DACJullHappyHourDetail::KVGetString(pKV, "keyword_to_add", "", nullptr, 0);
    m_nSynergyKeyword = DACJullHappyHourDetail::ParseSynergyKeyword(pszSynergy);
}
