// src: RTTI .?AVCLoopModeGame@@ (vtable server.dll:0xef1c28 slot 2 +0x10 -> server.dll:0x761610);
//      str "SV:  CSpawnGroupMgrGameSystem::ExecuteQueuedSpawnEntityCalls(count=%d)\n" (0xe327b0),
//          "%s:  CLoopModeGame::OnFirstMapLoaded\n" (0xeec1b8), "SV" (0xe26174).

#include "source2/loop_mode_game_class.h"
#include "source2/interfaces/inetworkserverservice.h"
#include "source2/interfaces/itoolgamesimulationdispatcher.h"
#include "source2/server_entities.h"
#include "source2/server_spawngroup_mgr.h"

// src: guess - Source 2 INetworkGameServer (returned by INetworkServerService::GetIGameServer)
class INetworkGameServer {
public:
    virtual ~INetworkGameServer() = 0;
    virtual void InitServer() = 0;
    virtual void ShutdownServer() = 0;
    virtual void ClearServer() = 0;
    virtual void UpdateServer() = 0;
    virtual void SetMaxClients() = 0;
    virtual void GetMaxClients() = 0;
    virtual void OnLoopActivate() = 0;      // slot 7 (+0x38, server.dll:0x761653)
    virtual void StartServer() = 0;
    virtual void StopServer() = 0;
    virtual void PauseServer() = 0;
    virtual void UnpauseServer() = 0;
    virtual void GetServerState() = 0;
    virtual void GetTick() = 0;
    virtual void GetTickInterval() = 0;
    virtual void GetTime() = 0;
    virtual void GetMapName() = 0;
    virtual void GetMapGroupName() = 0;
    virtual void GetClientCount() = 0;
    virtual void GetNumFakeClients() = 0;
    virtual void GetNumProxies() = 0;
    virtual void IsDedicated() = 0;
    virtual void IsMultiplayer() = 0;
    virtual void IsPaused() = 0;
    virtual void IsActive() = 0;
    virtual void IsLoading() = 0;
    virtual void IsHLTV() = 0;
    virtual void IsReplay() = 0;
    virtual void GetSpawnCount() = 0;
    virtual void GetWorldSession() = 0;
    virtual void GetSpawnGroupMgr() = 0;
    virtual void PrepareSpawnGroups() = 0;
    virtual void ActivateSpawnGroups() = 0; // slot 32 (+0x100, server.dll:0x76178e)
};

// src: guess - Source 2 IToolFramework2 (server.dll:0x1254510, inherits IAppSystem 11 slots)
class IToolFramework2 : public IAppSystem {
public:
    virtual void ToolInit() = 0;
    virtual void ToolShutdown() = 0;
    virtual void PreInit() = 0;
    virtual void PostInit() = 0;
    virtual void PreShutdown() = 0;
    virtual void PostShutdown() = 0;
    virtual void Think() = 0;
    virtual void ServerLevelInitPreEntity() = 0;
    virtual void ServerLevelInitPostEntity() = 0;
    virtual void ServerLevelShutdownPreEntity() = 0;
    virtual void ServerLevelShutdownPostEntity() = 0;
    virtual void ServerFrameUpdatePreEntityThink() = 0;
    virtual void ServerFrameUpdatePostEntityThink() = 0;
    virtual void ServerPreClientUpdate() = 0;
    virtual void ServerPreSetupVisibility() = 0;
    virtual void ClientLevelInitPreEntity() = 0;
    virtual void ClientLevelInitPostEntity() = 0;
    virtual void ClientLevelShutdownPreEntity() = 0;
    virtual void ClientLevelShutdownPostEntity() = 0;
    virtual void ClientPreRender() = 0;
    virtual void ClientPostRender() = 0;
    virtual void ClientSetupEngineView() = 0;
    virtual void ClientRender3D() = 0;
    virtual void ClientPostToolMessage() = 0;
    virtual void ServerPostToolMessage() = 0;
    virtual void IsInToolMode() = 0;
    virtual void SwitchToTool() = 0;
    virtual void IsTopmostTool() = 0;
    virtual void GetToolSystem() = 0;
    virtual void GetTopmostTool() = 0;
    virtual void ShowCursor() = 0;
    virtual void IsCursorVisible() = 0;
    virtual void SetFullscreen() = 0;
    virtual void IsFullscreen() = 0;
    virtual void SetViewport() = 0;
    virtual void GetViewport() = 0;
    virtual void RegisterTool() = 0;
    virtual void UnregisterTool() = 0;
    virtual void LoadTools() = 0;
    virtual void UnloadTools() = 0;
    virtual void OnFocusChanged() = 0;
    virtual void OnWindowResized() = 0;
    virtual void OnKeyEvent() = 0;
    virtual void OnMouseEvent() = 0;
    virtual void OnInputEvent() = 0;
    virtual void GetCurrentToolName() = 0;
    virtual void GetCurrentTool() = 0;
    virtual void SetServerActive(bool bActive) = 0; // slot 57 (+0x1c8, server.dll:0x761807)
};

