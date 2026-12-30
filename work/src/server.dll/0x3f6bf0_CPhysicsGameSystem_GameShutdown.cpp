// src: RTTI (.?AVCPhysicsGameSystem@@, .?AVCResourceManifestPrerequisite@@ in server.dll);
//      str "%s:  CPhysicsGameSystem::GameShutdown\n" (server.dll:0xe30f10), "SV" (server.dll:0xe26174);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log, tier0.dll!g_pMemAlloc.
// Reconstructed CPhysicsGameSystem::GameShutdown (server.dll:0x3f6bf0, 534 B across 3 chunks).
// Area recipe: engine (14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/interfaces/iresourcesystem.h"
#include "source2/interfaces/ivphysics2.h"
#include "source2/physics_game_system.h"
#include "source2/resource_manifest_prerequisite.h"
#include "source2/surface_game_props.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

extern int LOG_PHYSICS_SYS;                                // src: server.dll:0x125a558
extern IPhysicsSpawnGroupWorld* g_pDefaultPhysicsWorld;    // src: server.dll:0x126e5d8

// server.dll:0x3f6bf0 (534 B across 3 chunks: 0x3f6bf0 + 0x3f6d17 + 0x3f6df3)
void CPhysicsGameSystem::GameShutdown(const EventGameShutdown_t& event) {
    (void)event;

    if (LoggingSystem_IsChannelEnabled(LOG_PHYSICS_SYS, LS_MESSAGE)) {
        LoggingSystem_Log(LOG_PHYSICS_SYS, LS_MESSAGE, "%s:  CPhysicsGameSystem::GameShutdown\n", "SV");
    }

    delete g_pSurfaceGameProps;
    g_pSurfaceGameProps = nullptr;

    CResourceManifestPrerequisite* pManifest = m_pUnkB8;
    if (pManifest) {
        int nCount = pManifest->m_vecManifests.Count();
        for (int i = 0; i < nCount; ++i) {
            g_pResourceSystem->DestroyResourceManifest(pManifest->m_vecManifests[i]);
        }
        pManifest->m_vecManifests.RemoveAll();
        m_pUnkB8->Release();
        m_pUnkB8 = nullptr;
    }

    for (uint16_t i = 0; i < m_mapSpawnGroupWorlds.MaxElement(); ++i) {
        if (!m_mapSpawnGroupWorlds.IsValidIndex(i)) {
            continue;
        }

        PhysicsWorld_t& world = m_mapSpawnGroupWorlds[i];
        IPhysicsSpawnGroupWorld* pWorld = world.m_pWorld;
        if (pWorld == g_pDefaultPhysicsWorld) {
            g_pDefaultPhysicsWorld = nullptr;
        }
        g_pPhysics2->DestroyPhysicsWorld(pWorld);
        if (world.m_pUnk10) {
            world.m_pUnk10->Release();
        }
        m_mapSpawnGroupWorlds.RemoveAt(i);
    }
}
