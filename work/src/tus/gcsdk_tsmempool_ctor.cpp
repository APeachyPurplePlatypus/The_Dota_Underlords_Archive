// src: gcsdk/steamextra/tier1/tsmempool.cpp (Source SDK 2013);
//      str "CTSListBase::CTSListBase", tslist.h line 0x76;
//      CThreadSafeMemoryPool::CThreadSafeMemoryPool (server.dll:0xb598a0 / client.dll:0xaa4600, 345 B x2).
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_tslist_g13.h"
#include "source2/tier1/utlvector.h"

struct TSListNode_t {
    TSListNode_t* Next;
};

struct alignas(16) CTSListHead_t {
    TSListNode_t* Next;
    int16_t Depth;
    int16_t Sequence;
};

class CTSListBasePool {
public:
    CTSListBasePool() {
        union {
            const void* p;
            size_t addr;
        } u;
        u.p = this;
        if ((u.addr & 0x0f) != 0) {
            UTL_ERROR(TIER0_PATH "tslist.h", 0x76, "CTSListBase::CTSListBase", "CTSListBase: Misaligned list\n");
        }
        _mm_storeu_si128(static_cast<__m128i*>(static_cast<void*>(&m_Head)), _mm_setzero_si128());
    }

    CTSListHead_t m_Head;
};
static_assert(sizeof(CTSListBasePool) == 0x10, "CTSListBase size");

// src: public/tier0/threadtools.h CInterlockedIntT (Source SDK 2013).
template <typename T>
class CInterlockedIntT {
public:
    CInterlockedIntT() : m_value(0) {}
    CInterlockedIntT(T value) : m_value(value) {}

private:
    // volatile: public SDK CInterlockedIntT::m_value (Source 2 CThreadSpinRWLock::m_nWriters)
    volatile T m_value;
};

class CThreadSpinRWLock {
public:
    CThreadSpinRWLock() {
        memset(this, 0, sizeof(*this));
    }

    union LockInfo_t {
        struct {
            uint32_t m_writerId;
            int32_t m_nReaders;
        };
        int64_t m_i64;
    };

    LockInfo_t m_lockInfo;            // +0x00
    CInterlockedIntT<int> m_nWriters; // +0x08
    const char* m_pDebugName;         // +0x10
};
static_assert(sizeof(CThreadSpinRWLock) == 0x18, "CThreadSpinRWLock size");

class CThreadSafeMemoryPool {
public:
    enum {
        GROW_NONE = 0,
        GROW_FAST = 1,
        GROW_SLOW = 2,
        GROW_TIL_YOU_CANT = 3
    };

    CThreadSafeMemoryPool(int blockSize, int numElements, int growMode = GROW_FAST);

private:
    CThreadSpinRWLock m_threadRWLock; // +0x00
    int m_nGrowMode;                  // +0x18
    int m_cubBlockSize;               // +0x1c
    int m_nGrowSize;                  // +0x20
    CInterlockedIntT<int> m_cBlocksInUse; // +0x24
    size_t m_cubAllocated;            // +0x28

    struct BlockSet_t {
        uint8_t* m_pubBlockSet;
        size_t m_cubAllocated;
    };
    CUtlVector<BlockSet_t> m_vecBlockSets; // +0x30
    CTSListBasePool* m_ptslistFreeBlocks;  // +0x48
};

CThreadSafeMemoryPool::CThreadSafeMemoryPool(int blockSize, int numElements, int growMode)
    : m_cBlocksInUse(0)
    , m_vecBlockSets() {
    static_assert(offsetof(CThreadSafeMemoryPool, m_nGrowMode) == 0x18, "m_nGrowMode");
    static_assert(offsetof(CThreadSafeMemoryPool, m_cubBlockSize) == 0x1c, "m_cubBlockSize");
    static_assert(offsetof(CThreadSafeMemoryPool, m_nGrowSize) == 0x20, "m_nGrowSize");
    static_assert(offsetof(CThreadSafeMemoryPool, m_cBlocksInUse) == 0x24, "m_cBlocksInUse");
    static_assert(offsetof(CThreadSafeMemoryPool, m_cubAllocated) == 0x28, "m_cubAllocated");
    static_assert(offsetof(CThreadSafeMemoryPool, m_vecBlockSets) == 0x30, "m_vecBlockSets");
    static_assert(offsetof(CThreadSafeMemoryPool, m_ptslistFreeBlocks) == 0x48, "m_ptslistFreeBlocks");
    m_ptslistFreeBlocks = new CTSListBasePool();
    int nRemainder = blockSize % 16;
    if (nRemainder != 0) {
        blockSize += (16 - nRemainder);
    }
    m_nGrowMode = growMode;
    m_cubBlockSize = blockSize;
    m_nGrowSize = numElements;
    m_cubAllocated = 0;
}
