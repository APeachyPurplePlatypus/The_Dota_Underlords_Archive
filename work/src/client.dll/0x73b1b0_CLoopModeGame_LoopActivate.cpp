// src: RTTI .?AVCLoopModeGame@@ (vtable client.dll:0xe59500 slot 2 +0x10 -> client.dll:0x73b1b0);
//      str "%s:  CLoopModeGame::OnFirstMapLoaded\n" (0xe5a7e8), "CL" (0xd6d9f4);
//      sibling server.dll:0x761610 (CLoopModeGame::LoopActivate).

#include "source2/loop_mode_game_class.h"
#include "source2/network_client_service.h"
#include "source2/interfaces/iinputservice.h"
#include "source2/interfaces/itoolgamesimulationdispatcher.h"
#include "source2/client_prop_vr_hand.h"
#include "source2/server_entities.h"

// src: guess - Source 2 IToolFramework2 (client.dll:0x111be10, inherits IAppSystem 11 slots; matches server.dll:0x761610)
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
    virtual void SetServerActive(bool bActive) = 0; // slot 57 (+0x1c8, client.dll:0x73b2d3)
};

// src: RTTI tool_event_handlers.h; constructed at client.dll:0x737590 (size 0x38)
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

extern float g_flTickInterval;             // src: client.dll:0x10a2cc8
extern int32_t g_nLastSimulationTick;      // src: client.dll:0x11818a0 guess: name
extern int32_t g_nPrevSimulationTick;      // src: client.dll:0x1181898 guess: name
extern bool g_bLoopModeActive;             // src: client.dll:0x118dad1 guess: name
extern bool g_bFirstMapLoaded;             // src: client.dll:0x118dad0 guess: name
extern IToolFramework2* g_pToolFramework2; // src: client.dll:0x111be10

extern void LoopActivateAllSystems(const void* pConfig, bool bBackgroundMap); // src: client.dll:0x296470

// client.dll:0x73b1b0 (382 B)
void CLoopModeGame::LoopActivate(void* pEvent, void* pContext) {
    m_pSpawnGroupMgr = g_pNetworkClientService->GetNetworkGameClient();
    if (m_pSpawnGroupMgr) {
        static_cast<INetworkGameClient*>(m_pSpawnGroupMgr)->OnLoopActivate();
    }

    g_flTickInterval = gpGlobals->m_flTickInterval;

    if (m_pWorldSession) {
        m_pWorldSession->Activate(pEvent, pContext, false);
    }

    LoopActivateAllSystems(pEvent, IsPaused());

    int nTickCount = gpGlobals->m_nTickCount;
    g_nLastSimulationTick = nTickCount;
    g_nPrevSimulationTick = nTickCount;

    if (!m_bBackgroundMap) {
        if (!g_pVRSystemB || !g_pVRSystemB->IsActive()) {
            g_pInputService->SetRelativeMouseMode(true);
        }
    }

    g_bLoopModeActive = true;
    g_pGameEntitySystem->ExecuteQueuedDeletionAndCreation(false);

    if (g_pToolEventSystem) {
        m_pSceneViewHelper = new CToolGameEventHandler();
    }

    if (g_pToolFramework2) {
        g_pToolFramework2->SetServerActive(false);
    }

    m_bActivated = true;

    if (!g_bFirstMapLoaded) {
        if (LoggingSystem_IsChannelEnabled(LOG_LOOPMODE_GAME, LS_MESSAGE)) {
            LoggingSystem_Log(LOG_LOOPMODE_GAME, LS_MESSAGE, "%s:  CLoopModeGame::OnFirstMapLoaded\n", "CL");
        }
        g_bFirstMapLoaded = true;
    }
}
