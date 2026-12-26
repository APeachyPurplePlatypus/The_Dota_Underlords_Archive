// src: RTTI (`GCSDK::CProtoBufMsgMemoryPool<CMsgSOCacheSubscriptionRefresh>::~CProtoBufMsgMemoryPool`,
//            server.dll @ 0x373070..0x37310c, 156 B coalesced across 5 CHAININFO .pdata entries)

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

void operator delete(void* pMem, size_t nSize) noexcept;

class CMsgSOCacheSubscriptionRefresh {
public:
    virtual ~CMsgSOCacheSubscriptionRefresh();
};

namespace GCSDK {

class CProtoBufMsgMemoryPoolBase {
public:
    virtual ~CProtoBufMsgMemoryPoolBase();
    bool PopObject(void** ppObject);

    void* m_pFreeListHead;
    int32_t m_nAllocated;
    int32_t m_nHighWater;
    void* m_pPoolData;
    void* m_pStats;
};

static_assert(sizeof(CProtoBufMsgMemoryPoolBase) == 0x28, "CProtoBufMsgMemoryPoolBase size mismatch");

template <typename PB_OBJECT_TYPE>
class CProtoBufMsgMemoryPool : public CProtoBufMsgMemoryPoolBase {
public:
    ~CProtoBufMsgMemoryPool() override {
        void* pMem = nullptr;
        while (PopObject(&pMem)) {
            PB_OBJECT_TYPE* pObj = static_cast<PB_OBJECT_TYPE*>(pMem);
            if (pObj) {
                pObj->~PB_OBJECT_TYPE();
                g_pMemAlloc->Free(pObj);
            }
        }
    }
};

template class CProtoBufMsgMemoryPool<CMsgSOCacheSubscriptionRefresh>;

} // namespace GCSDK
