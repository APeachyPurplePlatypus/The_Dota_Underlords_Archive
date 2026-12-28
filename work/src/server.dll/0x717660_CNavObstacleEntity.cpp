// src: RTTI (.?AVCNavObstacleEntity@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x717660, 0x7176d0, 0x717750 via work/include/source2/server_nav_obstacle_entity.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CNavObstacleEntity engine methods (3 RVAs / 325 B):
//   GetNavObstacleEntIndex (0x717660, 107 B), GetObstacleHandle (0x7176d0, 117 B),
//   GetObstacleEntIndex (0x717750, 101 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_nav_obstacle_entity.h"

namespace {
inline CEntityIdentity* NavObstacle_GetIdentity(uint32_t nIdx) {
    uint32_t nChunk = nIdx >> 9;
    if (nChunk >= 64u) {
        return nullptr;
    }
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nChunk];
    if (!pChunk) {
        return nullptr;
    }
    return &pChunk[nIdx & 0x1FFu];
}
} // namespace

// server.dll:0x717660 (107 B)
int64_t CNavObstacleEntity::GetNavObstacleEntIndex() {
    uint32_t nHandle = m_hEntity.m_Index;
    if (nHandle <= 0xFFFFFFFDu) {
        uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
        CEntityIdentity* pId = NavObstacle_GetIdentity(nEntry);
        if (pId && pId->m_EHandle == nHandle) {
            int32_t nEntIdx;
            return *g_pEntityList->m_pChunks[nEntry >> 9][nEntry & 0x1FFu].m_pInstance->QueryEntIndex(&nEntIdx);
        }
    }
    return static_cast<int64_t>(0xFF0FFFFFFFFFFFFFull);
}

// server.dll:0x7176d0 (117 B)
CNavObstacleEntIndex CNavObstacleEntity::GetObstacleHandle() {
    uint32_t nHandle = m_hEntity.m_Index;
    if (nHandle <= 0xFFFFFFFDu) {
        uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
        CEntityIdentity* pId = NavObstacle_GetIdentity(nEntry);
        if (pId && pId->m_EHandle == nHandle) {
            int32_t nEntIdx;
            return CNavObstacleEntIndex(*g_pEntityList->m_pChunks[nEntry >> 9][nEntry & 0x1FFu].m_pInstance->QueryEntIndex(&nEntIdx));
        }
    }
    return CNavObstacleEntIndex(-1);
}

// server.dll:0x717750 (101 B)
int32_t CNavObstacleEntity::GetObstacleEntIndex() {
    uint32_t nHandle = m_hEntity.m_Index;
    if (nHandle <= 0xFFFFFFFDu) {
        uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
        CEntityIdentity* pId = NavObstacle_GetIdentity(nEntry);
        if (pId && pId->m_EHandle == nHandle) {
            int32_t nEntIdx;
            return *g_pEntityList->m_pChunks[nEntry >> 9][nEntry & 0x1FFu].m_pInstance->QueryEntIndex(&nEntIdx);
        }
    }
    return -1;
}
