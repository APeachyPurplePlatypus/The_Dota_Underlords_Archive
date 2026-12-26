// src: RTTI (.?AVCDAC_Modifier_Legion_Commander_Duel@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_lc_duel.h);
//      reads server_dac_modifier_lc_duel_ally.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Legion_Commander_Duel method (1 RVA / 166 B):
//   OnIntervalThink (0x140d30, 166 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_lc_duel.h"

// server.dll:0x140d30 (166 B)
void CDAC_Modifier_Legion_Commander_Duel::OnIntervalThink() {
    CDAC_NPC* pPartner = GetForceAttackTarget();
    CDAC_NPC* pParent = DACJullHappyHourDetail::LookupModifierDACNPC(m_hParent);
    if (!pParent->IsAlive() || !pPartner || !pPartner->IsAlive()) {
        DACLCDuelAllyDetail::ModifierDestroy(this, false);
    }
}
