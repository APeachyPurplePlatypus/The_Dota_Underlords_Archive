// src: RTTI (.?AVCNavGameSystem@@ in server.dll, vtable 0xfab610 slot 12);
//      str ("CNavGameSystem::SpawnGroupPrecache (%s)\n", "");
//      RTTI (.?AVCNavPrecacheInfo@@, vtable 0xc79a80);
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log, tier0.dll!g_pMemAlloc);
//      callees server.dll:0xbbf100 (CNavPrecacheData::Reset), 0xbbf530 (LoadNavPrecacheInfo), 0xa18ae0 (NavMeshFactory).
#include "source2/server_nav_gamesystem.h"
#include "source2/server_entities.h"

extern ConVar sv_no_navmesh; // src: server.dll:0x1293800

struct EventSpawnGroupPrecache_t { // src: guess - spawn group precache event layout from server.dll:0xa03a90, 0x816d00
    const char* m_pszSpawnGroupName;       // +0x00
    const char* m_pszEntityLumpName;       // +0x08
    uint32_t m_hSpawnGroup;                // +0x10
    uint32_t m_nSpawnGroupType;            // +0x14
    const char* m_pszWorldName;            // +0x18
    const char* m_pszWorldGroupName;       // +0x20
    void* m_pSpawnGroupDesc;               // +0x28
    IEntityResourceManifest* m_pManifest;  // +0x30
    void* m_pPrerequisites;                // +0x38
};
static_assert(offsetof(EventSpawnGroupPrecache_t, m_hSpawnGroup) == 0x10, "m_hSpawnGroup");
static_assert(offsetof(EventSpawnGroupPrecache_t, m_pManifest) == 0x30, "m_pManifest");
static_assert(offsetof(EventSpawnGroupPrecache_t, m_pPrerequisites) == 0x38, "m_pPrerequisites");

// server.dll:0xa03a90 (415 B, 7 chunks)
void CNavGameSystem::SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) {
    if (LoggingSystem_IsChannelEnabled(g_LogChannelNav, LS_MESSAGE)) {
        const char* pszName = msg.m_pszSpawnGroupName ? msg.m_pszSpawnGroupName : "";
        LoggingSystem_Log(
            g_LogChannelNav,
            LS_MESSAGE,
            "CNavGameSystem::SpawnGroupPrecache (%s)\n",
            pszName);
    }

    if (!ShouldPrecacheNavMesh())
        return;

    if (!msg.m_pszSpawnGroupName || !msg.m_pszSpawnGroupName[0])
        return;

    if (msg.m_pszEntityLumpName && msg.m_pszEntityLumpName[0])
        return;

    IEntityResourceManifest* pManifest = msg.m_pManifest;
    void* pPrerequisites = msg.m_pPrerequisites;
    uint32_t hSpawnGroup = msg.m_hSpawnGroup;

    if (sv_no_navmesh.GetInt() != 0)
        return;

    CNavPrecacheInfo precacheInfo;
    if (LoadNavPrecacheInfo(gpGlobals->m_pszMapName, NavMeshFactory, &precacheInfo)) {
        OnPrecacheNavMesh(hSpawnGroup, pPrerequisites, pManifest, &precacheInfo);
    }
}
