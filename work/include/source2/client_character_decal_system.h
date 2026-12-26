#pragma once
// src: RTTI (.?AVCCharacterDecalSystem@@, .?AVCAutoGameSystem@@, .?AVIGameSystem@@,
//      .?AVCGameEventListener@@, .?AVIGameEventListener2@@ in client.dll:0x2abd60, 0x2abe20;
//      vtable 0xd79b48)
// Canonical Source 2 CCharacterDecalSystem header
// (reads gameeventlistener.h & client_flexscene.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventlistener.h"
#include "client_flexscene.h"

class ICharDecalRenderSystem {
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
    virtual void v60(); virtual void v61(); virtual void* CreateDecalState(); // src: guess - slot 62 creates the state destroyed by slot 63
    virtual void DestroyDecalState(void* pState); // slot 63 (+0x1f8)
};

extern ICharDecalRenderSystem* g_pCharDecalRenderSystem; // src: client.dll:0x111bd70

class CCharacterDecalSystem : public CAutoGameSystem, public CGameEventListener {
public:
    virtual bool Init() override { return true; }
    virtual void PostInit() override {}
    virtual void Shutdown() override {}
    virtual void GameInit(const EventGameInit_t& msg) override; // slot 3 (+0x18), client.dll:0x2abdf0
    virtual void GameShutdown(const EventGameShutdown_t& msg) override; // slot 4 (+0x20), client.dll:0x2abe20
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
    virtual void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t&) override {}
    virtual void v19() override {} virtual void v20() override {} virtual void v21() override {}
    virtual void v22() override {} virtual void v23() override {} virtual void v24() override {} virtual void v25() override {}
    virtual void v26() override {} virtual void v27() override {} virtual void v28() override {} virtual void v29() override {}
    virtual void v30() override {} virtual void v31() override {} virtual void v32() override {} virtual void v33() override {}
    const char* GetName() override;
    virtual void SetGameSystemGlobal(IGameSystem* pSystem) override {}
    virtual void v36() override {} virtual void v37() override {}
    virtual ~CCharacterDecalSystem() override; // slot 38 (+0x130), client.dll:0x2abd60

    virtual void FireGameEvent(IGameEvent* pEvent) override {}

    void* m_pSystemContext; // +0x20
    void* m_pDecalState;    // +0x28
};
static_assert(offsetof(CCharacterDecalSystem, m_pDecalState) == 0x28, "CCharacterDecalSystem::m_pDecalState");
static_assert(sizeof(CCharacterDecalSystem) == 0x30, "CCharacterDecalSystem size");
