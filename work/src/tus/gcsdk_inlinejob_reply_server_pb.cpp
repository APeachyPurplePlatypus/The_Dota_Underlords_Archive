// src: RTTI (server.dll:0x36ca90 CInlineJob_CMsgGCToServerAddSpectator, 738 B, 7 CHAININFO chunks;
//            server.dll:0x36d260 CInlineJob_CMsgGCToServerAllocateForMatch, 738 B, 7 CHAININFO chunks;
//            14 .pdata rows / 1,476 B);
//      str "CProtoBufMsg::CProtoBufMsg( MsgType_t )", "Networking",
//          "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (lines 0x161, 0x168);
//      imp:tier0.dll!g_VProfCurrentProfile, ?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z, ?ExitScope@CVProfile@@QEAAXXZ.
// Canonical recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast,
//                   --protobuf-obj dac_gcmessages_server).

#include "source2/tier0_memalloc.h"
#include "source2/tier0_threadtools.h"
#include "dac_gcmessages_server.pb.h"
#include "steammessages.pb.h"

struct IMsgNetPacket;
class CUtlString;

// src: public/tier0/vprof.h + imp:tier0.dll!g_VProfCurrentProfile (+0x1020 m_nEnabled)
struct CVProfNodeLayout {
    const char* m_pszName;
    int m_nCurCalls;
    int m_nPrevCalls;
    int m_nRecursions;
    int m_nBudgetGroupID;
    int64_t m_CurTime;
    int64_t m_PrevTime;
    int64_t m_TotalTime;
    int64_t m_PeakTime;
    void* m_pParent;
    void* m_pChild;
    void* m_pSibling;
    int64_t m_CurTimeLessChildren;
    int64_t m_PrevTimeLessChildren;
    int64_t m_TotalTimeLessChildren;
    int64_t m_L2CacheMisses;
};

struct CVProfBudgetGroupLayout {
    const char* m_pName;
    int m_BudgetFlags;
    int m_nReserved;
};

class CVProfile {
public:
    CVProfNodeLayout m_Root;
    CVProfNodeLayout* m_pCurNode;
    int m_nFrames;
    int m_nBudgetGroupNames;
    CVProfBudgetGroupLayout m_BudgetGroups[250];
    int m_nEnabled;

    __declspec(dllimport) void EnterScope(const char* pszName, int nDetailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int nBudgetFlags);
    __declspec(dllimport) void ExitScope();
};
static_assert(offsetof(CVProfile, m_nEnabled) == 0x1020, "CVProfile::m_nEnabled offset");
extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

namespace GCSDK {

// src: public/tier0/vprof.h CVProfScope (bool m_bEnabled matches shipped callee-saved regalloc)
struct CVProfScopeGuard {
    bool m_bEnabled;
    CVProfScopeGuard(const char* pszName, const char* pszGroup)
        : m_bEnabled(g_VProfCurrentProfile.m_nEnabled != 0) {
        if (m_bEnabled) {
            g_VProfCurrentProfile.EnterScope(pszName, 0, pszGroup, false, 4);
        }
    }
    ~CVProfScopeGuard() {
        if (m_bEnabled) {
            g_VProfCurrentProfile.ExitScope();
        }
    }
};

struct CProtoBufPoolMgr { void RegisterPool(void* pPool); };
CProtoBufPoolMgr* GetProtoBufPoolMgr();
extern CThreadMutex g_ProtoBufPoolMutex;

class CProtoBufMsgMemoryPoolBase {
public:
    CProtoBufMsgMemoryPoolBase(uint32_t unTargetLow, uint32_t unTargetHigh);
    virtual ~CProtoBufMsgMemoryPoolBase();
    virtual CUtlString GetName() = 0;
    google::protobuf::Message* Alloc();
    void Free(google::protobuf::Message* pMsg);
protected:
    virtual google::protobuf::Message* InternalAlloc() = 0;
    virtual void InternalFree(google::protobuf::Message* pMsg) = 0;
public:
    void* m_pTSQueueFreeObjects;
    CInterlockedIntT<int> m_nFreeCount;
    CInterlockedIntT<unsigned int> m_unAllocMissCount;
    CInterlockedIntT<unsigned int> m_unAllocCount;
    uint32_t m_unTargetLow;
    uint32_t m_unTargetHigh;
};
static_assert(sizeof(CProtoBufMsgMemoryPoolBase) == 0x28, "CProtoBufMsgMemoryPoolBase size");

template <typename PB_OBJECT_TYPE>
class CProtoBufMsgMemoryPool : public CProtoBufMsgMemoryPoolBase {
public:
    CProtoBufMsgMemoryPool()
        : CProtoBufMsgMemoryPoolBase(
              PB_OBJECT_TYPE::descriptor()->options().GetExtension(msgpool_soft_limit),
              PB_OBJECT_TYPE::descriptor()->options().GetExtension(msgpool_hard_limit)) {}
    ~CProtoBufMsgMemoryPool() override;
    CUtlString GetName() override;
protected:
    google::protobuf::Message* InternalAlloc() override;
    void InternalFree(google::protobuf::Message* pMsg) override;
};

class CProtoBufMsgBase {
public:
    CProtoBufMsgBase();
    explicit CProtoBufMsgBase(uint32_t eMsg);
    virtual ~CProtoBufMsgBase();
    virtual google::protobuf::Message* GetGenericBody() const;
    CMsgProtoBufHeader& Hdr() { return *m_pHdrRef; }
    const CMsgProtoBufHeader& Hdr() const { return *m_pHdrRef; }

