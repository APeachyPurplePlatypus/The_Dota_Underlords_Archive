// src: RTTI (.?AVCWorldGameSystem@@ in server.dll, COL off=0x0);
//      reads work/include/source2/server_world_gamesystem.h & entity_common.h read-only.
// Reconstructed Source 2 server CWorldGameSystem methods (1 RVA / 154 B):
//   OnSpawnGroupActivated (0x40f8a0, 154 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_world_gamesystem.h"

namespace {
inline uint32_t ResolveWorldSpawnGroupHandle(uint32_t nHandle) {
    if (nHandle == 0) {
        return g_pWorldSpawnGroupMgr->GetDefaultSpawnGroupHandle();
    }
    return nHandle;
}
} // namespace

// server.dll:0x40f8a0 (154 B)
void CWorldGameSystem::OnSpawnGroupActivated(const uint32_t* pHandle) {
    if (m_SpawnGroups.Find(ResolveWorldSpawnGroupHandle(*pHandle)) != -1) {
        int32_t nIdx = m_SpawnGroups.Find(ResolveWorldSpawnGroupHandle(*pHandle));
        const CWorldSpawnGroupEntry* pEntry = (nIdx != -1) ? m_SpawnGroups.m_pNodes[nIdx].m_pVal : &m_Default;
        if (pEntry->m_bActive) {
            static_cast<IWorldEntitySubSystem*>(g_pWorldEntitySystem->m_pListenerAux)->SetWorldActive(true);
        }
    }
}
