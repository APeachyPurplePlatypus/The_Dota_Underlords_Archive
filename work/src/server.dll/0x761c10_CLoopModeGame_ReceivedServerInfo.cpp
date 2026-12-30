// game/shared/loopmodegame.cpp (server build)
// src: RTTI .?AVCLoopModeGame@@ (slot 2 of its ILoopModeGameSharedState vtable, server.dll:0xef1be8);
//      str "--CLoopModeGame::ReceivedServerInfo", "++CLoopModeGame::SetWorldSession", "--CLoopModeGame::SetWorldSession",
//          "defaultSession", "GameRulesGameSystem", "BodyGameSystem", "PhysicsGameSystem", "PhysicsGameSystemS1",
//          "LightQueryGameSystem".
#include "source2/client_loopmodegame.h"
#include "source2/game_config_dac.h"
#include "source2/gameentitysystem.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/network_client_service.h"
#include "source2/server_spawngroup_mgr.h"
#include "source2/tier0_memalloc.h"
#include "networkbasetypes.pb.h"

extern CBaseConfiguration* g_pGameConfiguration; // src: server.dll:0x12a88d0
extern CGameEntitySystem* g_pGameEntitySystem;   // src: server.dll:0x12538a0

extern CBaseGameSystem g_SoundEmitterSystem;     // src: server.dll:0x11fa5c0 (IGameSystem subobject)
extern CBaseGameSystem g_HLTVDirectorGameSystem; // src: server.dll:0x11f8f60 (CHLTVDirector IGameSystem subobject)

bool IsDedicatedServer(); // src: server.dll:0xbfefc0

// src: str "IGameSystem::Add" (server.dll:0x3d7f40)
void IGameSystem_Add(const char* pszName);

// src: str "%s:  IGameSystem::LoopInitAllSystems(start)" and "%s:  IGameSystem::LoopPostInitAllSystems(start)\n"
bool IGameSystem_LoopInitAllSystems(const CSVCMsg_GameSessionConfiguration& config, IPrerequisiteRegistry* pRegistry);     // server.dll:0x3d98c0
bool IGameSystem_LoopPostInitAllSystems(const CSVCMsg_GameSessionConfiguration& config, IPrerequisiteRegistry* pRegistry); // server.dll:0x3d9f40

static inline void AddGameSystemByInstance(IGameSystem* pSystem) {
    IGameSystem_Add(pSystem->GetName());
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
        if (!IsDedicatedServer()) {
            m_pWorldSession->SetSceneListener(nullptr);
        }
    }
}

// server.dll:0x761c10 (600 B)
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
    IGameSystem_Add("GameRulesGameSystem");
    IGameSystem_Add("BodyGameSystem");
    IGameSystem_Add("PhysicsGameSystem");
    IGameSystem_Add("PhysicsGameSystemS1");
    IGameSystem_Add("LightQueryGameSystem");
    AddGameSystemByInstance(&g_SoundEmitterSystem);
    AddGameSystemByInstance(&g_HLTVDirectorGameSystem);

    if (!g_pGameConfiguration->OnServerInfo(config)) {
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
    if (!g_pGameConfiguration->AddPrerequisites(config, pRegistry)) {
        return false;
    }
    pRegistry->RegisterPrerequisite(m_pManifestPrerequisite);
    g_pNetworkClientService->SetSpawnGroupMgr(g_pSpawnGroupMgr);
    return true;
}
