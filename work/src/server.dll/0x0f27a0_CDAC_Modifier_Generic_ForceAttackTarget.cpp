// src: RTTI (.?AVCDAC_Modifier_Generic_ForceAttackTarget@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_generic_force_attack.h);
//      reads server_dac_modifier_lc_duel_ally.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Generic_ForceAttackTarget method (1 RVA / 124 B):
//   OnIntervalThink (0x0f27a0, 124 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_generic_force_attack.h"

// server.dll:0x0f27a0 (124 B)
void CDAC_Modifier_Generic_ForceAttackTarget::OnIntervalThink() {
    CBaseEntity* pCaster = DACJullHappyHourDetail::LookupModifierEntity(m_hCaster);
    if (!pCaster || !pCaster->m_bIsDACNPC || !pCaster->IsAlive()) {
        DACLCDuelAllyDetail::ModifierDestroy(this, false);
    }
}
