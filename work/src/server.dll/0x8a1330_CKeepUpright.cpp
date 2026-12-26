// src: RTTI (.?AVCKeepUpright@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_keep_upright.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CKeepUpright method (1 RVA / 93 B):
//   UpdateOnRemove (0x8a1900, 93 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_keep_upright.h"

// server.dll:0x8a1900 (93 B)
void CKeepUpright::UpdateOnRemove() {
    if (m_pController) {
        GetPhysicsWorld(this)->DestroyMotionController(m_pController);
        m_pController = nullptr;
    }
    CBaseEntity::UpdateOnRemove();
}
