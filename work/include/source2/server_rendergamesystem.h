#pragma once
// src: RTTI (.?AVCRenderGameSystem@@ in server.dll, vtables 0xe36310, 0xe370e8);
//      reads work/include/source2/entity_common.h read-only.
// Standalone Source 2 server CRenderGameSystem header.

#include <stddef.h>
#include <stdint.h>

#include "tier0_threadtools.h"
#include "precache_network_tables_g12.h" // CUtlSlot and IGameSystem

class CViewSetup; // view_setup.h; the stack of views is in render_view_stack.h

// src: imports of tier0.dll. guess: member names
class CThreadMultiWaitEvent {
public:
    __declspec(dllimport) explicit CThreadMultiWaitEvent(bool bInitiallySet);
    __declspec(dllimport) ~CThreadMultiWaitEvent();

    void* m_pHandle;
    void* m_pWaiters;
};
struct ThreadMultiWaitObjectSet;
extern "C" __declspec(dllimport) void ThreadMultiWaitObjectSetDestroy(ThreadMultiWaitObjectSet* pSet);

// src: RTTI .?AVCUtlMultiJobProcessor@@ (one virtual, vtable server.dll:0xe370e8). The constructor server.dll:0x401270
//      initializes the event at +0x08, the wait set, the interlocked count and two flags. guess: member names
class CUtlMultiJobProcessor {
public:
    virtual void ProcessJobs(); // guess: name
    ~CUtlMultiJobProcessor() {
        if (m_pWaitSet)
            ThreadMultiWaitObjectSetDestroy(m_pWaitSet);
    }

    CThreadMultiWaitEvent m_CompletionEvent; // +0x08
    ThreadMultiWaitObjectSet* m_pWaitSet;    // +0x18
    int m_nPending;                          // +0x20
    bool m_bRunning;                         // +0x24
    bool m_bEnabled;                         // +0x25
};
static_assert(sizeof(CUtlMultiJobProcessor) == 0x28, "job processor size");

// src: str "...\\public\\tier1\\utlsignalslot.h"; RTTI of the render system. guess: member names.
// A list of connections with its lock and the ones added while it is locked.
struct SignalConnectionList_t {
    CUtlVectorRaw m_Connections;
    uint32_t m_nLockOwner;
    int m_nLockDepth;
    CUtlVectorRaw m_Pending;
};

class CUtlSignaller_Base {
public:
    void* m_pReceiver;
    void (*m_pDisconnect)(void*, CUtlSlot*);
};

class CEventSignature_Void_0;
template <class ID, class Signature> class CEventIDManager_DescriptorDriven {
public:
    CThreadSpinRWLock m_Lock;
    bool (*m_Less)(ID, ID);
    CUtlMemoryRaw m_Nodes;
    int m_nRoot;
    int m_nCount;
    int m_nFirstFree;
    int m_nLastAlloc;
    void* m_pNodes;
};

template <class Manager> class CUtlSignaller_Identified : public CUtlSignaller_Base {
public:
    Manager m_Events;
    SignalConnectionList_t m_Slots;
    SignalConnectionList_t m_Listeners;
};

template <class Manager> class CUtlSignaller : public CUtlSignaller_Identified<Manager> {
public:
    ~CUtlSignaller(); // server.dll:0x410d70, client.dll:0x2d1880
};

typedef CUtlSignaller<CEventIDManager_DescriptorDriven<unsigned, CEventSignature_Void_0> > RenderSignaller_t;

class ToolEvent_SFMRecordingStateChanged;
struct RenderCallbackEntry_t; // client_render_callbacks.h. guess: name

// src: RTTI (server.dll:0x100ab40): IGameSystem +0x00, CUtlMultiJobProcessor +0x10, CUtlSlot +0x38, the signaller +0x70.
class CRenderGameSystem : public IGameSystem, public CUtlSlot, public RenderSignaller_t, public CUtlMultiJobProcessor {
public:
    bool Init() override;
    void PostInit() override;
    void Shutdown() override;
    void GameInit(const EventGameInit_t& msg) override;
    void GameShutdown(const EventGameShutdown_t& msg) override; // client.dll:0x2c1f50
    void GamePostInit(const EventGamePostInit_t& msg) override;
    void GamePreShutdown(const EventGamePreShutdown_t& msg) override;
    void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override;
    void ClientDisconnect(const EventClientDisconnect_t& msg) override;
    // slot 11, GameDeactivate, is recorded as UnregisterRecordingListener (server.dll:0x401580, client.dll:0x2c1e90)
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override; // client.dll:0x2c2250
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override; // client.dll:0x2c2460
    ~CRenderGameSystem() override; // server.dll:0x4013f0, client.dll:0x2c1ce0
    virtual void v39(); // empty in both modules (server.dll:0x95180, client.dll:0x74100)
    // slot 40, server.dll:0x401d80, client.dll:0x2c27a0: writes a field of 4 bits of the entry. guess: name, type of nFlags
    virtual void SetRenderCallbackSplitscreenFlags(RenderCallbackEntry_t* pEntry, uint32_t nFlags);

    static void OnRecordingStateChanged(CRenderGameSystem*, const ToolEvent_SFMRecordingStateChanged*);
    void UnregisterRecordingListener();
    void Push2DView(const CViewSetup& view, uint32_t nFlags); // server.dll:0x402340, client.dll:0x2c5280 (200 B)
    void Push3DView(const CViewSetup& view, uint32_t nFlags); // server.dll:0x4021b0, client.dll:0x2c50f0 (389 B)
    void PopView();                                           // server.dll:0x402410, client.dll:0x2c5350 (364 B)

    // guess: names. The constructor (server.dll:0x401270) clears +0x13a..+0x13e
    bool m_bRendering;     // +0x138
    bool m_bDrawingView;   // +0x139
    uint16_t m_nFrame13a;  // +0x13a guess: name; both take the scene frame counter at activation (client.dll:0x2c1d60)
    uint16_t m_nFrame13c;  // +0x13c guess: name
    bool m_bRecording;     // +0x13e server.dll:0x401dc0 copies the flag of the recording message here
};
static_assert(offsetof(CRenderGameSystem, m_CompletionEvent) == 0x18, "CRenderGameSystem event");
static_assert(offsetof(CRenderGameSystem, m_Events) == 0x80, "CRenderGameSystem signaller");
static_assert(offsetof(CRenderGameSystem, m_bRecording) == 0x13e, "CRenderGameSystem::m_bRecording");
static_assert(sizeof(CRenderGameSystem) == 0x140, "CRenderGameSystem size");
