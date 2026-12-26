// src: RTTI (.?AVCDAC_Modifier_DwarfHat@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_dwarf_hat.h);
//      str ("synergy_priority", "add_synergy_on_equip", "pierce_damage_pct");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_DwarfHat method (1 RVA / 123 B):
//   OnCreated (0x25d1a0, 123 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_dwarf_hat.h"

// server.dll:0x25d1a0 (123 B)
void CDAC_Modifier_DwarfHat::OnCreated(KeyValues* pKV) {
    m_nSynergyPriority = DACJullHappyHourDetail::KVGetInt(pKV, "synergy_priority", 0);
    const char* pszSynergy = DACJullHappyHourDetail::KVGetString(pKV, "add_synergy_on_equip", "", nullptr, 0);
    m_nSynergyKeyword = DACJullHappyHourDetail::ParseSynergyKeyword(pszSynergy);
    m_nPierceDamagePct = DACJullHappyHourDetail::KVGetInt(pKV, "pierce_damage_pct", 0);
}
