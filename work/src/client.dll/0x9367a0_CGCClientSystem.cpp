// src: RTTI (.?AVCGCClientSystem@@ in client.dll & server.dll;
//      str "+dev_simulate_gcdown" @ 0xeb8368,
//      str "CGCClientSystem - no ISteamClient interface!\n" @ 0xeb8380,
//      str "CGCClientSystem - failed to init GCClient!\n" @ 0xeb83b0;
//      imp:steam_api64.dll!SteamInternal_ContextInit, SteamAPI_GetHSteamUser, SteamAPI_GetHSteamPipe;
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, LoggingSystem_Log, UnregisterMobileEventListener,
//      RegisterMobileEventListener, CommandLine)
// Reconstructed Source 2 CGCClientSystem straight-line methods (5 RVAs in client.dll + 3 twins in server.dll):
//   Init (0x936820, 33 B), PostInit (0x936850, 211 B), Shutdown (0x936930, 43 B),
//   InitGC (0x9369a0, 198 B), FrameUpdate (0x936a90, 33 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/tier0_commandline.h"
#include "../../include/source2/gc_client_system.h"

extern "C" {
__declspec(dllimport) void** SteamInternal_ContextInit(void* pContextInitData);
__declspec(dllimport) int32_t SteamAPI_GetHSteamUser();
__declspec(dllimport) int32_t SteamAPI_GetHSteamPipe();
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int32_t nChannelID, int32_t eSeverity);
__declspec(dllimport) void LoggingSystem_Log(int32_t nChannelID, int32_t eSeverity, const char* pMsg, ...);
__declspec(dllimport) void RegisterMobileEventListener(IMobileEventListener* pListener);
__declspec(dllimport) void UnregisterMobileEventListener(IMobileEventListener* pListener);
}

extern void* g_SteamClientContextInit;    // src: client.dll:0x107f3e8
extern int32_t g_nLogChannelGCClient;     // src: client.dll:0x111b704
extern bool g_bGCClientSystemAutoConnect; // src: client.dll:0x10c9e29

class IGCClientEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69();
    virtual uint32_t GetAppID(); // slot 70 (+0x230)
};
extern IGCClientEngine* g_pGCClientEngine; // src: client.dll:0x118e828

class IGCInventoryMgr {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41();
    virtual void OnGCConnected(); // slot 42 (+0x150)
};
extern IGCInventoryMgr g_GCInventoryMgr; // src: client.dll:0x10aef80

// client.dll:0x936820 (33 B), server.dll:0x9dc720 (33 B)
bool CGCClientSystem::Init() {
    RegisterMobileEventListener(static_cast<IMobileEventListener*>(this));
    return true;
}

// client.dll:0x936850 (211 B)
void CGCClientSystem::PostInit() {
    if (!g_bGCClientSystemAutoConnect || m_bGCInitialized) {
        return;
    }
    if (CommandLine()->FindParm("+dev_simulate_gcdown", nullptr)) {
        m_GCClient.SetSimulateGCDown(true);
    }
    void** pCtx = SteamInternal_ContextInit(&g_SteamClientContextInit);
    if (!*pCtx) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGCClient, 2)) {
            LoggingSystem_Log(g_nLogChannelGCClient, 2, "CGCClientSystem - no ISteamClient interface!\n");
        }
        return;
    }
    PreInitGCClient();
    SetupGCClient();
    PostInitGCClient();
    IGCInventoryMgr* pInvMgr = &g_GCInventoryMgr;
    pInvMgr->OnGCConnected();
}

// client.dll:0x936930 (43 B), server.dll:0x9dc880 (43 B)
void CGCClientSystem::Shutdown() {
    m_GCClient.Uninit();
    UnregisterMobileEventListener(static_cast<IMobileEventListener*>(this));
}

// client.dll:0x9369a0 (198 B)
void CGCClientSystem::InitGC() {
    void* pSteamClient = *SteamInternal_ContextInit(&g_SteamClientContextInit);
    int32_t hUser = SteamAPI_GetHSteamUser();
    int32_t hPipe = SteamAPI_GetHSteamPipe();
    uint32_t nAppID = g_pGCClientEngine->GetAppID();
    if (!pSteamClient) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGCClient, 2)) {
            LoggingSystem_Log(g_nLogChannelGCClient, 2, "CGCClientSystem - no ISteamClient interface!\n");
        }
        return;
    }
    m_bGCInitialized = m_GCClient.BInit(nAppID, pSteamClient, hUser, hPipe);
    if (!m_bGCInitialized) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGCClient, 2)) {
            LoggingSystem_Log(g_nLogChannelGCClient, 2, "CGCClientSystem - failed to init GCClient!\n");
        }
    }
}

// client.dll:0x936a90 (33 B), server.dll:0x9dc9e0 (33 B)
void CGCClientSystem::FrameUpdate(const GCFrameTime_t& dt) {
    GCFrameTime_t copy = dt;
    DispatchFrameUpdate(copy);
}
