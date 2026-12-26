#pragma once
// src: RTTI (.?AVCProtoBufGCClientSendHandler@GCSDK@@, .?AVCGCSOCacheSubscribedJob@GCSDK@@,
//            .?AVCGCSOCacheSubscribedJobUpToDate@GCSDK@@, .?AVCGCSOCreateJob@GCSDK@@,
//            .?AVCGCSOUpdateMultipleJob@GCSDK@@, .?AVCSharedObjectTypeCache@GCSDK@@,
//            .?AVCGCClientSharedObjectCache@GCSDK@@, .?AVCProtoBufMsgBase@GCSDK@@,
//            .?AVCProtoBufNetPacket@GCSDK@@, .?AVCWorkThreadPool@GCSDK@@ in client.dll & server.dll);
//      imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!g_VProfCurrentProfile,
//      imp:tier0.dll!?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z, imp:tier0.dll!?ExitScope@CVProfile@@QEAAXXZ,
//      imp:tier0.dll!?Lock@CThreadMutex@@QEAAXPEBDH@Z, imp:tier0.dll!Plat_RelativeTicks,
//      imp:KERNEL32.dll!LeaveCriticalSection;
//      str "CGCClient", "Steam", "CGCClient - BSendGCMsgToClient (ProtoBuf)",
//          "SharedObjectCache for %s (%d types):\n",
//          "C:\\buildworker\\dac_rel_win64\\build\\src\\gcsdk\\workthreadpool.cpp",
//          "Work Item for Work Pool %s completed but job no longer existed to notify\n", "UNKNOWN".
// Standalone paired 2-DLL GCSDK header
// (reads frozen gcsdk_pbso_p18.h, gcsdk_shared_object_cache.h, gcsdk_protobufmsg.h,
//  gcsdk_gcmessages.pb.h, tier0_memalloc.h, tier0_threadtools.h, loopmodegame.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <intrin.h>

#include "source2/gcsdk_pbso_p18.h"
#include "source2/steamclientpublic.h"
#include "steammessages.pb.h"
#include "source2/tier0_threadtools.h"

extern "C" __declspec(dllimport) uint64_t Plat_RelativeTicks(); // src: imp:tier0.dll!Plat_RelativeTicks

namespace GCSDK {

struct CVProfScopeGuard {
    int m_nEnabled;
    CVProfScopeGuard(const char* pszName, const char* pszGroup)
        : m_nEnabled(g_VProfCurrentProfile.m_nEnabled) {
        if (m_nEnabled != 0) {
            g_VProfCurrentProfile.EnterScope(pszName, 0, pszGroup, false, 4);
        }
    }
    ~CVProfScopeGuard() {
        if (m_nEnabled != 0) {
            g_VProfCurrentProfile.ExitScope();
        }
    }
};

// ---------------------------------------------------------------------------
// 1. Additional CGCClientSOHandler dispatch hooks (used by GC SO jobs)
// ---------------------------------------------------------------------------
struct CGCClientSOExt {
    void OnSOCacheSubscribed(const CMsgSOCacheSubscribed* pMsg);                                        // src: client.dll:0xa92440, server.dll:0xb4a2d0
    void OnSOCacheSubscribedUpToDate(CSOID owner, uint64_t ulVersion, uint32_t unServiceID,
                                     uint64_t ulSyncVersion, int32_t nServiceCount,
                                     const uint32_t* pServiceList, const void* pExtra);                 // src: client.dll:0xa91160, server.dll:0xb48ff0
    void OnSOCreated(const CMsgSOSingleObject* pMsg);                                                   // src: client.dll:0xa93a40, server.dll:0xb4b8d0
    void OnSOMultipleUpdated(const CMsgSOMultipleObjects* pMsg);                                        // src: client.dll:0xa93e00, server.dll:0xb4bc90
    bool BSendGCMsgToClientProto(uint32_t eMsg, const void* pBuf, uint32_t cubBuf);                     // src: client.dll:0xa8c4f0, server.dll:0xb44380

