// src: RTTI (.?AVCRenderGameSystem@@, .?AVIGameSystem@@, .?AVCUtlSlot@@, .?AVCUtlMultiJobProcessor@@);
//      client.dll:0x2c1b60 (375 B) - CRenderGameSystem::CRenderGameSystem
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/tier0_threadtools.h"
#include "source2/tier1/utlrbtree.h"
#include "source2/tier1/utlsignalslot.h"
#include "source2/tier1/utlvector.h"

class CThreadMultiWaitEvent {
public:
    __declspec(dllimport) explicit CThreadMultiWaitEvent(bool bInitiallySet);
    __declspec(dllimport) ~CThreadMultiWaitEvent();
    __declspec(dllimport) void Set();

    void* m_pHandle;
    void* m_pWaiters;
};

struct ThreadMultiWaitObjectSet;
extern "C" __declspec(dllimport) void ThreadMultiWaitObjectSetDestroy(ThreadMultiWaitObjectSet* pSet);

class CUtlMultiJobProcessor {
public:
    CUtlMultiJobProcessor() : m_CompletionEvent(true) {
        m_nPending = 0;
        m_bRunning = false;
        m_bEnabled = false;
        m_pWaitSet = nullptr;
        m_CompletionEvent.Set();
    }
    virtual void ProcessJobs();
    ~CUtlMultiJobProcessor() {
        if (m_pWaitSet)
            ThreadMultiWaitObjectSetDestroy(m_pWaitSet);
    }

    CThreadMultiWaitEvent m_CompletionEvent; // +0x08
    ThreadMultiWaitObjectSet* m_pWaitSet;    // +0x18
    CInterlockedIntT<int> m_nPending;        // +0x20
    bool m_bRunning;                         // +0x24
    bool m_bEnabled;                         // +0x25
};
static_assert(sizeof(CUtlMultiJobProcessor) == 0x28, "CUtlMultiJobProcessor size");

// Out-of-line spin RW lock constructor at client.dll:0xc12200
struct CEventSpinRWLock {
    CEventSpinRWLock();
    uint64_t m_nLockInfo;
    int m_nWriters;
    const char* m_pDebugName;
};
static_assert(sizeof(CEventSpinRWLock) == 0x18, "CEventSpinRWLock size");

struct RenderSignalConnection_t {
    void* m_pSlot;
    void* m_pFunc;
};

struct SignalConnectionList_t {
    SignalConnectionList_t()
        : m_Connections(),
          m_Mutex(),
          m_unk28(0),
          m_unk30(0) {}
    CUtlVector<RenderSignalConnection_t> m_Connections;
    CThreadFastMutex m_Mutex; // +0x18
    uint64_t m_unk28;         // +0x28, as in CUtlSlot
    uint64_t m_unk30;         // +0x30
};
static_assert(sizeof(SignalConnectionList_t) == 0x38, "SignalConnectionList_t size");

class CUtlSignaller_Base {
public:
    CUtlSignaller_Base() : m_pReceiver(nullptr), m_pDisconnect(nullptr) {}
    void* m_pReceiver;
    void (*m_pDisconnect)(void*, CUtlSlot*);
};

struct RenderEventDescriptorNode_t {
    uint64_t m_nId;
    void* m_pDescriptor;
    void* m_pHandler;
    void* m_pContext;
};
static_assert(sizeof(RenderEventDescriptorNode_t) == 0x20, "RenderEventDescriptorNode_t size");

extern bool RenderEventDescriptorLess(const RenderEventDescriptorNode_t& a, const RenderEventDescriptorNode_t& b); // src: client.dll:0x086d10
extern void RenderSignallerDisconnect(void* pReceiver, CUtlSlot* pSlot); // src: client.dll:0x2ea980

class CEventSignature_Void_0;
template <class ID, class Signature>
class CEventIDManager_DescriptorDriven {
public:
    CEventIDManager_DescriptorDriven() : m_Lock(), m_Events(0, 1, &RenderEventDescriptorLess) {}
    CEventSpinRWLock m_Lock;
    CUtlRBTree<RenderEventDescriptorNode_t, int> m_Events;
};

template <class Manager>
class CUtlSignaller_Identified : public CUtlSignaller_Base {
public:
    CUtlSignaller_Identified() : CUtlSignaller_Base(), m_Events(), m_Slots(), m_Listeners() {
        m_pReceiver = this;
        m_pDisconnect = &RenderSignallerDisconnect;
    }
    Manager m_Events;
    SignalConnectionList_t m_Slots;
    SignalConnectionList_t m_Listeners;
};

template <class Manager>
class CUtlSignaller : public CUtlSignaller_Identified<Manager> {
public:
    ~CUtlSignaller();
};

typedef CUtlSignaller<CEventIDManager_DescriptorDriven<unsigned, CEventSignature_Void_0> > RenderSignaller_t;

class CRenderGameSystem : public IGameSystem, public CUtlSlot, public RenderSignaller_t, public CUtlMultiJobProcessor {
public:
    CRenderGameSystem();
    ~CRenderGameSystem() override;

    bool m_bRendering;        // +0x138
    bool m_bDrawingView;      // +0x139
    uint16_t m_nSceneFrameA;  // +0x13a
    uint16_t m_nSceneFrameB;  // +0x13c
    bool m_bRecording;        // +0x13e
};
static_assert(offsetof(CRenderGameSystem, m_CompletionEvent) == 0x18, "CRenderGameSystem event");
static_assert(offsetof(CRenderGameSystem, m_Events) == 0x80, "CRenderGameSystem signaller");
static_assert(offsetof(CRenderGameSystem, m_bRecording) == 0x13e, "CRenderGameSystem::m_bRecording");
static_assert(sizeof(CRenderGameSystem) == 0x140, "CRenderGameSystem size");

CRenderGameSystem::CRenderGameSystem() {
    m_bRecording = false;
    m_nSceneFrameA = 0;
    m_nSceneFrameB = 0;
    m_bEnabled = true;
}
