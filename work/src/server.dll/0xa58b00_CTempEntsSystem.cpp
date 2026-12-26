// src: RTTI (.?AVCTempEntsSystem@@, .?AVITempEntsSystem@@, .?AVIPredictionSystem@@ in server.dll, COL off=0x0);
//      reads work/include/source2/server_tempents.h.
// Reconstructed Source 2 server CTempEntsSystem methods (1 RVA / 66 B):
//   GetServerTime (0x2a3200, 66 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_tempents.h"

// server.dll:0x2a3200 (66 B, slot 26)
float CTempEntsSystem::GetServerTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}
