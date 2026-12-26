// src: RTTI (.?AVCDAC_Modifier_HornOfTheAlpha@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_horn_alpha.h);
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_HornOfTheAlpha method (1 RVA / 316 B):
//   OnIntervalThink (0x270a60, 316 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_horn_alpha.h"

// server.dll:0x270a60 (316 B)
void CDAC_Modifier_HornOfTheAlpha::OnIntervalThink() {
    if (DACJullHappyHourDetail::LookupModifierEntity(m_hSummon.m_Index)) {
        return;
    }
    if (!DACJullHappyHourDetail::LookupModifierDACNPC(m_hParent)->IsAlive()) {
        return;
    }
    CDAC_NPC* pCaster = DACJullHappyHourDetail::LookupModifierDACNPC(m_hCaster);
    m_hSummon = SummonUnit(m_nSummonUnitID, pCaster, m_nSummonRange);
    m_flThinkInterval = 60.0f;
    m_flThinkTimeAccumulator = 0.0f;
}
