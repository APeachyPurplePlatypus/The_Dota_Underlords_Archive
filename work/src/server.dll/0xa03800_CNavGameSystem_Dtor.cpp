// src: RTTI .?AVCNavGameSystem@@ (vtable server.dll:0xfab610, slot 4 and slot 38: scalar deleting destructor)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_nav_gamesystem.h"
#include "source2/navlib_volumes.h"

// server.dll:0xa03900 (385 B). Not matched yet: the tree Purge call is expanded here (shipped calls server.dll:0x9a860).
void CNavGameSystem::GameShutdown(const EventGameShutdown_t& msg) {
    for (uint16_t i = m_mapSpawnGroupNavMeshes.FirstInorder(); i != m_mapSpawnGroupNavMeshes.InvalidIndex();
         i = m_mapSpawnGroupNavMeshes.NextInorder(i)) {
        delete m_mapSpawnGroupNavMeshes[i];
    }
    m_mapSpawnGroupNavMeshes.Purge();

    CNavMesh* pNavMesh = g_pTheNavMesh;
    if (pNavMesh != m_pDefaultNavMesh) {
        SetCurrentNavMesh(nullptr);
        delete pNavMesh;
    }
}

// server.dll:0xa03800 (162 B)
CNavGameSystem::~CNavGameSystem() {
    delete m_pDefaultNavMesh;
    SetCurrentNavMesh(nullptr);
}