    class CGCClientSharedObjectCache* FindSOCache(CSOID owner); // src: client.dll:0xa8e7f0, server.dll:0xb46680
    bool BSendMessage(CProtoBufMsgBase& msg);            // client:0xa8c4c0, server:0xb44350 (42 B x2)
};

extern CSOID GetSOIDFromProtoMsg(const CMsgSOIDOwner& proto); // src: client.dll:0xa9a6a0, server.dll:0xb3f000
extern bool BSendProtoBufMsgBase(CProtoBufMsgBase* pMsg, const CProtoBufGCClientSendHandler& handler); // src: client.dll:0xa97fb0

// ---------------------------------------------------------------------------
// 2. Paired 2-DLL GCSDK Shared Object Jobs (client.dll + server.dll)
// ---------------------------------------------------------------------------
class CGCSOCacheSubscribedJob : public CGCClientProtoJobState {
public:
    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOCacheSubscribed>& msg); // client:0xa8d2a0, server:0xb45130 (27 B x2)
};

class CGCSOCacheSubscribedJobUpToDate : public CGCClientProtoJobState {
public:
    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOCacheSubscribedUpToDate>& msg); // client:0xa8d2c0, server:0xb45150 (3ch, 190 B x2)
};

class CGCSOCreateJob : public CGCClientProtoJobState {
public:
    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOSingleObject>& msg); // client:0xa8d430, server:0xb452c0 (137 B x2)
};

class CGCSOUpdateMultipleJob : public CGCClientProtoJobState {
public:
    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOMultipleObjects>& msg); // client:0xa8d5e0, server:0xb45470 (134 B x2)
};

// ---------------------------------------------------------------------------
// 3. CSharedObject / CSharedObjectTypeCache / CGCClientSharedObjectCache ops
//    Derives directly from frozen CSharedObjectTypeCache (gcsdk_pbso_p18.h)
//    and frozen CGCClientSharedObjectCache (gcsdk_shared_object_cache.h).
// ---------------------------------------------------------------------------
class CSharedObjectWithType : public CSharedObject {
};

extern void SharedObjectVecAddToTail(int32_t* pVecHeader, CSharedObjectWithType* const& pObj); // src: client:0x0b97f0

struct CSharedObjectVecView {
    int32_t m_nCount;                   // +0x00
    CSharedObject** m_pMemory;  // +0x08
    int32_t m_nAllocationCount;         // +0x10
    int32_t m_nGrowSize;                // +0x14
    CSharedObject* m_pFixed[1]; // +0x18

    void AddToTail(CSharedObjectWithType* const& pObj); // src: client:0x0b97f0
};
static_assert(sizeof(CSharedObjectVecView) == 0x20, "CSharedObjectVecView size");

// Virtual slot dispatch interface matching CSharedObjectTypeCache vtable slots 1, 4, 6
class ISharedObjectTypeCacheDispatch {
public:
    virtual ~ISharedObjectTypeCacheDispatch() = 0;                 // slot 0 (+0x00)
    virtual bool AddObject(CSharedObjectWithType* pObj) = 0;       // slot 1 (+0x08)
    virtual void v02_type() = 0;                                   // slot 2 (+0x10)
    virtual CSharedObject* RemoveObject(const CSharedObject&) = 0; // slot 3 (+0x18)
    virtual void RemoveAllObjectsWithoutDeleting() = 0;            // slot 4 (+0x20)
    virtual void v05_type() = 0;                                   // slot 5 (+0x28)
    virtual void Dump() const = 0;                                 // slot 6 (+0x30)
};

// Derives directly from frozen CSharedObjectTypeCache (gcsdk_pbso_p18.h, sizeof 0x30).
class CSharedObjectTypeCacheOps : public CSharedObjectTypeCache {
public:
    bool AddObject(CSharedObjectWithType* pObj); // client:0xa96350, server:0xb548b0 (86 B x2)
};
static_assert(sizeof(CSharedObjectTypeCacheOps) == 0x30, "CSharedObjectTypeCacheOps size");

