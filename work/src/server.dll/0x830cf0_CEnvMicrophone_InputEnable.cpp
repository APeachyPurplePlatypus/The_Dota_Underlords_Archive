// src: RTTI (.?AVCEnvMicrophone@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvMicrophone m_bDisabled +0x440);
//      FUN_00830cf0 (input handler table of CEnvMicrophone).
// Reconstructed CEnvMicrophone::InputEnable (server.dll:0x830cf0, chained, 118 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/CEnvMicrophone.h"

void CEnvMicrophone::InputEnable() {
    if (m_bDisabled) {
        CGlobalVarsBase* pGlobals = gpGlobals;
        m_bDisabled = false;
        float flCurTime = (!pGlobals) ? 0.0f : pGlobals->GetCurTime();
        SetNextThink(flCurTime + 0.1f, nullptr);
        ActivateImpl();
    }
}
