// src: RTTI (.?AVCSharedObjectCache@GCSDK@@, .?AV?$CProtoBufMsgMemoryPool@VCMsgProtoBufHeader@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCClientPing@@@GCSDK@@);
//      str "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (line 353).
// Reconstructed Source 2 GCSDK Translation Unit (Phase 17 Track B):
//   - GCSDK::CSharedObjectCache::??_G (client.dll:0xa96070, server.dll:0xb545d0; 282 B, 7ch, exact-refs 5/5)
//   - GCSDK::CProtoBufMsgMemoryPool<CMsgProtoBufHeader>::??_G (client.dll:0xa97c80, server.dll:0xb52dc0; 167 B, 5ch)
//   - GCSDK::CProtoBufMsgMemoryPoolMgr::RegisterPool (client.dll:0xa98bc0, server.dll:0xb53d00; 228 B, 5ch)

#include "../../include/source2/tier1/legacy/utlvector.h" // legacy tier1 containers, listed in work/notes/legacy-header-users.md (must stay first)
#include "source2/gcsdk_p17.h"

class CMsgProtoBufHeader {
public:
    virtual ~CMsgProtoBufHeader();
};

namespace GCSDK {

static inline void PurgeSharedObjectCacheMemory(CUtlMemory<void*, int>& mem) {
    if (!mem.IsExternallyAllocated()) {
        if (mem.m_pMemory) {
            g_pMemAlloc->Free(mem.m_pMemory);
            mem.m_pMemory = nullptr;
        }
        mem.m_nAllocationCount = 0;
    }
}

// forceinline: shipped ??_GCSharedObjectCache@GCSDK@@UEAAPEAXI@Z inlines ~CSharedObjectCache (client.dll:0xa96070, server.dll:0xb545d0)
__forceinline CSharedObjectCache::~CSharedObjectCache() {
    for (int i = 0; i < m_vecTypeCaches.m_Size; ++i) {
        delete static_cast<ISharedObjectTypeCacheBase*>(m_vecTypeCaches.m_Memory.m_pMemory[i]);
    }
    m_vecTypeCaches.m_Size = 0;
    PurgeSharedObjectCacheMemory(m_vecTypeCaches.m_Memory);
    m_vecTypeCaches.m_Size = 0;
    PurgeSharedObjectCacheMemory(m_vecTypeCaches.m_Memory);
    PurgeSharedObjectCacheMemory(m_vecTypeCaches.m_Memory);
}

CSharedObjectCache::CSharedObjectCache() : m_ulVersion(0) {}

template <>
class CProtoBufMsgMemoryPool<CMsgProtoBufHeader> : public CProtoBufMsgMemoryPoolBase {
public:
    CProtoBufMsgMemoryPool();
    CUtlString GetName() override;
    google::protobuf::Message* InternalAlloc() override;
    void InternalFree(google::protobuf::Message* pMsg) override;

    ~CProtoBufMsgMemoryPool() override {
        void* pMem = nullptr;
        while (static_cast<CProtoBufHeaderFreeList*>(static_cast<void*>(m_pTSQueueFreeObjects))->PopItem(&pMem)) {
            CMsgProtoBufHeader* pObj = static_cast<CMsgProtoBufHeader*>(pMem);
            if (pObj) {
                pObj->~CMsgProtoBufHeader();
                g_pMemAlloc->Free(pObj);
            }
        }
    }
};
static_assert(sizeof(CProtoBufMsgMemoryPool<CMsgProtoBufHeader>) == 0x28, "CProtoBufMsgMemoryPool<CMsgProtoBufHeader> size");

CProtoBufMsgMemoryPool<CMsgProtoBufHeader>::CProtoBufMsgMemoryPool()
    : CProtoBufMsgMemoryPoolBase(0, 0) {}

void CProtoBufMsgMemoryPoolMgr::RegisterPool(CProtoBufMsgMemoryPoolBase* pPool) {
    m_vecPools.AddToTail(pPool);
}

} // namespace GCSDK
