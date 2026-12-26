// src: public tier1 utlhashmaplarge.h - CUtlHashMapLarge<EUnitKeyword, int32_t>::FindOrInsert
//      (server.dll:0x22d2c0, client.dll:0x0e9c40, 822 B x 2 = 1644 B; 3 CHAININFO chunks each)
#include "source2/tier1/utlhashmaplarge.h"

enum EUnitKeyword : int32_t;

typedef CUtlHashMapLarge<EUnitKeyword, int32_t> UnitKeywordCountMap_t;

extern template void UnitKeywordCountMap_t::EnsureCapacity(int);
extern template void UnitKeywordCountMap_t::IncrementalRehash();

template <>
int UnitKeywordCountMap_t::FindOrInsert(const EUnitKeyword& key, const int32_t& insert)
{
    if (m_cElements >= m_vecHashBuckets.Count())
        EnsureCapacity(UTLHASHMAP_MAX(16, m_vecHashBuckets.Count() * 2));
    if (m_cElements >= m_memNodes.Count())
        m_memNodes.Grow(m_memNodes.Count() * 2);

    IncrementalRehash();

    int hash = (int)m_HashFunc(key);

    int cBucketsToModAgainst = m_vecHashBuckets.Count() >> 1;
    int iBucket = hash & (cBucketsToModAgainst - 1);
    while (iBucket >= m_nMinRehashedBucket && !m_bitsMigratedBuckets.Get(iBucket)) {
        RehashNodesInBucket(iBucket);
        cBucketsToModAgainst >>= 1;
        iBucket = hash & (cBucketsToModAgainst - 1);
    }

    if (m_cElements) {
        int iBucket2 = hash & (m_vecHashBuckets.Count() - 1);
        IndexType_t iNode = FindInBucket(iBucket2, key);
        if (iNode != kInvalidIndex) {
            return iNode;
        }
    }

    int iNewNode = AllocNode();
    m_memNodes[iNewNode].m_iNextNode = kInvalidIndex;
    CopyConstruct(&m_memNodes[iNewNode].m_key, key);
    CopyConstruct(&m_memNodes[iNewNode].m_elem, insert);

    iBucket = hash & (m_vecHashBuckets.Count() - 1);
    LinkNodeIntoBucket(iBucket, iNewNode);
    return iNewNode;
}

int (UnitKeywordCountMap_t::*g_pfnUnitKeywordCountMapFindOrInsert)(const EUnitKeyword&, const int32_t&) =
    &UnitKeywordCountMap_t::FindOrInsert;
