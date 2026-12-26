// src: RTTI (.?AVCDAC_Modifier_Storm_Spirit_Ball_Lightning@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_storm_ball_lightning.h);
//      str ("modifier_spiritbrother");
//      reads server_dac_modifier_lc_duel_ally.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Storm_Spirit_Ball_Lightning method (1 RVA / 136 B):
//   OnDestroy (0x15f4a0, 136 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_storm_ball_lightning.h"

// server.dll:0x15f4a0 (136 B)
void CDAC_Modifier_Storm_Spirit_Ball_Lightning::OnDestroy() {
    CDAC_NPC* pCaster = DACJullHappyHourDetail::LookupModifierDACNPC(m_hCaster);
    void* pMod = DACStormBallLightningDetail::ModifierMgrFindByName(pCaster->m_pModifierManager, "modifier_spiritbrother", nullptr);
    if (pMod) {
        DACStormBallLightningDetail::SpiritBrotherTrigger(pMod, true);
    }
}