// Derives directly from frozen CGCClientSharedObjectCache (gcsdk_shared_object_cache.h, sizeof 0x40).
class CGCClientSOCacheOps : public CGCClientSharedObjectCache {
public:
    bool AddObject(CSharedObjectWithType* pObj);      // client:0xa962f0, server:0xb54850 (85 B x2)
    void Dump() const;                                // client:0xa96670, server:0xb54bd0 (3ch, 146 B x2)
    bool RemoveAllObjectsWithoutDeleting();           // client:0xa96a90, server:0xb54ff0 (3ch, 130 B x2)
};
static_assert(sizeof(CGCClientSOCacheOps) == 0x40, "CGCClientSOCacheOps size");

// ---------------------------------------------------------------------------
// 4. CProtoBufMsgBase & CProtoBufNetPacket destructors + Pool::Free
// ---------------------------------------------------------------------------
struct CRefCountedGCBuffer; // gcsdk_work_p21.h

class CRefCountedNetPacket {
public:
    virtual ~CRefCountedNetPacket() = 0;  // slot 0 (+0x00)
    virtual bool OnFinalRelease() = 0;    // slot 1 (+0x08)

    // volatile: atomic lock xadd refcount decrement (client:0xa97945)
    volatile long m_nRefCount; // +0x08
};
static_assert(offsetof(CRefCountedNetPacket, m_nRefCount) == 0x08, "CRefCountedNetPacket::m_nRefCount");

extern CProtoBufMsgMemoryPoolBase* GetProtoBufHeaderPool(); // src: client:0xa98150, server:0xb53290

// src: RTTI (.?AVIMsgNetPacket@GCSDK@@, vt client:0xcb5a98, server:0xc70f90); method names and member names of the three classes:
//      public Source SDK 2013 gcsdk/netpacket.h, gcsdk/msgprotobuf.h
class IMsgNetPacket {
public:
    IMsgNetPacket() : m_nRefCount(1) {}
    virtual ~IMsgNetPacket() {}
    virtual bool OnFinalRelease() { return true; }       // slot 1: server:0x951f0
    virtual int GetEMsgFormatType() const = 0;           // slot 2: server:0xc8d20, 0x95270
    virtual CRefCountedGCBuffer* GetCNetPacket() const = 0; // slot 3: server:0x296b70
    virtual uint8_t* PubData() const = 0;                // slot 4: server:0xb53990
    virtual uint32_t CubData() const = 0;                // slot 5: server:0xb53250
    virtual uint32_t GetEMsg() const = 0;                // slot 6: server:0x748df0, 0xb56e20
    virtual uint64_t GetSourceJobID() const = 0;         // slot 7: server:0xb534b0, 0xb56e30
    virtual uint64_t GetTargetJobID() const = 0;         // slot 8: server:0xb534d0, 0xb56e50
    virtual void SetTargetJobID(uint64_t ulJobID) = 0;   // slot 9: server:0xb53e10, 0xb57060
    virtual CSteamID GetSteamID() const = 0;             // slot 10: server:0xb534c0, 0xb56e40
    virtual void SetSteamID(CSteamID steamID) = 0;       // slot 11: server:0xb53e00, 0xb57050

    // public SDK tier0/refcount CRefCountServiceBase<true, CRefMT>
    int Release() {
        int nResult = _InterlockedExchangeAdd(&m_nRefCount, -1) - 1;
        if (nResult == 0 && OnFinalRelease()) {
            delete this;
        }
        return nResult;
    }

    long m_nRefCount; // +0x08
};
static_assert(sizeof(IMsgNetPacket) == 0x10, "GCSDK::IMsgNetPacket size");

