#pragma once
// src: RTTI (.?AVCEnvVolumetricFogControllerSystem@@, .?AVCAutoGameSystem@@, .?AVIGameSystem@@,
//      .?AVCGameEventListener@@, .?AVIGameEventListener2@@ in client.dll:0x286be0, 0x2880b0, 0x288150, 0x288180;
//      vtable 0xd6d830; str "player_teleport_finish" @ 0xd62b10, "game_newmap" @ 0xd64378)
// Canonical Source 2 CEnvVolumetricFogControllerSystem header
// (reads gameeventlistener.h, client_flexscene.h, client_env_volumetric_fog.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventlistener.h"
#include "client_flexscene.h"
#include "client_env_volumetric_fog.h"

class IVolFogEngineClient {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32();
    virtual int32_t GetEngineMode(); // slot 33 (+0x108)
};

class IVolFogResource {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void ForceRefresh(); // slot 5 (+0x28)
};

class IVolFogSceneWorld {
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
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual IVolFogResource* GetVolumetricFogResource(int32_t nIndex); // slot 43 (+0x158)
};

class IVolFogRenderSystem {
public:
    virtual IVolFogSceneWorld* GetActiveSceneWorld(); // slot 0 (+0x00)
};

extern IVolFogEngineClient* g_pVolFogEngineClient; // src: client.dll:0x111bb40
extern IVolFogRenderSystem* g_pVolFogRenderSystem; // src: client.dll:0x118dae0
extern void VolFog_UpdateActiveController(C_EnvVolumetricFogController* pController); // src: client.dll:0x288d20

class CEnvVolumetricFogControllerSystem : public CAutoGameSystem, public CGameEventListener {
public:
    virtual bool Init() override { return true; }
    virtual void PostInit() override {}
    virtual void Shutdown() override {}
    virtual void GameInit(const EventGameInit_t&) override {}
    virtual void GameShutdown(const EventGameShutdown_t& msg) override; // slot 4 (+0x20), client.dll:0x288150
    virtual void GamePostInit(const EventGamePostInit_t&) override {}
    virtual void GamePreShutdown(const EventGamePreShutdown_t&) override {}
    virtual void BuildGameSessionManifest(const EventBuildGameSessionManifest_t&) override {}
    virtual void GameActivate(const EventGameActivate_t&) override {}
    virtual void ClientFullySignedOn(const EventClientFullySignedOn_t&) override {}
    virtual void ClientDisconnect(const EventClientDisconnect_t&) override {}
    virtual void GameDeactivate(const EventGameDeactivate_t&) override {}
    virtual void SpawnGroupPrecache(const EventSpawnGroupPrecache_t&) override {}
    virtual void SpawnGroupUncache(const EventSpawnGroupUncache_t&) override {}
    virtual void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t&) override {}
    virtual void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t&) override {}
    virtual void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t&) override {}
    virtual void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t&) override {}
    virtual void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t&) override {} virtual void v19() override {}
    virtual void v20() override; // slot 20 (+0xa0), client.dll:0x2880b0
    virtual void v21() override {}
    virtual void v22() override {} virtual void v23() override {} virtual void v24() override {} virtual void v25() override {}
    virtual void v26() override {} virtual void v27() override {} virtual void v28() override {} virtual void v29() override {}
    virtual void v30() override {} virtual void v31() override {} virtual void v32() override {} virtual void v33() override {}
    const char* GetName() override;
    virtual void SetGameSystemGlobal(IGameSystem* pSystem) override {}
    virtual void v36() override {} virtual void v37() override {}
    virtual ~CEnvVolumetricFogControllerSystem() override; // slot 38 (+0x130), client.dll:0x286be0

    virtual void FireGameEvent(IGameEvent* pEvent) override; // client.dll:0x288180

    void* m_pSystemContext;                           // +0x20
    C_EnvVolumetricFogController* m_pActiveController;// +0x28
    int32_t m_nLastForceRefreshCount;                 // +0x30
    int32_t m_nReserved34;                            // +0x34
};
static_assert(offsetof(CEnvVolumetricFogControllerSystem, m_pActiveController) == 0x28, "CEnvVolumetricFogControllerSystem::m_pActiveController");
static_assert(offsetof(CEnvVolumetricFogControllerSystem, m_nLastForceRefreshCount) == 0x30, "CEnvVolumetricFogControllerSystem::m_nLastForceRefreshCount");
static_assert(sizeof(CEnvVolumetricFogControllerSystem) == 0x38, "CEnvVolumetricFogControllerSystem size");
