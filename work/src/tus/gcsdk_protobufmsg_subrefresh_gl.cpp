// src: RTTI (.?AV?$CProtoBufMsg@VCMsgSOCacheSubscriptionRefresh@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgSOCacheSubscriptionRefresh@@@GCSDK@@);
//      str "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (lines 353, 360),
//          "CProtoBufMsg::CProtoBufMsg( MsgType_t )", "Networking".
//      imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!g_VProfCurrentProfile,
//      imp:tier0.dll!?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z, imp:tier0.dll!?ExitScope@CVProfile@@QEAAXXZ,
//      imp:tier0.dll!?Lock@CThreadMutex@@QEAAXPEBDH@Z, imp:tier0.dll!?Unlock@CThreadMutex@@QEAAXPEBDH@Z.
//      Includes generated work/protos/gen/gcsdk_gcmessages.pb.cc so MSVC 14.29 /GL LTCG inlines
//      the real protoc 3.5.1 descriptor() accessor directly without pasting it.
// Canonical recipe: area=game (14.29.30148, --profile valve,
//      /GL /Ob3 /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).

#include <stddef.h>
#include <stdint.h>

#include "../../protos/gen/gcsdk_gcmessages.pb.cc"
#include "steammessages.pb.h"

// src: imp:tier0.dll!g_VProfCurrentProfile, EnterScope, ExitScope
class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pGroupName, int nBudgetGroupID, const char* pBudgetGroupName, bool bDetail, int nLevel);
    __declspec(dllimport) void ExitScope();

    uint8_t m_bReserved[0x1020];
    int m_nEnabled; // +0x1020
};
extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

// src: imp:tier0.dll!?Lock@CThreadMutex@@QEAAXPEBDH@Z, ?Unlock@CThreadMutex@@QEAAXPEBDH@Z
class CThreadMutex {
public:
    __declspec(dllimport) void Lock(const char* pFileName, int nLine);
    __declspec(dllimport) void Unlock(const char* pFileName, int nLine);
};

namespace GCSDK {

// src: imp:tier0.dll!g_pMemAlloc
class IMemAlloc {
public:
    virtual void* AllocSlot0(size_t nSize) = 0;
    virtual void* Alloc(size_t nSize) = 0; // +0x08
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

extern ::CThreadMutex g_ProtoBufPoolMutex;

struct CProtoBufPoolMgr {
    void RegisterPool(void* pPool); // server.dll:0xb53d00
};
CProtoBufPoolMgr* GetProtoBufPoolMgr(); // server.dll:0xb53290

class CProtoBufMsgMemoryPoolBase {
public:
    CProtoBufMsgMemoryPoolBase(uint32_t unTargetLow, uint32_t unTargetHigh); // server.dll:0xb52760
    virtual ~CProtoBufMsgMemoryPoolBase();
    void* Alloc(); // server.dll:0xb53040
    void Free(void* pObj); // server.dll:0xb53260

    void* m_pFreeListHead;
    uint32_t m_unFreeCount;
    uint32_t m_unAllocMissCount;
    uint32_t m_unAllocCount;
    uint32_t m_unTargetLow;
    uint32_t m_unTargetHigh;
};
static_assert(sizeof(CProtoBufMsgMemoryPoolBase) == 0x28, "CProtoBufMsgMemoryPoolBase size");

template <typename PB_OBJECT_TYPE>
class CProtoBufMsgMemoryPool : public CProtoBufMsgMemoryPoolBase {
public:
    CProtoBufMsgMemoryPool()
        : CProtoBufMsgMemoryPoolBase(
              static_cast<uint32_t>(PB_OBJECT_TYPE::descriptor()->options().GetExtension(msgpool_soft_limit)),
              static_cast<uint32_t>(PB_OBJECT_TYPE::descriptor()->options().GetExtension(msgpool_hard_limit))) {}

    virtual ~CProtoBufMsgMemoryPool() override {}

    static void* operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }
};

class CProtoBufMsgBase {
public:
    CProtoBufMsgBase(); // server.dll:0xb52740
    CProtoBufMsgBase(uint32_t eMsg); // server.dll:0xb52670
    virtual ~CProtoBufMsgBase(); // server.dll:0xb52a60

    void* m_pHdr;      // +0x08
    void* m_pHdrObj;   // +0x10
    void* m_pReserved; // +0x18
};

static const char* const kMsgProtobufHeader = "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h";

template <typename PB_OBJECT_TYPE>
class CProtoBufMsg : public CProtoBufMsgBase {
public:
    CProtoBufMsg() : CProtoBufMsgBase(), m_pBody(nullptr) {}

    explicit CProtoBufMsg(uint32_t eMsg) : CProtoBufMsgBase(eMsg), m_pBody(nullptr) {
        int nVProf = g_VProfCurrentProfile.m_nEnabled;
        if (nVProf != 0) {
            g_VProfCurrentProfile.EnterScope("CProtoBufMsg::CProtoBufMsg( MsgType_t )", 0, "Networking", false, 4);
        }
        m_pBody = AllocBody();
        if (nVProf != 0) {
            g_VProfCurrentProfile.ExitScope();
        }
    }

    virtual ~CProtoBufMsg() override {
        if (m_pBody) {
            s_pPool->Free(m_pBody);
            m_pBody = nullptr;
        }
    }

    static PB_OBJECT_TYPE* AllocBody() {
        if (!s_bPoolInit) {
            g_ProtoBufPoolMutex.Lock(kMsgProtobufHeader, 0x161);
            if (!s_bPoolInit) {
                s_pPool = new CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>();
                GetProtoBufPoolMgr()->RegisterPool(s_pPool);
                s_bPoolInit = true;
            }
            g_ProtoBufPoolMutex.Unlock(kMsgProtobufHeader, 0x168);
        }
        return static_cast<PB_OBJECT_TYPE*>(s_pPool->Alloc());
    }

    PB_OBJECT_TYPE* m_pBody; // +0x20
    static bool s_bPoolInit;
    static CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* s_pPool;
};

template <typename PB_OBJECT_TYPE>
bool CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit = false;

template <typename PB_OBJECT_TYPE>
CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool = nullptr;

// Explicit instantiation for server.dll:0x36e140 (555 B, chained)
template CProtoBufMsg<CMsgSOCacheSubscriptionRefresh>::CProtoBufMsg(uint32_t);

} // namespace GCSDK
