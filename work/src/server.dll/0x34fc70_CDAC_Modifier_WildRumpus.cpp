// src: RTTI (.?AVCDAC_Modifier_WildRumpus@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_wild_rumpus.h);
//      str ("keywordBuff", "attackSpeed");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_WildRumpus method (1 RVA / 99 B):
//   OnCreated (0x34fc70, 99 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_wild_rumpus.h"

// server.dll:0x34fc70 (99 B)
void CDAC_Modifier_WildRumpus::OnCreated(KeyValues* pKV) {
    const char* pszKeyword = DACJullHappyHourDetail::KVGetString(pKV, "keywordBuff", "", nullptr, 0);
    m_nKeywordBuff = DACJullHappyHourDetail::ParseSynergyKeyword(pszKeyword);
    m_nAttackSpeed = DACJullHappyHourDetail::KVGetInt(pKV, "attackSpeed", 0);
}
