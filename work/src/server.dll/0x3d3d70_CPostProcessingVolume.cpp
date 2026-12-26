// src: RTTI (.?AVCPostProcessingVolume@@, .?AVCGameEventListener@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_postprocessing.h);
//      reads server_trigger.h & gameeventlistener.h read-only.
// Reconstructed Source 2 server CPostProcessingVolume methods (1 RVA / 73 B):
//   StartTouch (0x3d4320, 73 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_postprocessing.h"

// server.dll:0x3d4320 (73 B, slot 117)
void CPostProcessingVolume::StartTouch(CBaseEntity* pOther) {
    Server_BaseTriggerStartTouch(this, pOther);
    if (!m_bMaster && pOther && pOther->IsPlayer()) {
        Server_PlayerAddPostProcessVolume(static_cast<CBasePlayer*>(pOther), this);
    }
}
