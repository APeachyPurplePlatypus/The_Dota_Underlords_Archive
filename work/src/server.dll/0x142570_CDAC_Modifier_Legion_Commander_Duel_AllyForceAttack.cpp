// src: RTTI (.?AVCDAC_Modifier_Legion_Commander_Duel_AllyForceAttack@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_lc_duel_ally.h);
//      str ("partner");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack method (1 RVA / 114 B):
//   OnCreated (0x142570, 114 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_lc_duel_ally.h"

// server.dll:0x142570 (114 B)
void CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack::OnCreated(KeyValues* pKV) {
    CBaseEntity* pPartner = static_cast<CBaseEntity*>(DACJullHappyHourDetail::KVGetPtr(pKV, "partner", nullptr));
    m_hPartner.m_Index = DACJullHappyHourDetail::MakeModifierRefHandle(pPartner);
}