// src: RTTI (.?AVCProtoBufNetPacket@GCSDK@@, sizeof 0x30; client:0xa97e40, server:0xb52f80)
class CProtoBufNetPacket : public IMsgNetPacket {
public:
    CProtoBufNetPacket(CRefCountedGCBuffer* pNetPacket, GCProtoBufMsgSrc eReplyType, const CSteamID steamID, uint32_t nGCDirIndex,
                       uint32_t msgType);   // client:0xa977c0, server:0xb52900 (342 B x2)
    virtual ~CProtoBufNetPacket() override; // client:0xa97e40, server:0xb52f80 (144 B x2)
    virtual int GetEMsgFormatType() const override;
    virtual CRefCountedGCBuffer* GetCNetPacket() const override;
    virtual uint8_t* PubData() const override;
    virtual uint32_t CubData() const override;
    virtual uint32_t GetEMsg() const override;
    virtual uint64_t GetSourceJobID() const override;
    virtual uint64_t GetTargetJobID() const override;
    virtual void SetTargetJobID(uint64_t ulJobID) override;
    virtual CSteamID GetSteamID() const override;
    virtual void SetSteamID(CSteamID steamID) override;

    bool IsValid() const { return m_bIsValid; }

    CRefCountedGCBuffer* m_pNetPacket; // +0x10
    CMsgProtoBufHeader* m_pHeader;     // +0x18
    CSteamID m_steamID;                // +0x20
    uint32_t m_msgType;                // +0x28
    bool m_bIsValid;                   // +0x2c
};
static_assert(offsetof(CProtoBufNetPacket, m_pNetPacket) == 0x10, "CProtoBufNetPacket::m_pNetPacket");
static_assert(offsetof(CProtoBufNetPacket, m_pHeader) == 0x18, "CProtoBufNetPacket::m_pHeader");
static_assert(sizeof(CProtoBufNetPacket) == 0x30, "CProtoBufNetPacket size");

#pragma pack(push, 1)
// public SDK gcsdk/msgbase.h; offsets read by the CStructNetPacket accessors server:0xb56e20..0xb57070
struct GCMsgHdrEx_t {
    uint32_t m_eMsg;           // +0x00
    uint32_t m_nSrcGCDirIndex; // +0x04 guess: name, not read here
    uint64_t m_ulSteamID;      // +0x08
    uint16_t m_nHdrVersion;    // +0x10
    uint64_t m_JobIDTarget;    // +0x12
    uint64_t m_JobIDSource;    // +0x1a
};
#pragma pack(pop)
static_assert(sizeof(GCMsgHdrEx_t) == 0x22, "GCMsgHdrEx_t size");

// src: RTTI (.?AVCStructNetPacket@GCSDK@@, vt server:0xc725d8), sizeof 0x20 (server:0xb56f32)
class CStructNetPacket : public IMsgNetPacket {
public:
    explicit CStructNetPacket(CRefCountedGCBuffer* pNetPacket); // inlined in server:0xb56e60
    virtual ~CStructNetPacket() override;                       // server:0xb56dd0
    virtual int GetEMsgFormatType() const override;
    virtual CRefCountedGCBuffer* GetCNetPacket() const override;
    virtual uint8_t* PubData() const override;
    virtual uint32_t CubData() const override;
    virtual uint32_t GetEMsg() const override;
    virtual uint64_t GetSourceJobID() const override;
    virtual uint64_t GetTargetJobID() const override;
    virtual void SetTargetJobID(uint64_t ulJobID) override;
    virtual CSteamID GetSteamID() const override;
    virtual void SetSteamID(CSteamID steamID) override;

    CRefCountedGCBuffer* m_pNetPacket; // +0x10
    GCMsgHdrEx_t* m_pHeader;           // +0x18
};
static_assert(sizeof(CStructNetPacket) == 0x20, "CStructNetPacket size");

// ---------------------------------------------------------------------------
// 5. Additional Paired 2-DLL GCSDK helpers (EmitGroup, Job, WorkThreadPool)
// ---------------------------------------------------------------------------
struct CGCEmitString {
    char* m_pString;

    static void PurgeOwned(char** ppStr); // src: client:0xaf4d00
    ~CGCEmitString() {
        if (m_pString) {
            PurgeOwned(&m_pString);
        }
    }
};

struct CGCEmitGroupEntry {
    CGCEmitString m_sName;        // +0x00
    CGCEmitString m_sDesc;        // +0x08
    CGCEmitString m_sChannel;     // +0x10
    CGCEmitString m_sCategory;    // +0x18
    uint64_t m_nFlags;            // +0x20
    uint64_t m_nMinLevel;         // +0x28
    uint64_t m_nMaxLevel;         // +0x30
};
static_assert(sizeof(CGCEmitGroupEntry) == 0x38, "CGCEmitGroupEntry size");

