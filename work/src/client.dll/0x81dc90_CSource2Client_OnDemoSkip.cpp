// src: RTTI (.?AVCSource2Client@@ in client.dll, vtable 0xe82b28);
//      str "demo_skip", "playback_tick", "skipto_tick", "instant_replay";
//      ctors/dtors client.dll:0x046c00 (g_ClientDLL dynamic init), 0x819350 (~CSource2Client),
//      0x2abc10 (CTSQueue<CFunctor*, 0>::CTSQueue), 0x2d01d0 (PushItem), 0x2d0370 (Pop).
#include <stddef.h>
#include <stdint.h>

#include "source2/gameeventmanager.h"
#include "source2/tier0_threadtools.h"
#include "source2/tier0_tslist_g13.h"
#include "source2/tier1/functors.h"
#include "source2/tier1/utlstring.h"

IGameEventManager2* g_pGameEventManager2 = nullptr; // src: client.dll:0x118d6a0 (defined in cdll_client_int.cpp)
extern CGameEventManager s_GameEventManager;        // src: client.dll:0x10b3050 (vtable 0xe50bb0)

static CGameEventManager& GameEventManager() { return s_GameEventManager; }

// src: public SDK public/tier0/tslist.h (CTSQueue<CFunctor*, 0> at CSource2Client+0x110)
template <class T, int nAlignment = 0>
class alignas(16) CClientTSQueue {
public:
    struct Node_t {
        Node_t* pNext;
        T elem;
    };

    void PushItem(const T& init); // src: client.dll:0x2d01d0
    Node_t* Pop();                // src: client.dll:0x2d0370

    bool PopItem(T* pResult) {
        Node_t* pNode = Pop();
        if (!pNode)
            return false;
        *pResult = pNode->elem;
        m_FreeNodes.Push(reinterpret_cast<TSLNodeBase_t*>(pNode));
        return true;
    }

    TSLHead_t m_Head;                   // +0x00
    TSLHead_t m_Tail;                   // +0x10
    CInterlockedIntT<int> m_Count;      // +0x20
    alignas(16) CTSListBase m_FreeNodes; // +0x30
};
static_assert(sizeof(CClientTSQueue<CFunctor*, 0>) == 0x40, "CClientTSQueue size");

// src: public SDK tier1/callqueue.h (CCallQueue embedded at CSource2Client+0x110 = client.dll:0x10b9e30)
class CClientCallQueue {
public:
    void DiscardQueuedCalls() {
        m_queue.PushItem(nullptr);
        CFunctor* pFunctor;
        while (m_queue.PopItem(&pFunctor) && pFunctor) {
            pFunctor->Release();
        }
        m_bSkipCall = false;
    }

    CClientTSQueue<CFunctor*, 0> m_queue; // +0x00
    int64_t m_nReserved40;                // +0x40
    int16_t m_nReserved48;                // +0x48
    bool m_bNoQueue;                      // +0x4a
    bool m_bSkipCall;                     // +0x4b
    bool m_bInCall;                       // +0x4c
};
static_assert(offsetof(CClientCallQueue, m_bSkipCall) == 0x4b, "CClientCallQueue::m_bSkipCall offset");

// src: client.dll:0x046c00 / 0x819350 (CUtlVector<T> with m_Size first, sizeof 0x18)
struct CClientVectorStorage {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};
static_assert(sizeof(CClientVectorStorage) == 0x18, "CClientVectorStorage size");

// src: networkbasetypes.pb.h CSVCMsg_GameSessionConfiguration + client.dll:0x046c00 (GameSessionConfiguration_t, sizeof 0x78)
struct GameSessionConfigurationLayout_t {
    void* m_pVTable;               // +0x00
    void* m_pInternalMetadata;     // +0x08
    uint32_t m_nHasBits;           // +0x10
    int32_t m_nCachedSize;         // +0x14
    void* m_pHostname;             // +0x18
    void* m_pSaveGameName;         // +0x20
    void* m_pS1MapName;            // +0x28
    void* m_pGameMode;             // +0x30
    void* m_pServerIpAddress;      // +0x38
    void* m_pData;                 // +0x40
    void* m_pPreviousLevel;        // +0x48
    void* m_pLandmarkName;         // +0x50
    bool m_bIsMultiplayer;         // +0x58
    bool m_bIsLoadSaveGame;        // +0x59
    bool m_bIsBackgroundMap;       // +0x5a
    bool m_bIsHeadless;            // +0x5b
    uint32_t m_nMinClientLimit;    // +0x5c
    uint32_t m_nMaxClientLimit;    // +0x60
    uint32_t m_nMaxClients;        // +0x64
    uint32_t m_nTickInterval;      // +0x68
    bool m_bIsLocalOnly;           // +0x6c
    bool m_bNoSteamServer;         // +0x6d
    bool m_bIsTransition;          // +0x6e
    void* m_pExtraSessionData;     // +0x70
};
static_assert(sizeof(GameSessionConfigurationLayout_t) == 0x78, "GameSessionConfigurationLayout_t size");

// src: RTTI .?AVCSource2Client@@, ctor client.dll:0x046c00 (g_ClientDLL @ 0x10b9d20), dtor 0x819350
class CSource2Client {
public:
    virtual ~CSource2Client();
    virtual void OnDemoSkip(int nPlaybackTick, int nSkipToTick, bool bInstantReplay); // client.dll:0x81dc90

    void* m_pClientOwner;                              // +0x08
    CClientVectorStorage m_AppSystems;                 // +0x10
    int32_t m_nActiveScopeDepth;                       // +0x28
    int32_t m_nConnectFlags;                           // +0x2c guess: name
    void* m_pEngineService;                            // +0x30 guess: name
    void* m_pClientWorld;                              // +0x38 guess: name (zeroed in 0x046c00)
    void* m_pDemoPlayer;                               // +0x40 guess: name (zeroed in 0x046c00)
    void* m_pEntitySystem;                             // +0x48 guess: name (zeroed in 0x046c00)
    CUtlString m_sCurrentMap;                          // +0x50 (purged in ~CSource2Client)
    void* m_pAppSystemFactory;                         // +0x58 (set in CSource2Client::Connect 0x8197d5)
    GameSessionConfigurationLayout_t m_SessionConfig;  // +0x60
    CClientVectorStorage m_ActiveLoops;                // +0xd8 guess: name (destroyed in ~CSource2Client)
    CClientVectorStorage m_PendingLoops;               // +0xf0 guess: name (destroyed in ~CSource2Client)
    CClientCallQueue m_CallQueue;                      // +0x110 (client.dll:0x10b9e30)
};
static_assert(offsetof(CSource2Client, m_CallQueue) == 0x110, "CSource2Client::m_CallQueue offset");

// client.dll:0x81dc90 (247 B)
void CSource2Client::OnDemoSkip(int nPlaybackTick, int nSkipToTick, bool bInstantReplay) {
    m_CallQueue.DiscardQueuedCalls();

    IGameEvent* pEvent = g_pGameEventManager2->CreateEvent("demo_skip", false, nullptr);
    if (pEvent) {
        pEvent->SetInt("playback_tick", nPlaybackTick);
        pEvent->SetInt("skipto_tick", nSkipToTick);
        pEvent->SetBool("instant_replay", bInstantReplay);
        GameEventManager().FireEventClientSide(pEvent);
    }
}