// src: RTTI tool_event_handlers.h; constructed at server.dll:0x75cff0 (size 0x38)
class CToolGameEventHandler {
public:
    CToolGameEventHandler();
    void* m_pState0;
    void* m_pState1;
    void* m_pState2;
    void* m_pState3;
    void* m_pState4;
    void* m_pState5;
    void* m_pState6;
};
static_assert(sizeof(CToolGameEventHandler) == 0x38, "CToolGameEventHandler size");

extern float g_flTickInterval;                  // src: server.dll:0x11ea3c0 guess: name
extern bool g_bLoopModeActive;                  // src: server.dll:0x12b37e1 guess: name
extern bool g_bFirstMapLoaded;                  // src: server.dll:0x12b37e0 guess: name
extern int LOG_SPAWN_GROUP;                     // src: server.dll:0x1278cdc
extern ConVar* developer;                       // src: server.dll:0x12b5fa8
extern ConVar g_cvarResetOnActivate;            // src: server.dll:0x1288a00 guess: name
extern IToolFramework2* g_pToolFramework2;      // src: server.dll:0x1254510

extern void LoopActivateAllSystems(const void* pConfig, bool bBackgroundMap); // src: server.dll:0x3da090

static inline void ExecuteQueuedSpawnEntityCalls(CSpawnGroupMgrGameSystem* pMgr) {
    pMgr->m_bDeferSpawnEntities = false;
    if (LoggingSystem_IsChannelEnabled(LOG_SPAWN_GROUP, LS_MESSAGE)) {
        LoggingSystem_Log(LOG_SPAWN_GROUP, LS_MESSAGE,
                          "SV:  CSpawnGroupMgrGameSystem::ExecuteQueuedSpawnEntityCalls(count=%d)\n",
                          pMgr->m_vecGroups.Count());
    }
    int nCount = pMgr->m_vecGroups.Count();
    for (int i = 0; i < nCount; ++i) {
        pMgr->SpawnGroupSpawnEntities(pMgr->m_vecGroups[i]);
    }
    pMgr->m_vecGroups.Purge();
}

// server.dll:0x761610 (607 B)
void CLoopModeGame::LoopActivate(void* pEvent, void* pContext) {
    m_pSpawnGroupMgr = g_pNetworkServerService->GetIGameServer();
    if (m_pSpawnGroupMgr) {
        static_cast<INetworkGameServer*>(m_pSpawnGroupMgr)->OnLoopActivate();
    }

    g_flTickInterval = gpGlobals->m_flTickInterval;

    if (m_pWorldSession) {
        m_pWorldSession->Activate(pEvent, pContext, true);
    }

    LoopActivateAllSystems(pEvent, IsPaused());

    g_bLoopModeActive = true;
    g_pGameEntitySystem->ExecuteQueuedDeletionAndCreation(false);

    if (m_pWorldSession) {
        ExecuteQueuedSpawnEntityCalls(g_pSpawnGroupMgr);
        g_pSpawnGroupMgr->ActivateSpawnGroup(m_nWorldGroupId);
        if (m_pSpawnGroupMgr) {
            static_cast<INetworkGameServer*>(m_pSpawnGroupMgr)->ActivateSpawnGroups();
        }
        if (developer->GetInt() == 0) {
            g_cvarResetOnActivate.SetValue(0);
        }
    }

    if (g_pToolEventSystem) {
        m_pSceneViewHelper = new CToolGameEventHandler();
    }

    if (g_pToolFramework2) {
        g_pToolFramework2->SetServerActive(true);
    }

    m_bActivated = true;

    if (g_pGameEntitySystem) {
        g_pGameEntitySystem->m_bLoadingSaveGame = false;
    }

    if (!g_bFirstMapLoaded) {
        if (LoggingSystem_IsChannelEnabled(LOG_LOOPMODE_GAME, LS_MESSAGE)) {
            LoggingSystem_Log(LOG_LOOPMODE_GAME, LS_MESSAGE, "%s:  CLoopModeGame::OnFirstMapLoaded\n", "SV");
        }
        g_bFirstMapLoaded = true;
    }
}