    void* m_pHdr;
    CMsgProtoBufHeader* m_pHdrRef;
    uint32_t m_eMsg;
};
static_assert(sizeof(CProtoBufMsgBase) == 0x20, "CProtoBufMsgBase size");

template <typename PB_OBJECT_TYPE>
class CProtoBufMsg : public CProtoBufMsgBase {
public:
    explicit CProtoBufMsg(uint32_t eMsg) : CProtoBufMsgBase(eMsg), m_pBody(nullptr) {
        CVProfScopeGuard vprof("CProtoBufMsg::CProtoBufMsg( MsgType_t )", "Networking");
        if (!s_bPoolInit) {
            g_ProtoBufPoolMutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h", 0x161);
            if (!s_bPoolInit) {
                CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* pPool = new CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>();
                s_pPool = pPool;
                GetProtoBufPoolMgr()->RegisterPool(pPool);
                s_bPoolInit = true;
            }
            g_ProtoBufPoolMutex.Unlock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h", 0x168);
        }
        m_pBody = static_cast<PB_OBJECT_TYPE*>(static_cast<void*>(s_pPool->Alloc()));
    }
    virtual ~CProtoBufMsg() override {
        if (m_pBody) {
            s_pPool->Free(static_cast<google::protobuf::Message*>(static_cast<void*>(m_pBody)));
            m_pBody = nullptr;
        }
    }
    virtual google::protobuf::Message* GetGenericBody() const override {
        return static_cast<google::protobuf::Message*>(static_cast<void*>(m_pBody));
    }

    PB_OBJECT_TYPE* m_pBody;
    static bool s_bPoolInit;
    static CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* s_pPool;
};
template <typename PB_OBJECT_TYPE> bool CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit = false;
template <typename PB_OBJECT_TYPE> CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool = nullptr;

struct CGCClientSendRef {
    bool BSendMessage(const CProtoBufMsgBase& msg); // src: server.dll:0xb44350
};

struct CJobNetPacketCheck;

// src: RTTI CJob + CGCClientJob + CGCClientProtoJobWithReply (slot 14 +0x70 = OnHandleRequest; m_pGCClient at +0x130)
template <typename REQ, typename RESP, uint32_t kRespMsg>
class CGCClientProtoJobWithReply {
public:
    virtual bool AcceptsType(int type);
    virtual const char* GetYieldDesc();
    virtual const char* GetWaitMsgDesc(int* pOutType, char* pBuf, int nLen);
    virtual void OnTimeout();
    virtual uint64_t GetYieldData();
    virtual bool OnNetPacket(CJobNetPacketCheck* pPacket);
    virtual ~CGCClientProtoJobWithReply();
    virtual bool BYieldingRunJob(void* context);
    virtual bool BYieldingRunJobFromPacket(IMsgNetPacket* packet);
    virtual int GetPriority();
    virtual bool BRun(void* context);
    virtual bool BRunFromPacket(IMsgNetPacket* packet);
    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<REQ>& msg);
    virtual void OnJobComplete(); // guess: slot 13
    virtual void OnHandleRequest(const CProtoBufMsg<REQ>& msgIn, void* pContext, RESP* pResp) = 0; // +0x70 (slot 14)

