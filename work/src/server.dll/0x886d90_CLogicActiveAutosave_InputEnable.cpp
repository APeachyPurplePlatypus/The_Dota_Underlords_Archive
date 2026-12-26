// src: RTTI (.?AVCLogicActiveAutosave@@ in server.dll, COL off=0x0);
//      str ("InputEnable", "SaveThink", "m_flStartTime"); datadesc input table at server.dll:0x887135.
// Reconstructed CLogicActiveAutosave::InputEnable (0x886d90, 132 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/CLogicActiveAutosave.h"

// server.dll:0x886d90 (132 B)
void CLogicActiveAutosave::InputEnable(inputdata_t& inputdata) {
    (void)inputdata;
    m_flStartTime = -1.0f;
    SetThink(&CLogicActiveAutosave_SaveThink, 0.0f, nullptr, nullptr);
    CGlobalVarsBase* pGlobals = gpGlobals;
    float flCurTime = (!pGlobals) ? 0.0f : pGlobals->GetCurTime();
    SetNextThink(flCurTime, nullptr);
}
