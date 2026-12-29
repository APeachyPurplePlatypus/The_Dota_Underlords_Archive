// src: RTTI (.?AVCNavGameSystem@@, vtable server.dll:0xfab610 slot 17);
//      str ("CNavGameSystem::PostSpawnGroupUnload (%s)\n");
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log)
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_nav_gamesystem.h"
#include "source2/navlib_volumes.h"
#include "source2/physics_game_system.h"

// src: guess - world spawn group filter shared with PreSpawnGroupLoad (non-empty map name, no landmark/lump)
static inline bool IsMapSpawnGroup(const EventPostSpawnGroupUnload_t& msg) {
    return !msg.m_sSpawnGroupName.IsEmpty() && msg.m_sLandmarkName.IsEmpty();
}

// server.dll:0xa04070 (416 B, 5 chunks)
void CNavGameSystem::PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) {
    if (LoggingSystem_IsChannelEnabled(g_LogChannelNav, LS_MESSAGE)) {
        LoggingSystem_Log(g_LogChannelNav, LS_MESSAGE, "CNavGameSystem::PostSpawnGroupUnload (%s)\n",
                          msg.m_sSpawnGroupName.Get());
    }
    if (!IsMapSpawnGroup(msg))
        return;

    uint16_t i = m_mapSpawnGroupNavMeshes.FindKey(msg.m_hSpawnGroup);
    NavMeshSpawnGroupEntry_t* pEntry = m_mapSpawnGroupNavMeshes[i];
    if (pEntry->m_pNavMesh != m_pDefaultNavMesh) {
        if (g_pTheNavMesh == pEntry->m_pNavMesh)
            SetCurrentNavMesh(nullptr);
        delete pEntry->m_pNavMesh;
    }
    pEntry->m_pNavMesh = nullptr;
    delete m_mapSpawnGroupNavMeshes[i];
    m_mapSpawnGroupNavMeshes.RemoveAt(i);
}
