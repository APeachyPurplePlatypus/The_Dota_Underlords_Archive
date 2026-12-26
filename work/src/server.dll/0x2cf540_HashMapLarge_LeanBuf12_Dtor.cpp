// src: guess - destructor calling PurgeAndDeleteElements on CUtlHashMapLarge<uint64_t, CUtlLeanVectorFixedGrowable<uint8_t,12,uint16_t>*> (5 chunks, 331 B)
//   server.dll @ 0x2cf540 (18B) + 0x2cf552 (16B) + 0x2cf562 (157B) + 0x2cf5ff (47B) + 0x2cf62e (93B)
#include "source2/tier1/utlhashmaplarge.h"

struct LeanBuf12_t {
    int16_t m_nCount;
    int16_t m_nAllocated;
    union {
        uint8_t m_Fixed[12];
        void* m_pElements;
    };

    void* Base() {
        if (m_nAllocated == 0)
            return nullptr;
        return ((uint16_t)m_nAllocated <= 12) ? (void*)m_Fixed : m_pElements;
    }

    ~LeanBuf12_t() {
        m_nCount = 0;
        if ((uint16_t)m_nAllocated > 12) {
            g_pMemAlloc->Free(Base());
        }
        m_nAllocated = 12;
    }
};

static_assert(sizeof(LeanBuf12_t) == 0x18, "LeanBuf12_t size");

template <typename K, typename T>
struct HashMapLargePurgeDelView {
    typedef int IndexType_t;
    struct HashBucket_t { IndexType_t m_iNode; };
    struct Node_t {
        K m_key;
        T m_elem;
        IndexType_t m_iNextNode;
    };

    bool IsValidIndex(IndexType_t i) const {
        return i >= 0 && i < m_nMaxElement && m_memNodes[i].m_iNextNode >= -1;
    }

    void PurgeAndDeleteElements() {
        for (IndexType_t i = 0; i < m_nMaxElement; ++i) {
            if (IsValidIndex(i)) {
                delete m_memNodes[i].m_elem;
            }
        }
        m_cElements = 0;
        m_nMaxElement = 0;
        m_iNodeFreeListHead = -1;
        m_nMinRehashedBucket = -1;
        m_nMaxRehashedBucket = -1;
        m_bitsMigratedBuckets.Resize(0);
        m_memNodes.Purge();
        m_vecHashBuckets.Purge();
    }

    ~HashMapLargePurgeDelView();

    CUtlVector<HashBucket_t> m_vecHashBuckets; // +0x00
    CLargeVarBitVec m_bitsMigratedBuckets;     // +0x18
    CUtlMemory<Node_t> m_memNodes;             // +0x30
    IndexType_t m_iNodeFreeListHead;           // +0x40
    IndexType_t m_cElements;                   // +0x44
    IndexType_t m_nMaxElement;                 // +0x48
    IndexType_t m_nMinRehashedBucket;          // +0x4c
    IndexType_t m_nMaxRehashedBucket;          // +0x50
};

struct HashMapLeanBufOwner_t {
    uint64_t m_u00;
    HashMapLargePurgeDelView<uint64_t, LeanBuf12_t*> m_map;

    ~HashMapLeanBufOwner_t();
};

HashMapLeanBufOwner_t::~HashMapLeanBufOwner_t() {
    m_map.PurgeAndDeleteElements();
}

static_assert(offsetof(HashMapLeanBufOwner_t, m_map) == 0x08, "m_map offset");
static_assert(sizeof(HashMapLargePurgeDelView<uint64_t, LeanBuf12_t*>::Node_t) == 0x18, "Node_t size");
