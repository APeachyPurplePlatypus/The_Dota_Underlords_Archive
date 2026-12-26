// src: RTTI .?AVCGCClientSystem@@; str "CGCClientSystem - no ISteamClient interface!\n"; the client form is client.dll:0x9367a0
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/engine_server_gc.h"
#include "../../include/source2/gc_client_system.h"
#include "../../include/source2/tier1/convar.h"
#include "../../include/source2/interfaces/iapplication.h"
#include "../../include/source2/tier0_commandline.h"

extern "C" {
__declspec(dllimport) void LoggingSystem_Log(int nChannelID, LoggingSeverity_t eSeverity, const char* pMsg, ...); // tier0.dll
__declspec(dllimport) void** SteamInternal_ContextInit(void* pContextInitData); // steam_api64.dll
__declspec(dllimport) int32_t SteamGameServer_GetHSteamUser();
__declspec(dllimport) int32_t SteamGameServer_GetHSteamPipe();
}

extern void* g_SteamGameServerContextInit; // server.dll:0x11723f8
extern int g_nLogGCSDK;                    // server.dll:0x1253eac
extern ConVar gc_secret_key;               // server.dll:0x128e3c0

enum { k_nRunModeServer = 2 }; // guess: name

// server.dll:0x9dc750 (303 B)
void CGCClientSystem::ConnectGC() {
    if (g_pApplication->GetRunMode() != k_nRunModeServer && m_bGCInitialized) {
        m_bGCInitialized = false;
        SetupGCClient();
        return;
    }
    if (m_bGCInitialized) {
        return;
    }

    if (CommandLine()->FindParm("+sv_dev_simulate_gcdown")) {
        m_GCClient.SetSimulateGCDown(true);
    }
    const char* pszSecret = gc_secret_key.GetString();
    if (pszSecret && pszSecret[0]) {
        m_GCClient.SetGCSecret(pszSecret);
    }

    if (!*SteamInternal_ContextInit(&g_SteamGameServerContextInit)) {
        if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_ASSERT)) {
            LoggingSystem_Log(g_nLogGCSDK, LS_ASSERT, "CGCClientSystem - no ISteamClient interface!\n");
        }
        return;
    }
    PreInitGCClient();
    SetupGCClient();
    PostInitGCClient();
}

// server.dll:0x9dc8f0 (198 B, vtable 0xde7308 slot 41)
void CGCClientSystem::SetupGCClient() {
    void* pSteamClient = *SteamInternal_ContextInit(&g_SteamGameServerContextInit);
    int32_t hUser = SteamGameServer_GetHSteamUser();
    int32_t hPipe = SteamGameServer_GetHSteamPipe();
    uint32_t nAppID = g_pEngineServerGC->GetGCAppID();
    if (!pSteamClient) {
        if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_ASSERT)) {
            LoggingSystem_Log(g_nLogGCSDK, LS_ASSERT, "CGCClientSystem - no ISteamClient interface!\n");
        }
        return;
    }
    m_bGCInitialized = m_GCClient.BInit(nAppID, pSteamClient, hUser, hPipe);
    if (!m_bGCInitialized) {
        if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_ASSERT)) {
            LoggingSystem_Log(g_nLogGCSDK, LS_ASSERT, "CGCClientSystem - failed to init GCClient!\n");
        }
    }
}
