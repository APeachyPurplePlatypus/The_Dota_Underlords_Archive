// src: RTTI (.?AVCGCClient@GCSDK@@); public GCSDK gcclient.h (CGCClient::~CGCClient)
// server.dll:0xb42940 (558 B)

#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_threadtools.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlmemory.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

class CCallbackBase;
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallback(CCallbackBase* pCallback);

class CCallbackBase {
public:
    CCallbackBase() : m_nCallbackFlags(0), m_iCallback(0) {}
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

protected:
    enum { k_ECallbackFlagsRegistered = 0x01, k_ECallbackFlagsGameServer = 0x02 };
    uint8_t m_nCallbackFlags;
    int m_iCallback;
};

template <int sizeof_P>
class CCallbackImpl : protected CCallbackBase {
public:
    virtual ~CCallbackImpl() {
        if (m_nCallbackFlags & k_ECallbackFlagsRegistered) {
            SteamAPI_UnregisterCallback(this);
        }
    }

protected:
    void Run(void* pvParam) override = 0;
    void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) override { Run(pvParam); }
    int GetCallbackSizeBytes() override { return sizeof_P; }
};

template <class T, class P, bool bGameserver = false>
class CCallback : public CCallbackImpl<sizeof(P)> {
public:
    typedef void (T::*func_t)(P*);
    virtual ~CCallback() {}

protected:
    void Run(void* pvParam) override { (m_pObj->*m_Func)((P*)pvParam); }

    T* m_pObj;
    func_t m_Func;
};

struct SteamServersConnected_t {
    enum { k_iCallback = 101 };
};
struct SteamServerConnectFailure_t {
    enum { k_iCallback = 102 };
    uint32_t m_eResult;
    bool m_bStillRetrying;
};
struct SteamServersDisconnected_t {
    enum { k_iCallback = 103 };
    uint32_t m_eResult;
};
struct GCMessageAvailable_t {
    enum { k_iCallback = 1701 };
    uint32_t m_nMessageSize;
};

class ISteamUser;
class ISteamGameServer;
class ISteamGameCoordinator;

namespace GCSDK {

struct CSOID {
    uint64_t m_ulID;
    uint32_t m_unType;
    uint32_t m_unReserved;
};

class CGCClientSharedObjectCache;
class ISharedObjectListener;

struct GCMessageSpew_t {
    uint32_t m_unMsgType;
    bool m_bQuiet;
};

template <typename K, typename V>
class CClientSOMap {
public:
    ~CClientSOMap(); // src: server.dll:0x2d8e00
    void PurgeAndDeleteElements();

    uint8_t m_LessFunc;
    CUtlMemory<void*, int> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
    void* m_pElements;
};
static_assert(sizeof(CClientSOMap<CSOID, void*>) == 0x30, "CClientSOMap size");

class CWorkItemQueue;
class CWorkThread;
class CCoJob;

class CWorkThreadPool {
public:
    virtual ~CWorkThreadPool();

    char m_szName[32];                         // +0x008
    bool m_bStarted;                           // +0x028
    bool m_bShuttingDown;                      // +0x029
    uint16_t m_nReserved2a;                    // +0x02a
    int32_t m_nPriority;                       // +0x02c
    CWorkItemQueue* m_pQueued;                 // +0x030
    CWorkItemQueue* m_pCompleted;              // +0x038
    CThreadMutex m_MutexCompleted;             // +0x040
    uint64_t m_nPendingState;                  // +0x070
    CUtlVector<void*> m_vecPending;            // +0x078
    bool m_bOrdered;                           // +0x090
    uint64_t m_ulNextSeq;                      // +0x098
    uint64_t m_ulLastQueued;                   // +0x0a0
    uint64_t m_ulLastDispatched;               // +0x0a8
    bool m_bReservedB0;                        // +0x0b0
    CUtlVector<CWorkThread*> m_vecWorkThreads; // +0x0b8
    CThreadMutex m_MutexThreads;               // +0x0d0
    uint64_t m_nTotalDispatched;               // +0x100
    // volatile: atomic thread counter in CWorkThreadPool::BStartOneThread
    volatile long m_nRunningThreads;           // +0x108
    // volatile: set by the stopping thread, polled by workers
    volatile bool m_bExit;                     // +0x10c
    CThreadEvent m_EventNewWorkItem;           // +0x110
    CInterlockedIntT<int> m_cEventSuppressed;  // +0x120
    // volatile: polled by workers
    volatile bool m_bDynamicEnabled;           // +0x124
    bool m_bAllowDynamic;                      // +0x125
    int32_t m_nMinThreads;                     // +0x128
    void* m_pCallback;                         // +0x130
    void* m_pJobNotifyTarget;                  // +0x138
    uint64_t m_nMaxWaitTicks;                  // +0x140
    uint64_t m_ulNextThreadStart;              // +0x148
};
static_assert(sizeof(CWorkThreadPool) == 0x150, "CWorkThreadPool size");

class CJobImplClassMgr {
public:
    ~CJobImplClassMgr(); // src: server.dll:0xb56970

