// src: RTTI (.?AVCEnvSpark@@ in server.dll, COL off=0x0);
//      str ("InputStartSpark", "SparkThink"); datadesc input table at server.dll:0x834a65.
// Reconstructed CEnvSpark::InputStartSpark (0x8354e0, 122 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/CEnvSpark_Inputs.h"

// server.dll:0x8354e0 (122 B)
void CEnvSpark::InputStartSpark(inputdata_t& inputdata) {
    (void)inputdata;
    SetThink(&CEnvSpark::SparkThink, 0.0f, nullptr, nullptr);
    CGlobalVarsBase* pGlobals = gpGlobals;
    float flCurTime = (!pGlobals) ? 0.0f : pGlobals->GetCurTime();
    SetNextThink(flCurTime, nullptr);
}
