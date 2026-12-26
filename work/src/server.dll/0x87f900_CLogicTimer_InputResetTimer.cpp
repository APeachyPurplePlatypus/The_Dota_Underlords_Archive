// src: RTTI (.?AVCLogicTimer@@ in server.dll, COL off=0x0);
//      str ("InputResetTimer", "m_flRefireTime", "m_flInitialDelay", "m_iUseRandomTime");
//      datadesc input table at server.dll:0x87e9d0.
// Reconstructed CLogicTimer::InputResetTimer (0x87f900, 161 B chained).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/CLogicTimer.h"

// server.dll:0x87f900 (161 B)
void CLogicTimer::InputResetTimer(inputdata_t& inputdata) {
    (void)inputdata;
    if (!m_bDisabled) {
        if (m_iUseRandomTime) {
            m_flRefireTime = g_pLogicTimerRandomStream->RandomFloat(m_flLowerRandomBound, m_flUpperRandomBound);
        }
        CGlobalVarsBase* pGlobals = gpGlobals;
        float flCurTime = (!pGlobals) ? 0.0f : pGlobals->GetCurTime();
        SetNextThink(flCurTime + m_flRefireTime + m_flInitialDelay, nullptr);
    }
}
