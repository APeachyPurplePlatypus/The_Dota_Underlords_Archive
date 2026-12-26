// src: RTTI CLogicTimer; datadesc input table at server.dll:0x87e9d0 (m_flRefireTime, +0x4c0)
// Reconstructed CLogicTimer refire-time input handler (0x87f820, chained, 213 B). The restart of the timer is the same body as
// InputResetTimer (0x87f900). The declaration has no member for this input, so it is a file-local function (guess: function name).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/CLogicTimer.h"
#include "include/pose_controller_inputs.h"

// server.dll:0x87f820
void LogicTimer_InputRefireTime(CLogicTimer* pThis, const CEntityInputData& in) {
    float v = (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64) ? (float)in.m_Value.m_dValue : in.m_Value.m_flValue;
    if (v < 0.01f)
        v = 0.01f;
    if (v != pThis->m_flRefireTime) {
        pThis->m_flRefireTime = v;
        if (!pThis->m_bDisabled) {
            if (pThis->m_iUseRandomTime) {
                pThis->m_flRefireTime = g_pLogicTimerRandomStream->RandomFloat(pThis->m_flLowerRandomBound, pThis->m_flUpperRandomBound);
            }
            CGlobalVarsBase* pGlobals = gpGlobals;
            float flCurTime = (!pGlobals) ? 0.0f : pGlobals->GetCurTime();
            pThis->SetNextThink(flCurTime + pThis->m_flRefireTime + pThis->m_flInitialDelay, nullptr);
        }
    }
}
