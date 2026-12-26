// src: RTTI (`??_7CHLTVDirector@@6B@`, `.?AVCGameEventListener@@`, `.?AVIGameSystem@@`, `.?AVIHLTVDirector@@`);
//      str (`"hltv_versioninfo"`, `"version"`, `"hltv_chase"`, `"target1"`, `"target2"`, `"distance"`, `"phi"`, `"theta"`, `"ineye"`);
//      imp:vstdlib.dll!RandomFloat.
// Area: game | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CHLTVDirector translation unit (hltvdirector.cpp).

#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_entities.h"
#include "../../include/source2/gameeventlistener.h"

extern "C" __declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal);

extern ConVar* g_pHltvAutoCameraCvar; // server.dll:0x12858e8

class alignas(16) IHLTVDirector {
public:
    virtual ~IHLTVDirector() {}
    virtual void SendVersionInfo(); // server.dll:0x86acd0 (113 B)
};
static_assert(sizeof(IHLTVDirector) == 0x10, "IHLTVDirector size");

struct CHLTVEventQueue {
    ~CHLTVEventQueue(); // server.dll:0x2d8e00
    uint64_t m_aTreeStorage[7]; // +0x388..+0x3c0 (56 B)
};
static_assert(sizeof(CHLTVEventQueue) == 0x38, "CHLTVEventQueue size");

class CHLTVDirector : public CGameEventListener, public IGameSystem, public IHLTVDirector {
public:
    virtual ~CHLTVDirector() override; // server.dll:0x86a260 (165 B)
    virtual void FireGameEvent(IGameEvent* event) override;
    virtual void DirSlot2(); virtual void DirSlot3(); virtual void DirSlot4(); virtual void DirSlot5();
    virtual void StartCameraManShot(int nMode); // slot 6 (+0x30)
    virtual void StartBestFixedCameraShot();    // slot 7 (+0x38)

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
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; void v19() override; void v20() override; void v21() override;
    void v22() override; void v23() override; void v24() override; void v25() override;
    void v26() override; void v27() override; void v28() override; void v29() override;
    void v30() override; void v31() override; void v32() override; void v33() override;
    const char* GetName() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override; void v37() override;

    void SendVersionInfo() override; // server.dll:0x86acd0 (113 B)
    void StartRandomShot();          // server.dll:0x86ba90 (130 B)

    void BroadcastEvent(IGameEvent* pEvent, bool bForce); // server.dll:0x86aa20

    void* m_pHLTVServer;             // +0x28
    int32_t m_nDelayTicks;           // +0x30
    int32_t m_nBroadcastTick;        // +0x34
    int32_t m_nNextAnalyzeTick;      // +0x38
    int32_t m_nCurrentTick;          // +0x3c
    int32_t m_iPVSEntity;            // +0x40
    Vector m_vPVSOrigin;             // +0x44
    int32_t m_iCameraMan;            // +0x50
    int32_t m_nCameraMode;           // +0x54
    int32_t m_nCameraTarget;         // +0x58
    int32_t m_nLastCameraTick;       // +0x5c
    int32_t m_nNextShotTick;         // +0x60
    int32_t m_nLastPlayerCount;      // +0x64
    int32_t m_aCameraEntityIds[198]; // +0x68..+0x380
    int32_t m_iCameraManIndex;       // +0x380
    int32_t m_nCameraManReserved;    // +0x384
    CHLTVEventQueue m_EventHistory;  // +0x388..+0x3c0
};
static_assert(offsetof(CHLTVDirector, m_nCurrentTick) == 0x3c, "CHLTVDirector::m_nCurrentTick");
static_assert(offsetof(CHLTVDirector, m_iPVSEntity) == 0x40, "CHLTVDirector::m_iPVSEntity");
static_assert(offsetof(CHLTVDirector, m_nNextShotTick) == 0x60, "CHLTVDirector::m_nNextShotTick");
static_assert(offsetof(CHLTVDirector, m_EventHistory) == 0x388, "CHLTVDirector::m_EventHistory");
static_assert(sizeof(CHLTVDirector) == 0x3c0, "CHLTVDirector size");

// server.dll:0x86a260 (165 B)
CHLTVDirector::~CHLTVDirector() {
}

// server.dll:0x86acd0 (113 B)
void CHLTVDirector::SendVersionInfo() {
    IGameEvent* pEvent = g_pGameEventManager->CreateEvent("hltv_versioninfo", true);
    if (pEvent) {
        pEvent->SetInt("version", 1);
        BroadcastEvent(pEvent, false);
        g_pGameEventManager->FreeEvent(pEvent);
    }
}

// server.dll:0x86ba90 (130 B)
void CHLTVDirector::StartRandomShot() {
    int nToTick = m_nCurrentTick + static_cast<int>(5.0f / gpGlobals->m_flTickInterval + 0.5f);
    m_nNextShotTick = (m_nNextShotTick < nToTick) ? m_nNextShotTick : nToTick;
    if (RandomFloat(0.0f, 1.0f) >= 0.25f || g_pHltvAutoCameraCvar->m_nValue == 0) {
        StartBestFixedCameraShot();
        return;
    }
    StartCameraManShot(0);
}
