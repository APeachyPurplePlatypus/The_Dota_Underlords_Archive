// src: str "SV:  CDOTAGCServerSystem - adding listener\n"
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_gcsystem.h"
#include "../../include/source2/tier1/tier1_appinterfaces.h"

extern int LOG_SPAWNGROUP;                 // server.dll:0x127ebec, the default channel of the server module
extern CGCClientSystem* g_pGCClientSystem; // server.dll:0x12bdac8

void Server_SaveCrashSentinel(); // server.dll:0x39efb0 guess: name, from its str "Saving crash sentinel: %s\n"

// server.dll:0x31c2c0 (270 B)
void CDACServerGCSystem::PostInitGCClient() {
    m_steamIDServer = g_pEngineServerGC->GetGameServerSteamID();
    if (m_steamIDServer.IsValid()) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP, LS_MESSAGE)) {
            LoggingSystem_Log(LOG_SPAWNGROUP, LS_MESSAGE, "SV:  CDOTAGCServerSystem - adding listener\n");
        }
        g_pGCClientSystem->m_GCClient.AddSOCacheListener(this);
    } else if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP, LS_ASSERT)) {
        LoggingSystem_Log(LOG_SPAWNGROUP, LS_ASSERT, "SV:  CDOTAGCServerSystem - couldn't add listener because Steam wasn't ready\n");
    }
    Server_SaveCrashSentinel();
}
