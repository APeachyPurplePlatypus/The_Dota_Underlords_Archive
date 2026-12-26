#pragma once
// src: RTTI (GCSDK::CProtoBufMsgMemoryPool<T> across 23 server.dll + 50 client.dll vtables);
//      imp:tier0.dll!g_pMemAlloc;
//      disasm server.dll:0x373070..0x37310c (156 B, 5 CHAININFO chunks),
//             server.dll:0xb445e0..0xb4478e (430 B, 6 CHAININFO chunks).
// Unified GCSDK::CProtoBufMsgMemoryPoolBase & CProtoBufMsgMemoryPool<T> (keeps gcsdk_job.h read-only).

#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"
#include "tier0_threadtools.h"

void operator delete(void* pMem, size_t nSize) noexcept;
void* MemAlloc_Alloc(size_t nSize);

namespace google { namespace protobuf { class Message; } }
class CUtlString;
template <class T, int nAlignment> class CTSQueue; // work/src/server.dll/include/w203_tslist.h

namespace GCSDK {

struct CProtoBufPoolMgr {
    void RegisterPool(void* pPool);
};
CProtoBufPoolMgr* GetProtoBufPoolMgr();

extern CThreadMutex g_ProtoBufPoolMutex;

// src: RTTI .?AVCProtoBufMsgMemoryPoolBase@GCSDK@@ (vtable server.dll:0xc720d0); members: constructor server.dll:0xb52760, Alloc
//      (inlined in server.dll:0xb52670 / 0xb52900), Free server.dll:0xb53260.
class CProtoBufMsgMemoryPoolBase {
public:
    CProtoBufMsgMemoryPoolBase(uint32_t unTargetLow, uint32_t unTargetHigh);
    virtual ~CProtoBufMsgMemoryPoolBase();
    virtual CUtlString GetName() = 0;                               // slot 1 (derived: server.dll:0xb53410)

    google::protobuf::Message* Alloc();                             // gcsdk_mempool_alloc.h
    bool PopObject(void** ppObject);
    void Free(google::protobuf::Message* pMsg);                     // client:0xa98120, server:0xb53260 (46 B x2)

protected:
    virtual google::protobuf::Message* InternalAlloc() = 0;         // slot 2 (derived: server.dll:0xb53720)
    virtual void InternalFree(google::protobuf::Message* pMsg) = 0; // slot 3

    bool PopItem(google::protobuf::Message** ppMsg);                // gcsdk_mempool_alloc.h

public:
    CTSQueue<google::protobuf::Message*, 0>* m_pTSQueueFreeObjects; // +0x08
    CInterlockedIntT<int> m_nFreeCount;                             // +0x10 guess: name (allocations served from the queue)
    CInterlockedIntT<unsigned int> m_unAllocMissCount;              // +0x14 guess: name (allocations through InternalAlloc)
    CInterlockedIntT<unsigned int> m_unAllocCount;                  // +0x18 incremented by Alloc, decremented by Free
    uint32_t m_unTargetLow;                                         // +0x1c guess: name (queue trimmed every 6th allocation above it)
    uint32_t m_unTargetHigh;                                        // +0x20 guess: name (queue always trimmed above it)
};

static_assert(sizeof(CProtoBufMsgMemoryPoolBase) == 0x28, "CProtoBufMsgMemoryPoolBase size mismatch");

template <typename PB_OBJECT_TYPE>
class CProtoBufMsgMemoryPool : public CProtoBufMsgMemoryPoolBase {
public:
    CProtoBufMsgMemoryPool(); // gcsdk_mempool_ctor.h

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

    static void* operator new(size_t nSize) { return MemAlloc_Alloc(nSize); }

    CUtlString GetName() override;

protected:
    google::protobuf::Message* InternalAlloc() override;
    void InternalFree(google::protobuf::Message* pMsg) override;
};

} // namespace GCSDK
