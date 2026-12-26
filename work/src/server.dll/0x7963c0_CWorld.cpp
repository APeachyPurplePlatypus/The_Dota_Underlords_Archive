// src: RTTI (.?AVCWorld@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_world.h);
//      imp (tier0.dll!g_pMemAlloc);
//      reads server_entities.h & tier0_memalloc.h read-only.
// Reconstructed Source 2 server CWorld engine methods (1 RVA / 252 B):
//   DecalTrace (0x7963c0, 252 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_world.h"

// server.dll:0x7963c0 (252 B)
void CWorld::DecalTrace(CWorldDecalTrace* pTrace, const char* pszDecalName) {
    int32_t nIndex = g_pWorldDecalLookup->GetDecalIndex(pszDecalName);
    if (nIndex < 0) {
        return;
    }
    CRecipientFilter filter;
    IWorldTempEntsSystem* pTempEnts = &g_WorldTempEnts;
    pTempEnts->WorldDecal(&filter, 0.0f, &pTrace->m_vecEndPos, &pTrace->m_vecNormal, nIndex);
}
