// src: str (`public/tier1/utlhashmaplarge.h`) - CUtlHashMapLarge<int, CUtlVector<uint64_t>>::Purge (5 chunks, 344 B)
//   server.dll @ 0x1f2bc0 (14B) + 0x1f2bce (19B) + 0x1f2be1 (178B) + 0x1f2c93 (47B) + 0x1f2cc2 (86B)
#include "source2/tier1/utlhashmaplarge.h"

template <class T>
class CUtlVectorSimpleH {
public:
    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }
    ~CUtlVectorSimpleH() { Purge(); }
    int m_Size;
    CUtlMemory<T> m_Memory;
};

template <typename K, typename T>
class CHashMapLargePurgeView {
public:
    typedef int IndexType_t;
    static const IndexType_t kInvalidIndex = -1;
    struct HashBucket_t { IndexType_t m_iNode; };
    struct Node_t {
        K m_key;
        T m_elem;
        IndexType_t m_iNextNode;
    };

    bool IsValidIndex(IndexType_t i) const {
        return i >= 0 && i < m_nMaxElement && m_memNodes[i].m_iNextNode >= -1;
    }

    void Purge() {
        for (IndexType_t i = 0; i < m_nMaxElement; ++i) {
            if (IsValidIndex(i))
                Destruct(&m_memNodes[i]);
        }
        m_cElements = 0;
        m_nMaxElement = 0;
        m_iNodeFreeListHead = kInvalidIndex;
        m_nMinRehashedBucket = kInvalidIndex;
        m_nMaxRehashedBucket = kInvalidIndex;
        m_bitsMigratedBuckets.Resize(0);
        m_memNodes.Purge();
        m_vecHashBuckets.Purge();
    }

    CUtlVector<HashBucket_t> m_vecHashBuckets; // +0x00
    CLargeVarBitVec m_bitsMigratedBuckets;     // +0x18
    CUtlMemory<Node_t> m_memNodes;             // +0x30
    IndexType_t m_iNodeFreeListHead;           // +0x40
    IndexType_t m_cElements;                   // +0x44
    IndexType_t m_nMaxElement;                 // +0x48
    IndexType_t m_nMinRehashedBucket;          // +0x4c
    IndexType_t m_nMaxRehashedBucket;          // +0x50
};

struct HashMapVecElem_t {
    CUtlVectorSimpleH<uint64_t> m_values;
};

typedef CHashMapLargePurgeView<int, HashMapVecElem_t> HMLVecView_t;
static_assert(sizeof(HMLVecView_t::Node_t) == 0x28, "40B node");
static_assert(offsetof(HMLVecView_t, m_memNodes) == 0x30, "m_memNodes");

template class CHashMapLargePurgeView<int, HashMapVecElem_t>;
