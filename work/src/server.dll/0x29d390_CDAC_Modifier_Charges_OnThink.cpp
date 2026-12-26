// src: RTTI - CDAC_Modifier_Charges, server.dll 0x29d390 (275 B including chained code).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_dac_modifier_charges.h"

// src: guess - OnThink (slot 73) restores each charge once its cooldown expires.
void CDAC_Modifier_Charges::OnThink() {
    for (int i = m_vecChargeUseTimes.Count() - 1; i >= 0; --i) {
        CGlobalVarsBase* pGlobals = gpGlobals;
        float flNow = !pGlobals ? 0.0f : pGlobals->GetCurTime();
        if (flNow > m_vecChargeUseTimes[i] + m_nCooldown) {
            m_vecChargeUseTimes.Remove(i);
            IncrementStackCount();
        }
    }
}
