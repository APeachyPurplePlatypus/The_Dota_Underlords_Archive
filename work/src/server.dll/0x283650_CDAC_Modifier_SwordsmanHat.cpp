// src: RTTI (.?AVCDAC_Modifier_SwordsmanHat@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_swordsman_hat.h);
//      str ("synergy_priority", "add_synergy_on_equip");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_SwordsmanHat method (1 RVA / 99 B):
//   OnCreated (0x283650, 99 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_swordsman_hat.h"

// server.dll:0x283650 (99 B)
void CDAC_Modifier_SwordsmanHat::OnCreated(KeyValues* pKV) {
    m_nSynergyPriority = DACJullHappyHourDetail::KVGetInt(pKV, "synergy_priority", 0);
    const char* pszKeyword = DACJullHappyHourDetail::KVGetString(pKV, "add_synergy_on_equip", "", nullptr, 0);
    m_nAddedKeyword = DACJullHappyHourDetail::ParseSynergyKeyword(pszKeyword);
}
