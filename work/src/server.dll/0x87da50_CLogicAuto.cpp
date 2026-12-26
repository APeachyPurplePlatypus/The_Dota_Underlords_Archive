// src: RTTI (.?AVCLogicAuto@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_logic_auto.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CLogicAuto method (1 RVA / 104 B):
//   Activate (0x87da50, 104 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_logic_auto.h"

namespace {
inline float LogicAuto_GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}
} // namespace

// server.dll:0x87da50 (104 B)
void CLogicAuto::Activate(int32_t nActivateType) {
    Server_LogicAutoBaseActivate(this, nActivateType);
    SetNextThink(static_cast<float>(LogicAuto_GetCurTime() + 0.2), nullptr);
}