struct CUtlVectorEmitGroupEntry {
    int32_t m_Size;                 // +0x00
    CGCEmitGroupEntry* m_pMemory;   // +0x08
    int32_t m_nAllocationCount;     // +0x10
    int32_t m_nGrowSize;            // +0x14

    void Purge(); // client:0xa9ff00, server:0xb50660 (5ch, 197 B x2)
};
static_assert(sizeof(CUtlVectorEmitGroupEntry) == 0x18, "CUtlVectorEmitGroupEntry size");

// Derives directly from frozen CEmitGroupSO (gcsdk_pbso_p18.h).
struct CEmitGroupWorkPool : public CEmitGroupSO {
    void EmitV(int nFlags, int nLevel, int nVerbose, const char* pszFmt, va_list ap); // src: client:0xaa0380
    void EmitWarning(int nLevel, const char* pszFmt, ...);                            // src: client:0xaa0540
};
extern CEmitGroupWorkPool g_EmitGroupWorkPool; // src: client:0x102eaf0

// Derives directly from frozen CGCClientProtoJobState (gcsdk_pbso_p18.h, sizeof 0x140).
class CGCClientJobStartOps : public CGCClientProtoJobState {
public:
    void InitJob(void* pParam); // src: client:0xbfb5b0
    void Start(void* pParam);   // src: client:0xbfc160
    void StartJobFromUI(void* pParam, int32_t nArg); // client:0xa8a170, server:0xb42000 (37 B x2)
};
static_assert(sizeof(CGCClientJobStartOps) == 0x140, "CGCClientJobStartOps size");

// The element type of the pool's queues (name in the queue's __FUNCTION__ string, client:0xaa4e80), reference counted.
class CWorkItem {
public:
    void AddRef() { ++m_cRef; }

    virtual ~CWorkItem();       // slot 0
    virtual bool DestroyThis(); // slot 1 guess: name; called at zero references (server:0xb58c15), true = delete it
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual bool BOnCompleted(void* pJobMgr); // slot 6 (+0x30)

    CInterlockedIntT<int> m_cRef; // +0x08 guess: name
    uint64_t m_ulSeq;             // +0x10
};
static_assert(offsetof(CWorkItem, m_ulSeq) == 0x10, "CWorkItem::m_ulSeq");

} // namespace GCSDK

template <class T, int nAlignment>
class CTSQueue; // work/src/client.dll/include/tslist_queue.h

namespace GCSDK {

typedef CTSQueue<CWorkItem*, 0> CWorkItemQueue; // guess: name

extern void* GetGCSDKCoJobMgr(); // src: client:0xc0cbb0

// src: RTTI .?AVCWorkThread@GCSDK@@ : CThread (vtable server.dll:0xc72958), sizeof 0xa8 (allocated at server.dll:0xb5870f)
class CWorkThreadPool;
class CWorkThread : public CThread {
    friend class CWorkThreadPool;

public:
    virtual ~CWorkThread(); // server:0xb58510
    virtual void Cancel();  // slot 7, public SDK name

private:
    CWorkThreadPool* m_pThreadPool; // +0x98
    bool m_bExitThread;             // +0xa0 guess: name
    // volatile: written by the worker itself and read by the pool on another thread (server.dll:0xb58a3b loads it before the test)
    volatile bool m_bFinished;      // +0xa1 public SDK name
};
static_assert(sizeof(CWorkThread) == 0xa8, "CWorkThread size");

class CWorkThreadPool {
public:
    virtual ~CWorkThreadPool();

