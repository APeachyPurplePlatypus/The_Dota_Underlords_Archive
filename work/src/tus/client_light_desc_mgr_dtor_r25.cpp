// src: RTTI (.?AVCLightDescriptorSetManager@@) in client.dll (build 552)
// client.dll:0x5c48d0 (699 B) CLightDescriptorSetManager::~CLightDescriptorSetManager

#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"
#include "source2/tier0_threadtools.h"
#include "source2/tier1/utllinkedlist.h"
#include "source2/tier1/utlvector.h"

namespace {

struct DescHashSlot20_t {
    int32_t m_nKeyHash;    // +0x00 (high bit set 0x80000000 = empty)
    uint32_t m_nData[4];   // +0x04..+0x13
};
static_assert(sizeof(DescHashSlot20_t) == 0x14, "DescHashSlot20_t size");

struct DescHashTable_t {
    DescHashSlot20_t* m_pBuckets; // +0x00
    int32_t m_nBucketCount;       // +0x08
    int32_t m_nGrowFlags;         // +0x0c
    int32_t m_nUsedCount;         // +0x10
    int32_t m_nPad14;             // +0x14
    int64_t m_nCompareState;      // +0x18

    ~DescHashTable_t() {
        if (m_nUsedCount != 0) {
            int32_t nRemaining = m_nUsedCount;
            int32_t nIdx = m_nBucketCount - 1;
            DescHashSlot20_t* pBuckets = m_pBuckets;
            while (nIdx >= 0) {
                if (pBuckets[nIdx].m_nKeyHash >= 0) {
                    pBuckets[nIdx].m_nKeyHash = static_cast<int32_t>(0x80000000u);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
                --nIdx;
            }
            m_nUsedCount = 0;
        }
        if ((m_nGrowFlags & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pBuckets) {
                g_pMemAlloc->Free(m_pBuckets);
                m_pBuckets = nullptr;
            }
            m_nBucketCount = 0;
        }
    }
};
static_assert(sizeof(DescHashTable_t) == 0x20, "DescHashTable_t size");

template <class T, size_t MAX_SIZE>
struct CUtlMemoryFixedGrowableBitfield {
    T* m_pMemory;                     // +0x00
    int m_nAllocationCount;           // +0x08
    union {
        int m_nGrowSize;
        struct {
            uint32_t m_nGrowSizeBits : 30;
            uint32_t m_bExternalBuffer : 1;
            uint32_t m_bConstBuffer : 1;
        };
    };                                // +0x0c
    T m_FixedMemory[MAX_SIZE];        // +0x10

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & 0xC0000000) != 0;
    }

    void FreeMemory() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    void Purge() {
        T* pFixed = m_FixedMemory;
        if (m_nAllocationCount >= 0 && m_pMemory != pFixed) {
            if (m_pMemory && !IsExternallyAllocated()) {
                g_pMemAlloc->Free(m_pMemory);
            }
            m_pMemory = pFixed;
            m_nAllocationCount = static_cast<int>(MAX_SIZE);
            m_bConstBuffer = 1;
            m_bExternalBuffer = 0;
        }
    }

    ~CUtlMemoryFixedGrowableBitfield() {
        Purge();
        FreeMemory();
    }
};

template <class T, size_t MAX_SIZE>
struct CUtlVectorFixedGrowableBitfield {
    int m_Size;
    CUtlMemoryFixedGrowableBitfield<T, MAX_SIZE> m_Memory;

    ~CUtlVectorFixedGrowableBitfield() {
        m_Size = 0;
    }
};

} // namespace

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_nField08; // +0x08
    uint64_t m_nField10; // +0x10
};

class CLightDescriptorSetManager {
public:
    IGameSystem m_GameSystem;                                         // +0x00..+0x17
    CUtlLinkedList<uint16_t, uint16_t> m_FreeList;                    // +0x18..+0x3f
    DescHashTable_t m_HashTable;                                      // +0x40..+0x5f
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hResources[32];    // +0x60..+0x15f
    CUtlVectorFixedGrowableBitfield<uint64_t, 32> m_vecFixed160;      // +0x160..+0x277
    uint64_t m_nReserved278;                                          // +0x278
    uint64_t m_nReserved280;                                          // +0x280
    CUtlVector<void*> m_vec288;                                       // +0x288..+0x29f
    uint64_t m_nReserved2a0;                                          // +0x2a0
    CThreadMutex m_Mutex;                                             // +0x2a8..+0x2d7
    uint64_t m_nReserved2d8;                                          // +0x2d8

    ~CLightDescriptorSetManager();
};
static_assert(offsetof(CLightDescriptorSetManager, m_FreeList) == 0x18, "m_FreeList");
static_assert(offsetof(CLightDescriptorSetManager, m_HashTable) == 0x40, "m_HashTable");
static_assert(offsetof(CLightDescriptorSetManager, m_hResources) == 0x60, "m_hResources");
static_assert(offsetof(CLightDescriptorSetManager, m_vecFixed160) == 0x160, "m_vecFixed160");
static_assert(offsetof(CLightDescriptorSetManager, m_vec288) == 0x288, "m_vec288");
static_assert(offsetof(CLightDescriptorSetManager, m_Mutex) == 0x2a8, "m_Mutex");
static_assert(sizeof(CLightDescriptorSetManager) == 0x2e0, "CLightDescriptorSetManager size");

CLightDescriptorSetManager::~CLightDescriptorSetManager() {}
