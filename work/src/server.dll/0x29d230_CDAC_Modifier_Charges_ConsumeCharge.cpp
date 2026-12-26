// src: RTTI - CDAC_Modifier_Charges, server.dll 0x29d230 (344 B including chained code).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_dac_modifier_charges.h"

// src: guess - ConsumeCharge (slot 85) starts a cooldown for each charge spent.
bool CDAC_Modifier_Charges::ConsumeCharge() {
    if (!GetStackCount())
        return false;

    DecrementStackCount();
    CGlobalVarsBase* pGlobals = gpGlobals;
    float flNow = !pGlobals ? 0.0f : pGlobals->GetCurTime();
    m_vecChargeUseTimes.AddToTail(flNow);
    return true;
}
