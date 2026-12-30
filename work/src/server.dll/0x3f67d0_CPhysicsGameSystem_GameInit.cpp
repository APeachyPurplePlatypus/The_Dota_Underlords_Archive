// src: RTTI (.?AVCPhysicsGameSystem@@, .?AVCResourceManifestPrerequisite@@ in server.dll);
//      str "%s:  CPhysicsGameSystem::GameInit\n" (server.dll:0xe30ea8), "SV" (server.dll:0xe26174),
//      "PhysicsGameSystemManifest_server" (server.dll:0xe30e30), "CPhysicsGameSystem::GameWorldInit" (server.dll:0xe30f48),
//      "SV GameInit" (server.dll:0xe30f38);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log, tier0.dll!g_pMemAlloc.
// Reconstructed CPhysicsGameSystem::GameInit (server.dll:0x3f67d0, 1045 B).
// Area recipe: engine (14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/convar.h"
#include "source2/server_entities.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#endif
#include "source2/game_configuration.h"
#include "source2/interfaces/iresourcesystem.h"
#include "source2/interfaces/ivphysics2.h"
#include "source2/physics_game_system.h"
#include "source2/resource_manifest_prerequisite.h"
#include "source2/surface_game_props.h"

struct EventGameInit_t {
    void* m_pConfig;                         // +0x00
    IPrerequisiteRegistry* m_pPrerequisites; // +0x08
};

extern int LOG_PHYSICS_SYS;                        // src: server.dll:0x125a558
extern IGameConfiguration* g_pGameConfiguration;   // src: server.dll:0x12a88d0
extern ConVar sv_gravity;                          // src: server.dll:0x1285e90

void GravityChangeCallback(IConVar* pVar, const char* pOldValue, float flOldValue); // src: server.dll:0x3f6770
void SetDefaultSurfaceData(surfacedata_t* pSurfaceData);                            // src: server.dll:0xb9cc10
void InitSurfaceGameProps();                                                        // src: server.dll:0x753840

static inline float GetPhysicsTickInterval() {
    float flInterval = gpGlobals->m_flTickInterval;
    if (flInterval == 0.0f) {
        return g_pGameConfiguration->GetTickInterval();
    }
    return flInterval;
}

static inline int32_t ClampInt(int32_t nVal, int32_t nMin, int32_t nMax) {
    int32_t nClamped = (nVal > nMax) ? nMax : nVal;
    return (nClamped < nMin) ? nMin : nClamped;
}

static inline int32_t ComputePhysicsSubSteps() {
    return ClampInt(static_cast<int32_t>(floorf(GetPhysicsTickInterval() * 60.0f + 0.5f)), 1, 3);
}

static inline float GetNormalizedTickInterval() {
    return GetPhysicsTickInterval() / static_cast<float>(ComputePhysicsSubSteps());
}

// server.dll:0x3f67d0 (1045 B)
void CPhysicsGameSystem::GameInit(const EventGameInit_t& event) {
    if (LoggingSystem_IsChannelEnabled(LOG_PHYSICS_SYS, LS_MESSAGE)) {
        LoggingSystem_Log(LOG_PHYSICS_SYS, LS_MESSAGE, "%s:  CPhysicsGameSystem::GameInit\n", "SV");
    }

    m_nSubSteps = ComputePhysicsSubSteps();
    m_flTimeStep = GetNormalizedTickInterval();

    if (!m_pUnkB8) {
        m_pUnkB8 = new CResourceManifestPrerequisite();
        m_pUnkB8->AddRef();
    }

    CResourceManifestPrerequisite* pManifest = m_pUnkB8;
    int nCount = pManifest->m_vecManifests.Count();
    for (int i = 0; i < nCount; ++i) {
        g_pResourceSystem->DestroyResourceManifest(pManifest->m_vecManifests[i]);
    }
    pManifest->m_vecManifests.RemoveAll();

    CResourceManifestPrerequisite* pAddTarget = m_pUnkB8;
    pAddTarget->AddManifest(g_pResourceSystem->CreateNamedResourceManifest(
        "PhysicsGameSystemManifest_server", 0, "CPhysicsGameSystem::GameWorldInit"));
    event.m_pPrerequisites->RegisterPrerequisite(m_pUnkB8);

    CreateSpawnGroupWorld(CUtlStringToken(0u), "SV GameInit");

    sv_gravity.RemoveChangeCallback(GravityChangeCallback);
    sv_gravity.InstallChangeCallback(GravityChangeCallback, true);

    SetDefaultSurfaceData(g_pPhysics2->GetSurfaceProperties()->GetSurfaceData(0x75de364e, 0));

    IPhysicsCollisionGroups* pGroups = GetWorld(WorldGroupId_t(0), 0)->m_pWorld->GetCollisionGroups();
    pGroups->ResetCollisionRules();
    if (g_pGameRules) {
        g_pGameRules->InitCollisionRules(pGroups);
    }

    for (int i = 4; i < 27; ++i) {
        pGroups->SetCollisionGroupPair(1, i, false);
    }

    InitSurfaceGameProps();
}
