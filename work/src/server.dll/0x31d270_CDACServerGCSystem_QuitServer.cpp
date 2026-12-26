// src: str "QuitServer called for reason \"%s\"\n"
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_gcsystem.h"

enum { k_eServerState_Quit = 4 }; // guess: name

// server.dll:0x31d270 (212 B)
void CDACServerGCSystem::QuitServer(const char* pszReason) {
    if (g_GCServerLogPath.m_pString && g_GCServerLogPath.m_pString[0] != '\0') {
        Server_RemoveGCLogFile(g_GCServerLogPath.m_pString);
        g_GCServerLogPath.Purge();
    }
    Warning("QuitServer called for reason \"%s\"\n", pszReason);
    if (m_eServerState != k_eServerState_Quit) {
        if (Server_IsGCOfflineMode()) {
            Warning("QuitServer() executing \"quit\"\n");
            g_pEngineServerGC->ServerCommand("quit\n");
            m_eServerState = k_eServerState_Quit;
        } else {
            Warning("QuitServer() executing \"disconnect\"\n");
            g_pEngineServerGC->ServerCommand("disconnect\n");
        }
    } else {
        Warning("QuitServer() called while already terminating\n");
    }
}
