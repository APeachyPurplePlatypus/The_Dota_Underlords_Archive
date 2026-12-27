// game/shared/loopmodegame.cpp (client build)
// src: RTTI .?AVCLoopModeGame@@ (slot 2 of its ILoopModeGameSharedState vtable, client.dll:0xe59550);
//      str "--CLoopModeGame::ReceivedServerInfo", "++CLoopModeGame::SetWorldSession", "--CLoopModeGame::SetWorldSession", "defaultSession".
//      LevelInitPreEntity is expanded in it: public Source SDK 2013 cdll_client_int.cpp (CHLClient::LevelInitPreEntity), same order.
#include "source2/client_dac_input.h"
#include "source2/client_loopmodegame.h"
#include "source2/client_particle_mgr.h"
#include "source2/client_spawngroup_mgr.h"
#include "source2/client_vieweffects.h"
#include "source2/client_viewrender.h"
#include "source2/gameentitysystem.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/network_client_service.h"
#include "source2/tier0_memalloc.h"
#include "networkbasetypes.pb.h"

// The interface "GameConfigClientV001". guess: names of the slots
class IClientGameConfiguration {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0;
    virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0; virtual void v09() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0;
    virtual bool OnServerInfo(const CSVCMsg_GameSessionConfiguration& config) = 0; // slot 21 (+0xa8)
    virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual bool AddPrerequisites(const CSVCMsg_GameSessionConfiguration& config, IPrerequisiteRegistry* pRegistry) = 0; // slot 25 (+0xc8)
};
extern IClientGameConfiguration* g_pClientGameConfiguration; // src: client.dll:0x1183018 guess: name

static CDACInput* const input = &g_DACInput; // public SDK name

class ITempEnts { // Source SDK c_te_legacytempents.h, client.dll vtable 0xea55a8
public:
    virtual ~ITempEnts();
    virtual void Init();      // slot 1 (+0x08)
    virtual void Shutdown();  // slot 2 (+0x10)
    virtual void LevelInit(); // slot 3 (+0x18)
};
extern ITempEnts g_TempEnts; // src: client.dll:0x10c8060
static ITempEnts* const tempents = &g_TempEnts;

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040
extern bool g_bLevelInitialized; // src: client.dll:0x1131fa9 (public SDK cdll_client_int.cpp)

void AddGameSystemsInOrder(); // src: client.dll:0x73a190 guess: name; registers "GameRulesGameSystem", "RenderGameSystem", ...

// src: str "%s:  IGameSystem::LoopInitAllSystems(start)" and "%s:  IGameSystem::LoopPostInitAllSystems(start)\n"
bool IGameSystem_LoopInitAllSystems(const CSVCMsg_GameSessionConfiguration& config, IPrerequisiteRegistry* pRegistry);     // client.dll:0x295b90
bool IGameSystem_LoopPostInitAllSystems(const CSVCMsg_GameSessionConfiguration& config, IPrerequisiteRegistry* pRegistry); // client.dll:0x296320

static inline void ResetToneMapping(float flScale) { // public SDK view.cpp has the function under this name
    IWorldSession* pWorldSession = g_pLoopModeGameSharedState->GetWorldSession();
    if (!pWorldSession) {
        return;
    }
    IWorldGroupRenderer* pRenderer = pWorldSession->GetWorldGroupRenderer(WorldGroupId_t());
    if (pRenderer) {
        pRenderer->ResetToneMapping(flScale);
    }
}

static inline void LevelInitPreEntity() {
    if (g_bLevelInitialized) {
        return;
    }
    g_bLevelInitialized = true;

    g_pEngineClient->ResetClientEngineState();
    input->LevelInit();
    GetViewEffects()->LevelInit();
    ParticleMgr()->UpdateSimulationTime();
    view->LevelInit();
    tempents->LevelInit();
    ResetToneMapping(1.0f);
}

inline void CLoopModeGame::SetWorldSession(IWorldSession* pWorldSession) {
    if (pWorldSession == m_pWorldSession) {
        return;
    }
    if (m_pWorldSession) {
        m_pWorldSession->Release("--CLoopModeGame::SetWorldSession");
    }
    m_pWorldSession = pWorldSession;
    if (m_pWorldSession) {
        m_pWorldSession->AddRef("++CLoopModeGame::SetWorldSession");
        m_pWorldSession->SetRenderingPipelines(g_pGameRenderingPipeline, g_pSecondRenderingPipeline);
        m_pWorldSession->SetSceneListener(nullptr);
    }
}

// client.dll:0x73b820 (958 B)
bool CLoopModeGame::ReceivedServerInfo(const CSVCMsg_GameSessionConfiguration& config, IPrerequisiteRegistry* pRegistry) {
    if (!m_pManifestPrerequisite) {
        m_pManifestPrerequisite = new CResourceManifestPrerequisite();
        m_pManifestPrerequisite->AddRef();
    }

    IWorldSession* pWorldSession = g_pEngineToClient->LoadWorldSession("defaultSession", m_pManifestPrerequisite);
    SetWorldSession(pWorldSession);
    pWorldSession->Release("--CLoopModeGame::ReceivedServerInfo");

    m_bHeadless = config.is_headless();
    m_bTransition = config.is_transition();
    m_bBackgroundMap = config.is_background_map();
    if (g_pGameEntitySystem) {
        g_pGameEntitySystem->m_bLoadingSaveGame = config.is_loadsavegame();
    }

    m_nInitStage = 1;
    AddGameSystemsInOrder();
    if (!g_pClientGameConfiguration->OnServerInfo(config)) {
        return false;
    }
    m_nInitStage = 2;
    if (!IGameSystem_LoopInitAllSystems(config, pRegistry)) {
        return false;
    }
    m_nInitStage = 3;
    if (!IGameSystem_LoopPostInitAllSystems(config, pRegistry)) {
        return false;
    }
    if (!g_pClientGameConfiguration->AddPrerequisites(config, pRegistry)) {
        return false;
    }
    pRegistry->RegisterPrerequisite(m_pManifestPrerequisite);
    g_pNetworkClientService->SetSpawnGroupMgr(g_pSpawnGroupMgr);
    LevelInitPreEntity();
    return true;
}
