#pragma once

#include "clientmode_shared.h"

// src: RTTI, client.dll vftable 0xe821f8. Keep the declaration identical
// to the expanded factory declaration in tus/gamesystem_factory_instances.cpp.
class CClientModeGameSystem : public CBaseGameSystem {
public:
    bool Init() override;
    void PostInit() override;
    void Shutdown() override;
    void GameInit(const EventGameInit_t& msg) override;
    void GameShutdown(const EventGameShutdown_t& msg) override;
    void GamePostInit(const EventGamePostInit_t& msg) override;
    void GamePreShutdown(const EventGamePreShutdown_t& msg) override;
    void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override;
    void ClientDisconnect(const EventClientDisconnect_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override;
    void v19() override;
    void v20() override;
    void v21() override;
    void v22() override;
    void v23() override;
    void v24() override;
    void v25() override;
    void v26() override;
    void v27() override;
    void v28() override;
    void v29() override;
    void v30() override;
    void v31() override;
    void v32() override;
    void v33() override;
    const char* GetName() override;
    void v36() override;
    void v37() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    ~CClientModeGameSystem() override;
};

// src: RTTI, client.dll vftable 0xe2e538. Slot 2 shares the empty body.
class IVModeManager {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
};

class CDACModeManager : public IVModeManager {
public:
    void v000() override;
    void v001() override;
    void v002() override;
    void v003() override;
};

extern CDACModeManager g_DACModeManager; // src: client.dll:0x107f380
extern IClientMode* g_pClientMode; // src: client.dll:0x1162128
