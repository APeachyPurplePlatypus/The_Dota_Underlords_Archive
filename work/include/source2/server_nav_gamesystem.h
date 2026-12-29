#pragma once
// src: RTTI (.?AVCNavGameSystem@@ in server.dll, COL off=0x0);
//      str ("CNavGameSystem::ActiveSpawnGroupChanged(%s) switching nav mesh\n", "");
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log);
//      reads entity_common.h read-only.
// Standalone Source 2 server CNavGameSystem header.

#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"
#include "tier1/utlmap.h"
#include "tier1/utlvector.h"

class CNavMesh; // navlib_volumes.h
struct CNavPreSpawnGroupLoadEvent;
struct IEntityResourceManifest;

// src: RTTI (.?AVCNavPrecacheInfo@@ in server.dll, vtable 0xc79a80);
//      dtor server.dll:0x9dd120 (sizeof 0x28), copy 0x9dd090, clear 0x9dd110 -> 0xbbf100.
struct CNavPrecacheData {
    CUtlVector<uint32_t> m_vecResourceIds; // +0x00 guess: name
    bool m_bHasData;                       // +0x18 guess: name

    void Reset(); // src: server.dll:0xbbf100 (clears count and flag)
};
static_assert(sizeof(CNavPrecacheData) == 0x20, "CNavPrecacheData size");

class CNavPrecacheInfo {
public:
    CNavPrecacheInfo() { m_Data.Reset(); }
    virtual ~CNavPrecacheInfo() {}                                 // slot 0: server.dll:0x9dd120
    virtual void CopyFrom(const CNavPrecacheInfo& other);          // slot 1: server.dll:0x9dd090 guess: name
    virtual void Reset() { m_Data.Reset(); }                       // slot 2: server.dll:0x9dd110 guess: name

    CNavPrecacheData m_Data; // +0x08
};
static_assert(sizeof(CNavPrecacheInfo) == 0x28, "CNavPrecacheInfo size");

struct CNavSpawnGroupChangedEvent {
    const char* m_pszGroupName; // +0x00
    const char* m_pszMapName;   // +0x08
    int32_t m_nGroupType;       // +0x10
};
static_assert(offsetof(CNavSpawnGroupChangedEvent, m_pszMapName) == 0x08, "m_pszMapName");
static_assert(offsetof(CNavSpawnGroupChangedEvent, m_nGroupType) == 0x10, "m_nGroupType");

extern int g_LogChannelNav; // src: server.dll:0x127ebec

// guess: name. The 8-byte value of the per-spawn-group table (server.dll:0xa04310 activates its mesh, 0xa03900 frees it).
struct NavMeshSpawnGroupEntry_t {
    CNavMesh* m_pNavMesh;
};

CNavMesh* NavMeshFactory(); // src: public SDK nav_mesh_factory.h name; server.dll:0xa18ae0 (allocates and returns the game's mesh)
bool LoadNavPrecacheInfo(const char* pszMapName, CNavMesh* (*pfnFactory)(), CNavPrecacheInfo* pOutInfo); // src: server.dll:0xbbf530 guess: name

// RTTI gives IGameSystem as the only base (no CAutoGameSystem), so the class implements every slot itself.
class CNavGameSystem : public IGameSystem {
public:
    CNavGameSystem();                                                      // inlined into the factory server.dll:0xa40fa0
    void GameInit(const EventGameInit_t& msg) override;                                              // slot 3: server.dll:0xa038b0
    void GameShutdown(const EventGameShutdown_t& msg) override;                                          // slot 4: server.dll:0xa03900
    bool Init() override; void PostInit() override; void Shutdown() override;
    void GamePostInit(const EventGamePostInit_t& msg) override;
    void GamePreShutdown(const EventGamePreShutdown_t& msg) override;
    void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override;
    void ClientDisconnect(const EventClientDisconnect_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override;
    void v19() override; void v20() override; void v21() override; void v22() override; void v23() override;
    void v24() override; void v25() override; void v26() override; void v27() override; void v28() override;
    void v29() override; void v30() override; void v31() override; void v32() override; void v33() override;
    const char* GetName() override; void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override; void v37() override;
    ~CNavGameSystem() override;                                            // slot 38: server.dll:0xa03800
    virtual void NavSlot39();                                              // slot 39: server.dll:0x095180, empty
    virtual void ActivateNavMesh(NavMeshSpawnGroupEntry_t* pEntry, bool bIsDefaultGroup); // slot 40: server.dll:0xa04310 guess: name
    virtual bool ShouldPrecacheNavMesh();                                  // slot 41 (+0x148): server.dll:0x095290 guess: name
    virtual void OnPrecacheNavMesh(uint32_t hSpawnGroup, void* pPrerequisites, IEntityResourceManifest* pManifest, CNavPrecacheInfo* pPrecacheInfo); // slot 42 (+0x150): server.dll:0x095180 guess: name

    void PreSpawnGroupLoad(const CNavPreSpawnGroupLoadEvent* pEvent);      // server.dll:0xa03c30 (504 B, 5 chunks)
    void ActiveSpawnGroupChanged(const CNavSpawnGroupChangedEvent* pEvent); // server.dll:0xa04400 (126 B)
    void SwitchNavMesh(const char* pszMapName, bool bIsDefaultGroup);      // src: server.dll:0xa04320

    void* m_pReserved10;                                                   // +0x10 guess: only cleared (factory server.dll:0xa40fa0)
    CUtlMap<uint32_t, NavMeshSpawnGroupEntry_t*, uint16_t> m_mapSpawnGroupNavMeshes; // +0x18 guess: name; unsigned key (less function server.dll:0x1f0270 uses setb)
    CNavMesh* m_pDefaultNavMesh;                                           // +0x40 guess: name
};
static_assert(offsetof(CNavGameSystem, m_mapSpawnGroupNavMeshes) == 0x18, "m_mapSpawnGroupNavMeshes");
static_assert(offsetof(CNavGameSystem, m_pDefaultNavMesh) == 0x40, "m_pDefaultNavMesh");
static_assert(sizeof(CNavGameSystem) == 0x48, "CNavGameSystem size");
