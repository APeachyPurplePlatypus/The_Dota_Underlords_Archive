// src: RTTI (.?AVCPointPush@@ in server.dll, COL off=0x0);
//      str ("InputEnable", "PushThink", "m_bEnabled"); datadesc input table at server.dll:0x8d6ec0.
// Reconstructed CPointPush::InputEnable (0x8d81a0, 137 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/CPointPush.h"

// server.dll:0x8d81a0 (137 B)
void CPointPush::InputEnable(inputdata_t& inputdata) {
    (void)inputdata;
    m_bEnabled = true;
    SetThink(&CPointPush_PushThink, 0.0f, nullptr, nullptr);
    CGlobalVarsBase* pGlobals = gpGlobals;
    float flCurTime = (!pGlobals) ? 0.0f : pGlobals->GetCurTime();
    SetNextThink(flCurTime + 0.05f, nullptr);
}