    char m_szName[32];                  // +0x08..+0x28
    bool m_bStarted;                    // +0x28
    bool m_bShuttingDown;               // +0x29
    uint16_t m_nReserved2a;             // +0x2a
    int32_t m_nPriority;                // +0x2c
    CWorkItemQueue* m_pQueued;          // +0x30 guess: name
    CWorkItemQueue* m_pCompleted;       // +0x38
    CThreadMutex m_MutexCompleted;      // +0x40..+0x70
    uint64_t m_nPendingState;           // +0x70
    CUtlVector<void*> m_vecPending;     // +0x78..+0x90
    bool m_bOrdered;                    // +0x90
    uint64_t m_ulNextSeq;               // +0x98
    uint64_t m_ulLastQueued;            // +0xa0
    uint64_t m_ulLastDispatched;        // +0xa8
    bool m_bReservedB0;                 // +0xb0 cleared by the constructor
    CUtlVector<CWorkThread*> m_vecWorkThreads; // +0xb8..+0xd0 guess: name; appended in BStartOneThread (server.dll:0xb58770)
    CThreadMutex m_MutexThreads;        // +0xd0..+0x100
    uint64_t m_nTotalDispatched;        // +0x100
    // volatile: atomic thread counter in CWorkThreadPool::BStartOneThread
    volatile long m_nRunningThreads;    // +0x108
    // volatile: set by the stopping thread, polled by the workers (server.dll:0xb5859a loads it before the test)
    volatile bool m_bExit;              // +0x10c public SDK name
    CThreadEvent m_EventNewWorkItem;    // +0x110 guess: name; set by AddWorkItem
    CInterlockedIntT<int> m_cEventSuppressed; // +0x120 guess: name; AddWorkItem sets the event only while it is 0
    // volatile: polled by the workers (server.dll:0xb5864d loads it before the test)
    volatile bool m_bDynamicEnabled;    // +0x124
    bool m_bAllowDynamic;               // +0x125
    int32_t m_nMinThreads;              // +0x128
    void* m_pCallback;                  // +0x130
    void* m_pJobNotifyTarget;           // +0x138
    uint64_t m_nMaxWaitTicks;           // +0x140
    uint64_t m_ulNextThreadStart;       // +0x148 guess: name; no further thread is started before this time

    explicit CWorkThreadPool(const char* pszName); // server:0xb57d20

    bool BStartOneThread();               // src: client:0xaa5980
    bool CheckIdleThreads();              // src: server:0xb589c0 / client:0xaa5c60; false when another thread holds the lock
    CWorkItem* PopCompletedWorkItem();       // src: server:0xb58af0 / client:0xaa5d90
    bool AddWorkItem(CWorkItem* pWorkItem);  // src: server:0xb58590 / client:0xaa5830, public SDK name

    void StopWorkThreads(); // server:0xb59690 / client:0xaa6930, public SDK name
    void StartWorkThreads(int32_t cThreads, void* pCallback, bool bStartImmediately); // client:0xaa6880, server:0xb595e0 (3ch, 170 B x2)
    bool BDispatchCompletedWorkItems(const uint64_t* pLimitTime);                     // client:0xaa5b90, server:0xb588f0 (3ch, 204 B x2)
};
static_assert(offsetof(CWorkThreadPool, m_bStarted) == 0x28, "CWorkThreadPool::m_bStarted");
static_assert(offsetof(CWorkThreadPool, m_pCompleted) == 0x38, "CWorkThreadPool::m_pCompleted");
static_assert(offsetof(CWorkThreadPool, m_ulLastDispatched) == 0xa8, "CWorkThreadPool::m_ulLastDispatched");
static_assert(offsetof(CWorkThreadPool, m_vecWorkThreads) == 0xb8, "CWorkThreadPool::m_vecWorkThreads");
static_assert(offsetof(CWorkThreadPool, m_MutexThreads) == 0xd0, "CWorkThreadPool::m_MutexThreads");
static_assert(offsetof(CWorkThreadPool, m_bAllowDynamic) == 0x125, "CWorkThreadPool::m_bAllowDynamic");
static_assert(offsetof(CWorkThreadPool, m_nMinThreads) == 0x128, "CWorkThreadPool::m_nMinThreads");
static_assert(offsetof(CWorkThreadPool, m_pCallback) == 0x130, "CWorkThreadPool::m_pCallback");

} // namespace GCSDK
