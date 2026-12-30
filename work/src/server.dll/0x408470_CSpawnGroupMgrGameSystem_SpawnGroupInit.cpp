// src: RTTI .?AVCSpawnGroupMgrGameSystem@@ (IGameSpawnGroupMgr slot 2, server.dll:0x408470);
//      str "%s:  SpawnGroupInit\n", "%s:  SpawnGroupPrecache\n";
//      dispatches EventSpawnGroupPrecache_t via IGameSystem::SpawnGroupPrecache.
#include "source2/server_spawngroup_mgr.h"
#include "source2/client_fake_spawn_group.h"
#include "source2/gameentitysystem.h"
#include "source2/gamesystem_events.h"
#include "source2/tier1/utlstring.h"

struct LoggingColor_t {
    uint8_t r, g, b, a;
    LoggingColor_t(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}
};

__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);                    // src: imp:tier0.dll
__declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll
__declspec(dllimport) int LoggingSystem_RegisterLoggingChannel(const char* pName, void (*pfnRegisterTags)(int), int flags,
                                                               LoggingSeverity_t minimumSeverity, LoggingColor_t spewColor); // src: imp:tier0.dll

// src: server.dll:0x057e10 -> server.dll:0x1278cdc (`DEFINE_LOGGING_CHANNEL_NO_TAGS(LOG_SPAWN_GROUP, "SpawnGroup", 0, LS_WARNING, Color(75, 245, 138, 255))`)
static int LOG_SPAWNGROUP_SYSTEM =
    LoggingSystem_RegisterLoggingChannel("SpawnGroup", nullptr, 0, static_cast<LoggingSeverity_t>(2), LoggingColor_t(75, 245, 138, 255));

// src: server.dll:0x408470 (EventSpawnGroupPrecache_t built on stack at rsp+0x20, passed to IGameSystem::SpawnGroupPrecache)
struct EventSpawnGroupPrecache_t {
    CUtlString m_strSpawnGroupName;        // +0x00
    CUtlString m_strEntityLumpName;        // +0x08
    SpawnGroupHandle_t m_hSpawnGroup;      // +0x10
    WorldGroupId_t m_worldGroupId;         // +0x14
    int m_nEntityCount;                    // +0x18
    const void* m_pEntities;               // +0x20
    void* m_pConfig;                       // +0x28
    IEntityResourceManifest* m_pManifest;  // +0x30
    void* m_pPrerequisites;                // +0x38
};
static_assert(offsetof(EventSpawnGroupPrecache_t, m_hSpawnGroup) == 0x10, "m_hSpawnGroup");
static_assert(offsetof(EventSpawnGroupPrecache_t, m_worldGroupId) == 0x14, "m_worldGroupId");
static_assert(offsetof(EventSpawnGroupPrecache_t, m_pManifest) == 0x30, "m_pManifest");
static_assert(sizeof(EventSpawnGroupPrecache_t) == 0x40, "EventSpawnGroupPrecache_t size");

// server.dll:0x40a500 (202 B) — same TU in shipped so MSVC inlines it into SpawnGroupInit.
SpawnGroupEntry_t* CSpawnGroupMgrGameSystem::FindSpawnGroup(SpawnGroupHandle_t hSpawnGroup) {
    int i = m_mapGroups.FindKey(hSpawnGroup);
    if (i == m_mapGroups.InvalidIndex())
        return nullptr;
    return m_mapGroups[i];
}

static inline WorldGroupId_t GetSpawnGroupWorldGroupId(SpawnGroupEntry_t* pEntry) {
    CSpawnGroupDesc desc;
    pEntry->m_pSpawnGroup->CopySpawnGroupDesc(&desc);
    return desc.m_nFlags70;
}

// server.dll:0x408470 (960 B)
void CSpawnGroupMgrGameSystem::SpawnGroupInit(SpawnGroupHandle_t hSpawnGroup, IEntityResourceManifest* pManifest,
                                              void* pPrerequisites, void* pConfig) {
    SpawnGroupEntry_t* pEntry = FindSpawnGroup(hSpawnGroup);
    if (!pEntry)
        return;

    LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_SYSTEM, LS_MESSAGE)
        ? LoggingSystem_Log(LOG_SPAWNGROUP_SYSTEM, LS_MESSAGE, "%s:  SpawnGroupInit\n",
                            pEntry->GetDescription().Get())
        : 0;

    m_bAllowPrecache = true;

    ISpawnGroupEntityList* pEntityList = pEntry->m_pSpawnGroup->GetEntityList();

    EventSpawnGroupPrecache_t msg;
    msg.m_strSpawnGroupName = pEntry->m_pSpawnGroup->GetName();
    msg.m_strEntityLumpName = pEntry->m_pSpawnGroup->GetEntityLumpName();
    msg.m_hSpawnGroup = hSpawnGroup;
    msg.m_worldGroupId = GetSpawnGroupWorldGroupId(pEntry);
    if (pEntityList) {
        msg.m_nEntityCount = pEntityList->GetCount();
        msg.m_pEntities = (msg.m_nEntityCount > 0) ? pEntityList->GetElements() : nullptr;
    } else {
        msg.m_nEntityCount = 0;
        msg.m_pEntities = nullptr;
    }
    msg.m_pManifest = pManifest;
    msg.m_pPrerequisites = pPrerequisites;
    msg.m_pConfig = pConfig;

    LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_SYSTEM, LS_MESSAGE)
        ? LoggingSystem_Log(LOG_SPAWNGROUP_SYSTEM, LS_MESSAGE, "%s:  SpawnGroupPrecache\n",
                            pEntry->GetDescription().Get())
        : 0;

    DispatchGameSystemEvent<EventSpawnGroupPrecache_t, &IGameSystem::SpawnGroupPrecache>(msg);

    m_bAllowPrecache = false;
    pEntry->m_bUnk8 = true;
}
