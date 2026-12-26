// src: public Source 2 tier1/utlhashmaplarge.h (CUtlHashMapLarge<K, CUtlVector<T>*>::PurgeAndDeleteElements);
//      disasm client.dll:0x0bab70 (5-chunk CHAININFO 359 B); imp:tier0.dll!g_pMemAlloc
#include "source2/tier1/utlhashmaplarge.h"

template <typename K, typename T>
class CHashMapLargePurgeDelView {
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
        m_cElements = 0;
        m_nMaxElement = 0;
        m_iNodeFreeListHead = kInvalidIndex;
        m_nMinRehashedBucket = kInvalidIndex;
        m_nMaxRehashedBucket = kInvalidIndex;
        m_bitsMigratedBuckets.Resize(0);
        m_memNodes.Purge();
        m_vecHashBuckets.Purge();
    }

    void PurgeAndDeleteElements() {
        for (IndexType_t i = 0; i < m_nMaxElement; ++i) {
            if (IsValidIndex(i)) {
                delete m_memNodes[i].m_elem;
            }
        }
        Purge();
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

typedef CHashMapLargePurgeDelView<int, CUtlVector<int>*> HMLVecPtrView_t;
static_assert(sizeof(HMLVecPtrView_t::Node_t) == 0x18, "Node_t size");
static_assert(offsetof(HMLVecPtrView_t, m_memNodes) == 0x30, "m_memNodes");

template void CHashMapLargePurgeDelView<int, CUtlVector<int>*>::PurgeAndDeleteElements();
