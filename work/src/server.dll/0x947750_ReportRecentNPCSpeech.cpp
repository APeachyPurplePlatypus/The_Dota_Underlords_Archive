// src: str ("Recent NPC speech:\n", "   time: %6.3f   sound name: %s   scene: %s\n", "Current time: %6.3f\n");
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log);
//      Source SDK 2013 game/server/sceneentity.cpp ReportRecentNPCSpeech (or DisplayRecentNPCSpeech).
// Reconstructed Source 2 server ReportRecentNPCSpeech (server.dll:0x947750, 331 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"

struct RecentNPCSpeech_t {
    float time;           // +0x000
    char name[512];       // +0x004
    char sceneName[128];  // +0x204
};
static_assert(sizeof(RecentNPCSpeech_t) == 0x284, "RecentNPCSpeech_t size");

extern int g_nLogChoreoChannel; // src: server.dll:0x1286438
extern int GetRecentNPCSpeech(RecentNPCSpeech_t results[5]); // src: guess - server.dll:0x9473f0

// server.dll:0x947750 (331 B)
void ReportRecentNPCSpeech() {
    RecentNPCSpeech_t results[5];
    int nCount = GetRecentNPCSpeech(results);
    if (LoggingSystem_IsChannelEnabled(g_nLogChoreoChannel, LS_WARNING)) {
        LoggingSystem_Log(g_nLogChoreoChannel, LS_WARNING, "Recent NPC speech:\n");
    }
    for (int i = 0; i < nCount; ++i) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChoreoChannel, LS_WARNING)) {
            LoggingSystem_Log(g_nLogChoreoChannel, LS_WARNING, "   time: %6.3f   sound name: %s   scene: %s\n",
                results[i].time, results[i].name, results[i].sceneName);
        }
    }
    if (LoggingSystem_IsChannelEnabled(g_nLogChoreoChannel, LS_WARNING)) {
        LoggingSystem_Log(g_nLogChoreoChannel, LS_WARNING, "Current time: %6.3f\n",
            !gpGlobals ? 0.0f : gpGlobals->GetCurTime());
    }
}
