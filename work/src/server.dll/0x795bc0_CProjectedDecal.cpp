// src: RTTI (.?AVCProjectedDecal@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_projected_decal.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CProjectedDecal method (1 RVA / 85 B):
//   Activate (0x795d50, 85 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_projected_decal.h"

// server.dll:0x795d50 (85 B)
void CProjectedDecal::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);
    if (!m_pEntity->m_name) {
        ProjectDecal();
    } else {
        SetThink(&Server_ProjectedDecalThinkThunk, 0.0f, nullptr, nullptr);
        m_pfnUse = static_cast<USEPTR>(&CProjectedDecal::TriggerDecal);
    }
}
