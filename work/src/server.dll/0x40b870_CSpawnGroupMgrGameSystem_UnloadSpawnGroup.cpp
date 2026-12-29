// src: RTTI .?AVCSpawnGroupMgrGameSystem@@ (IGameSpawnGroupMgr slot 8, server.dll:0x40b870);
//      str "CSpawnGroupMgrGameSystem::UnloadSpawnGroup:  queueing unload of spawn group %s(%s)\n", "CO-%u".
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

static const SpawnGroupHandle_t CLIENT_ONLY_SPAWN_GROUP = 0x80000000; // guess: name

static inline bool IsClientOnlySpawnGroup(SpawnGroupHandle_t hSpawnGroup) { // guess: name
    return hSpawnGroup >= CLIENT_ONLY_SPAWN_GROUP && hSpawnGroup != 0xffffffff;
}

static inline CUtlString SpawnGroupHandleToString(SpawnGroupHandle_t hSpawnGroup) { // guess: name
    CUtlString str;
    bool bClientOnly = IsClientOnlySpawnGroup(hSpawnGroup);
    str.Format(!bClientOnly ? "%u" : "CO-%u", bClientOnly ? hSpawnGroup - CLIENT_ONLY_SPAWN_GROUP : hSpawnGroup);
    return str;
}

// server.dll:0x40b870 (508 B, 5 chunks)
void CSpawnGroupMgrGameSystem::UnloadSpawnGroup(SpawnGroupHandle_t hSpawnGroup) {
    for (int i = 0; i < m_vecPendingGroups.Count(); ++i) {
        if (m_vecPendingGroups[i] == hSpawnGroup)
            return;
    }

    m_vecPendingGroups.AddToTail(hSpawnGroup);

    LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_SYSTEM, LS_MESSAGE)
        ? LoggingSystem_Log(LOG_SPAWNGROUP_SYSTEM, LS_MESSAGE,
                            "CSpawnGroupMgrGameSystem::UnloadSpawnGroup:  queueing unload of spawn group %s(%s)\n",
                            GetSpawnGroupName(hSpawnGroup), SpawnGroupHandleToString(hSpawnGroup).Get())
        : 0;
}
