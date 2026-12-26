// src: RTTI (.?AVCDAC_Modifier_Dazzle_3star@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_dazzle_3star.h);
//      str ("modifier_dazzle_3star_dying");
//      reads server_dac_modifier_storm_ball_lightning.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Dazzle_3star method (1 RVA / 141 B):
//   IsAuraEntity (0x175b90, 141 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_dazzle_3star.h"

// server.dll:0x175b90 (141 B)
bool CDAC_Modifier_Dazzle_3star::IsAuraEntity(CDAC_NPC* pUnit) {
    if (DACJullHappyHourDetail::LookupModifierDACNPC(m_hCaster) == pUnit) {
        return true;
    }
    if (DACStormBallLightningDetail::ModifierMgrFindByName(pUnit->m_pModifierManager, "modifier_dazzle_3star_dying", nullptr)) {
        return true;
    }
    return false;
}
