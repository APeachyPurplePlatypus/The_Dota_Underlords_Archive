// src: RTTI (.?AVCDAC_Modifier_Pangolier_ShieldCrash_Targeting@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_pangolier_targeting.h);
//      str ("target");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Pangolier_ShieldCrash_Targeting methods (2 RVAs / 332 B):
//   OnCreated (0x309730, 114 B)
//   GetTarget (0x309960, 218 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_pangolier_targeting.h"

// server.dll:0x309730 (114 B)
void CDAC_Modifier_Pangolier_ShieldCrash_Targeting::OnCreated(KeyValues* pKV) {
    CBaseEntity* pTarget = static_cast<CBaseEntity*>(DACJullHappyHourDetail::KVGetPtr(pKV, "target", nullptr));
    m_hTarget.m_Index = DACJullHappyHourDetail::MakeModifierRefHandle(pTarget);
}

// server.dll:0x309960 (218 B)
CDAC_NPC* CDAC_Modifier_Pangolier_ShieldCrash_Targeting::GetTarget() {
    CDAC_NPC* pTarget = DACJullHappyHourDetail::LookupModifierDACNPC(m_hTarget.m_Index);
    CDAC_NPC* pParent = DACJullHappyHourDetail::LookupModifierDACNPC(m_hParent);
    return pParent->CanAttackTarget(pTarget, false) ? pTarget : nullptr;
}