    CWorkThreadPool m_WorkThreadPool;              // +0x000
    CUtlHashMapLarge<uint64_t, CCoJob*> m_mapJobs; // +0x150
};
static_assert(sizeof(CJobImplClassMgr) == 0x1a8, "CJobImplClassMgr size");

class CGCClient;
static CGCClient* s_pGCClient = nullptr; // src: server.dll:0x1253ec0

class CGCClient {
public:
    struct SOVersion_t;
    struct PartialSOCache_t;

    virtual ~CGCClient(); // server.dll:0xb42940
    void Uninit();        // src: server.dll:0xb4c4a0

    ISteamUser* m_pSteamUser;                                         // +0x008
    ISteamGameServer* m_pSteamGameServer;                             // +0x010
    ISteamGameCoordinator* m_pMessageDispatcher;                      // +0x018
    CUtlMemory<uint8_t> m_memRecvBuffer;                              // +0x020
    CJobImplClassMgr m_JobMgr;                                        // +0x030
    CClientSOMap<CSOID, CGCClientSharedObjectCache*> m_mapSOCache;    // +0x1d8
    CClientSOMap<CSOID, SOVersion_t*> m_mapSOVersions;                // +0x208
    CUtlVector<GCMessageSpew_t> m_vecMessageSpew;                     // +0x238
    CClientSOMap<CSOID, PartialSOCache_t*> m_mapPartialSOCache;       // +0x250
    CUtlVector<ISharedObjectListener*> m_vecListeners;                // +0x280
    CUtlString m_strLauncherType;                                     // +0x298
    uint64_t m_ulSessionAux;                                          // +0x2a0
    uint64_t m_ulTimeLastHello;                                       // +0x2a8
    uint64_t m_ulTimeStatusChanged;                                   // +0x2b0
    uint64_t m_ulTimeLoggedOn;                                        // +0x2b8
    uint32_t m_unAppID;                                               // +0x2c0
    int32_t m_eConnectionStatus;                                      // +0x2c4
    bool m_bGameServer;                                               // +0x2c8
    bool m_bSimulateGCDown;                                           // +0x2c9
    int32_t m_nHelloVersion;                                          // +0x2cc
    int32_t m_nHelloVersionSent;                                      // +0x2d0
    bool m_bRepeatHello;                                              // +0x2d4
    int32_t m_nHelloField2d8;                                         // +0x2d8
    int32_t m_nHelloField2dc;                                         // +0x2dc
    int32_t m_nQueuePosition;                                         // +0x2e0
    int32_t m_nQueueSize;                                             // +0x2e4
    uint64_t m_ulTimeQueueEntered;                                    // +0x2e8
    uint64_t m_ulTimeQueueExpected;                                   // +0x2f0
    uint64_t m_ulReserved2f8;                                         // +0x2f8
    CCallback<CGCClient, GCMessageAvailable_t> m_CallbackGCMessageAvailable;               // +0x300
    CCallback<CGCClient, SteamServersDisconnected_t> m_CallbackSteamServersDisconnected;   // +0x320
    CCallback<CGCClient, SteamServerConnectFailure_t> m_CallbackSteamServerConnectFailure; // +0x340
    CCallback<CGCClient, SteamServersConnected_t> m_CallbackSteamServersConnected;         // +0x360
};
static_assert(offsetof(CGCClient, m_memRecvBuffer) == 0x20, "m_memRecvBuffer");
static_assert(offsetof(CGCClient, m_JobMgr) == 0x30, "m_JobMgr");
static_assert(offsetof(CGCClient, m_mapSOCache) == 0x1d8, "m_mapSOCache");
static_assert(offsetof(CGCClient, m_mapSOVersions) == 0x208, "m_mapSOVersions");
static_assert(offsetof(CGCClient, m_vecMessageSpew) == 0x238, "m_vecMessageSpew");
static_assert(offsetof(CGCClient, m_mapPartialSOCache) == 0x250, "m_mapPartialSOCache");
static_assert(offsetof(CGCClient, m_vecListeners) == 0x280, "m_vecListeners");
static_assert(offsetof(CGCClient, m_strLauncherType) == 0x298, "m_strLauncherType");
static_assert(offsetof(CGCClient, m_CallbackGCMessageAvailable) == 0x300, "m_CallbackGCMessageAvailable");
static_assert(offsetof(CGCClient, m_CallbackSteamServersConnected) == 0x360, "m_CallbackSteamServersConnected");

CGCClient::~CGCClient() {
    Uninit();
    m_mapSOCache.PurgeAndDeleteElements();
    m_mapSOVersions.PurgeAndDeleteElements();
    if (s_pGCClient == this) {
        s_pGCClient = nullptr;
    }
}

} // namespace GCSDK