    // src: RTTI CInlineJob_CMsgGCToServerAddSpectator (server.dll:0x36ca90) &
    //           CInlineJob_CMsgGCToServerAllocateForMatch (server.dll:0x36d260)
    void HandleWithReply(const CProtoBufMsg<REQ>& msgIn, void* pContext) {
        CProtoBufMsg<RESP> msgOut(kRespMsg);
        msgOut.Hdr().set_job_id_target(msgIn.Hdr().job_id_source());
        OnHandleRequest(msgIn, pContext, msgOut.m_pBody);
        m_pGCClient->BSendMessage(msgOut);
    }

    // Mirrors CJob layout (+0x08..+0x130 from gcsdk_job.h) so m_pGCClient lands at +0x130.
    uint64_t m_JobID;            // +0x08
    void* m_pParentJob;          // +0x10
    uint32_t m_nFlags;           // +0x18
    int32_t m_ePauseReason;      // +0x1c
    void* m_pWaitingOn;          // +0x20
    void* m_pActiveLock;         // +0x28
    int32_t m_nRefCount;         // +0x30
    int32_t m_nState;            // +0x34
    void* m_pSubJob;             // +0x38
    void* m_pUserData;           // +0x40
    const void* m_pJobType;      // +0x48
    const char* m_pszName;       // +0x50
    void* m_pLockMem;            // +0x58
    int32_t m_nLockAlloc;        // +0x60
    int32_t m_nLockGrow;         // +0x64
    int32_t m_nLockCount;        // +0x68
    int32_t m_nLockPad;          // +0x6c
    void* m_pLockFixed;          // +0x70
    int32_t m_hCoroutine;        // +0x78
    int32_t m_nCoroutineFlags;   // +0x7c
    uint64_t m_lTimeStarted;     // +0x80
    uint64_t m_lTimeLastYielded; // +0x88
    uint64_t m_lTimeTimeout;     // +0x90
    void* m_pCurrentMsg;         // +0x98
    void* m_pCurrentPacket;      // +0xa0
    void* m_pCurrentSQL;         // +0xa8
    void* m_pSubLockMem;         // +0xb0
    int32_t m_nSubLockAlloc;     // +0xb8
    int32_t m_nSubLockGrow;      // +0xbc
    int32_t m_nSubLockCount;     // +0xc0
    int32_t m_nSubLockPad;       // +0xc4
    void* m_pSubLockFixed0;      // +0xc8
    void* m_pSubLockFixed1;      // +0xd0
    void* m_pLockLink;           // +0xd8
    uint64_t m_nMetricStart;     // +0xe0
    uint64_t m_nMetricElapsed;   // +0xe8
    void* m_pStatsHead;          // +0xf0
    void* m_pStatsTail;          // +0xf8
    int64_t m_nTimeoutHandle;    // +0x100
    void* m_pInternalJobMgr;     // +0x108
    void* m_pWorkItem;           // +0x110
    void* m_pCleanupList;        // +0x118
    void* m_pDebugContext;       // +0x120
    void* m_pJobMgr;             // +0x128
    CGCClientSendRef* m_pGCClient; // +0x130
};

using AddSpectatorReplyJob = CGCClientProtoJobWithReply<CMsgGCToServerAddSpectator, CMsgGCToServerAddSpectatorResponse, 0x2721>;
using AllocateMatchReplyJob = CGCClientProtoJobWithReply<CMsgGCToServerAllocateForMatch, CMsgGCToServerAllocateForMatchResponse, 0x2718>;
static_assert(offsetof(AddSpectatorReplyJob, m_pGCClient) == 0x130, "m_pGCClient offset");

template void AddSpectatorReplyJob::HandleWithReply(const CProtoBufMsg<CMsgGCToServerAddSpectator>&, void*);
template void AllocateMatchReplyJob::HandleWithReply(const CProtoBufMsg<CMsgGCToServerAllocateForMatch>&, void*);

} // namespace GCSDK
