// src: RTTI (server.dll:0x36e140 GCSDK::CProtoBufMsg<CMsgSOCacheSubscriptionRefresh>::CProtoBufMsg(uint32_t eMsg),
//            555 B, 7 CHAININFO chunks);
//      str "CProtoBufMsg::CProtoBufMsg( MsgType_t )", "Networking",
//          "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (lines 0x161, 0x168).
// Canonical recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast,
//                   --protobuf-obj gcsdk_gcmessages).

#include "source2/tier0_memalloc.h"
#include "source2/tier0_threadtools.h"
#include "gcsdk_gcmessages.pb.h"
#include "steammessages.pb.h"

class CUtlString;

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
    explicit CProtoBufMsgBase(uint32_t eMsg);
    virtual ~CProtoBufMsgBase();
    virtual google::protobuf::Message* GetGenericBody() const;
    void* m_pHdr;
    void* m_pHdrRef;
    uint32_t m_eMsg;
};
static_assert(sizeof(CProtoBufMsgBase) == 0x20, "CProtoBufMsgBase size");

template <typename PB_OBJECT_TYPE>
class CProtoBufMsg : public CProtoBufMsgBase {
public:
    // src: RTTI CProtoBufMsg<CMsgSOCacheSubscriptionRefresh> (server.dll:0x36e140, 555 B, 7 CHAININFO chunks)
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

template CProtoBufMsg<CMsgSOCacheSubscriptionRefresh>::CProtoBufMsg(uint32_t eMsg);

} // namespace GCSDK
