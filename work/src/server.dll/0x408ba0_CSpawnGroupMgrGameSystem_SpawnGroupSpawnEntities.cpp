// src: RTTI .?AVCSpawnGroupMgrGameSystem@@ (IGameSpawnGroupMgr slot 5, server.dll:0x408ba0);
//      str "%s:  SpawnGroupSpawnEntities\n".
#include "source2/server_spawngroup_mgr.h"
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

// server.dll:0x40a500 (202 B) — same TU in shipped so MSVC inlines it into SpawnGroupSpawnEntities.
SpawnGroupEntry_t* CSpawnGroupMgrGameSystem::FindSpawnGroup(SpawnGroupHandle_t hSpawnGroup) {
    int i = m_mapGroups.FindKey(hSpawnGroup);
    if (i == m_mapGroups.InvalidIndex())
        return nullptr;
    return m_mapGroups[i];
}

// server.dll:0x408ba0 (542 B, 3 chunks)
void CSpawnGroupMgrGameSystem::SpawnGroupSpawnEntities(SpawnGroupHandle_t hSpawnGroup) {
    if (m_bDeferSpawnEntities) {
        if (hSpawnGroup != 1) {
            m_vecGroups.AddToTail(hSpawnGroup);
        } else {
            m_vecGroups.AddToHead(hSpawnGroup);
        }
        return;
    }

    SpawnGroupEntry_t* pEntry = FindSpawnGroup(hSpawnGroup);

    LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_SYSTEM, LS_MESSAGE)
        ? LoggingSystem_Log(LOG_SPAWNGROUP_SYSTEM, LS_MESSAGE, "%s:  SpawnGroupSpawnEntities\n",
                            pEntry->GetDescription().Get())
        : 0;

    SpawnGroupSpawnEntitiesInternal(hSpawnGroup);
}

// Shipped keeps CUtlVector<SpawnGroupHandle_t>::InsertBefore (server.dll:0x4145a0) out-of-line because
// it has multiple callers in the real TU (0x408ba0, 0x40b0b0); instantiating sibling InsertAfter mirrors that.
template int CUtlVector<SpawnGroupHandle_t>::InsertAfter(int, const SpawnGroupHandle_t&);
