// src: RTTI (.?AVCDACPortraitWorldSystem@@ @ client.dll:0xd4a4a0, .?AVIGameSystem@@;
//      imp:tier0.dll!??1CThreadMutex@@QEAA@XZ @ 0xc89c80, imp:tier0.dll!g_pMemAlloc)
// Reconstructed Source 2 CDACPortraitWorldSystem:
//   ~CDACPortraitWorldSystem (0x1f3970, 177 B), OnSpawnGroupLoaded (0x1f3be0, 158 B; str "SpawnGroupLoaded").
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/entity_common.h"
#include "../../include/source2/gameeventmanager.h"
#include "../../include/source2/panorama_event_parse.h"
#include "../../include/source2/tier0_threadtools.h"

// guess: class shape (event descriptor), as in 0x1d4d40_SpawnGroupLoaded_MakeEvent.cpp; name from the registered event string.
class SpawnGroupLoaded {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9378

    // out-of-line copy: client.dll:0x1d4d40
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int hSpawnGroup) {
        return new panorama::CUIEvent1<unsigned int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, hSpawnGroup);
    }
};

// guess: names. The argument of game system slot 15; the spawn group handle is the only member this function reads.
struct GameSystemEvent_t {
    void* m_pSpawnGroupData[2]; // +0x00 guess: not read here
    uint32_t m_hSpawnGroup;     // +0x10
};

// src: RTTI (.?AVCDACPortraitWorldSystem@@, client.dll:0xd4a4a0, sizeof 0x68)
class CDACPortraitWorldSystem : public IGameSystem {
public:
    virtual bool Init() override { return true; }
    virtual void PostInit() override {}
    virtual void Shutdown() override {}
    virtual void GameInit(const EventGameInit_t&) override {}
    virtual void GameShutdown(const EventGameShutdown_t&) override {}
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
    virtual ~CDACPortraitWorldSystem() override;

    void OnSpawnGroupLoaded(const GameSystemEvent_t* pEvent); // the body of slot 15, PostSpawnGroupLoad

    uint8_t m_OpaqueHeader[0x08];           // +0x10..+0x18 // RULE-EXCEPTION: filler-member, opaque base game-system state before m_vecPortraits (+0x18)
    CUtlVectorMemAlloc<void*> m_vecPortraits; // +0x18..+0x30
    CThreadMutex m_Mutex;                   // +0x30..+0x60
    uint8_t m_OpaqueTail[0x08];             // +0x60..+0x68 // RULE-EXCEPTION: filler-member, opaque portrait world tail state (sizeof 0x68)
};
static_assert(offsetof(CDACPortraitWorldSystem, m_vecPortraits) == 0x18, "m_vecPortraits offset");
static_assert(offsetof(CDACPortraitWorldSystem, m_Mutex) == 0x30, "m_Mutex offset");
static_assert(sizeof(CDACPortraitWorldSystem) == 0x68, "CDACPortraitWorldSystem size");

// client.dll:0x1f3970 (177 B)
CDACPortraitWorldSystem::~CDACPortraitWorldSystem() {}

// client.dll:0x1f3be0 (158 B) guess: name
void CDACPortraitWorldSystem::OnSpawnGroupLoaded(const GameSystemEvent_t* pEvent) {
    panorama::IUIEngine* pEngine = g_pUIEngine;
    if (pEngine)
        pEngine->DispatchEvent(SpawnGroupLoaded::MakeEvent(nullptr, pEvent->m_hSpawnGroup));
}

// The static instance, client.dll:0x10a9380 (0x68 bytes).
// src: str "CDACPortraitWorldSystem" (game-system factory record client.dll:0x10a93f8 points at this object);
//      the variable name is a guess from that string.
// Its dynamic initializer is client.dll 0x01b2f0 (35 B: the member mutex constructor at +0x30, then atexit) and its atexit
// destructor is client.dll 0xc71f30 (164 B, .text$yd). With the instance in this file every row needs
// 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast (plus the /I flags): on 14.29.30037 without /Ob3 the deleting
// destructor above no longer inlines the member destructors.
CDACPortraitWorldSystem g_DACPortraitWorldSystem;
