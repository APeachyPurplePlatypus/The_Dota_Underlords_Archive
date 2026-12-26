// src: RTTI (.?AVCDACServerGCSystem@@, .?AVISharedObjectListener@GCSDK@@ in server.dll, COL 0xffede0);
//      str (`"SOCacheSubscribed owner = %s event=%d\n"`,
//           `"SOCacheUnsubscribed owner = %s event=%d\n"`,
//           `"SOCacheUnsubsribe called for the active lobby"`,
//           `"QuitServer called for reason \"%s\"\n"`,
//           `"QuitServer() executing \"quit\"\n"`, `"quit\n"`,
//           `"QuitServer() executing \"disconnect\"\n"`, `"disconnect\n"`,
//           `"QuitServer() called while already terminating\n"`);
//      imp:tier0.dll!Msg, imp:tier0.dll!Warning;
//      reads work/include/source2/server_gcsystem.h (which reads gc_client_system.h read-only).
// Reconstructed Source 2 server CDACServerGCSystem methods (3 RVAs / 541 B):
//   Shutdown (0x31c0f0, 156 B),
//   SOCacheSubscribed (0x31d6c0, 63 B), SOCacheUnsubscribed (0x31d700, 322 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_gcsystem.h"
#include "../../include/source2/gcsdk_shared_object_cache.h"

// server.dll:0x9dc880 (52 B, recorded from work/src/client.dll/0x9367a0_CGCClientSystem.cpp); expanded in the next function
inline void CGCClientSystem::Shutdown() {
    m_GCClient.Uninit();
    UnregisterMobileEventListener(static_cast<IMobileEventListener*>(this));
}

// server.dll:0x31c0f0 (156 B)
void CDACServerGCSystem::Shutdown() {
    if (g_bDACGameAssertListenerRegistered) {
        UnregisterAssertionFailureListener(&g_DACGameAssertListener);
        g_bDACGameAssertListenerRegistered = false;
    }
    if (g_GCServerLogPath.m_pString && g_GCServerLogPath.m_pString[0]) {
        Server_RemoveGCLogFile(g_GCServerLogPath.m_pString);
        g_GCServerLogPath.Purge();
    }
    StopListeningForAllEvents();
    CGCClientSystem::Shutdown();
}

// server.dll:0x31d6c0 (63 B)
void CDACServerGCSystem::SOCacheSubscribed(GCSDK::CSOID owner, int32_t eEvent) {
    char szBuf[128];
    Msg("SOCacheSubscribed owner = %s event=%d\n", Server_RenderSOID(szBuf, owner), eEvent);
}

// server.dll:0x31d700 (322 B)
void CDACServerGCSystem::SOCacheUnsubscribed(GCSDK::CSOID owner, int32_t eEvent) {
    char szBuf[128];
    Msg("SOCacheUnsubscribed owner = %s event=%d\n", Server_RenderSOID(szBuf, owner), eEvent);
    if (m_pActiveLobby &&
        owner.m_type == m_pActiveLobby->m_nOwnerExtra &&
        owner.m_id == m_pActiveLobby->m_nSteamID64) {
        delete m_pActiveLobby;
        m_pActiveLobby = nullptr;
        if (g_GCServerLogPath.m_pString && g_GCServerLogPath.m_pString[0] != '\0') {
            Server_RemoveGCLogFile(g_GCServerLogPath.m_pString);
            g_GCServerLogPath.Purge();
        }
        Warning("QuitServer called for reason \"%s\"\n", "SOCacheUnsubsribe called for the active lobby");
        if (m_eServerState != 4) {
            if (Server_IsGCOfflineMode()) {
                Warning("QuitServer() executing \"quit\"\n");
                g_pEngineServerGC->ServerCommand("quit\n");
                m_eServerState = 4;
            } else {
                Warning("QuitServer() executing \"disconnect\"\n");
                g_pEngineServerGC->ServerCommand("disconnect\n");
            }
        } else {
            Warning("QuitServer() called while already terminating\n");
        }
    }
}
