#pragma once
// src: server.dll:0x2d95c0 (CUtlHashMap<int, float>::InsertUnconstructed, 675 B), mac552 server 0x5a0380 & 0x551af0;
//      public tier1/utlhashmap.h InsertUnconstructed + work/src/server.dll/include/h5_dac_pseudo_random.h.
// Shared by the linked groups of the modifier handlers that roll with RollPseudoRandomPercentage (h5_dac_pseudo_random.h).
// InsertUnconstructed is a member of each group: all callers pass bAllowDupes = false, so the link removes the parameter.
#include "source2/server_entities.h"
#include "source2/dac_modifier.h"
#include "source2/tier1/utlhashmap.h"
#include "h5_dac_pseudo_random.h"

extern uint32_t MurmurHash2(const void* key, int len, uint32_t seed);                           // src: server.dll:0xbdf3b0
extern void UtlHashMap_IntFloat_EnsureCapacity(CUtlHashMap<int, float>* pMap, int num);         // src: server.dll:0x2da2b0
extern void UtlHashMap_IntFloat_RehashNodesInBucket(CUtlHashMap<int, float>* pMap, int iBucket);// src: server.dll:0x2da460

template <>
inline uint32_t HashFunctorMurmur2<int>::operator()(const int& key) const
{
    return MurmurHash2(&key, sizeof(int), 0x3501a674u);
}

// src: public tier1 utlhashmap.h AllocNode
inline int AllocNode(CUtlHashMap<int, float>& map)
{
    if (map.m_cElements == map.m_nMaxElement) {
        map.m_cElements++;
        return map.m_nMaxElement++;
    }
    int iNodeRet = map.m_iNodeFreeListHead;
    map.m_iNodeFreeListHead = -3 - map.m_memNodes[iNodeRet].m_iNextNode;
    map.m_cElements++;
    return iNodeRet;
}

template <>
int CUtlHashMap<int, float>::InsertUnconstructed(const int& key, int* piNodeExistingIfDupe, bool bAllowDupes)
{
    if (m_cElements >= m_vecHashBuckets.Count()) {
        int nNew = m_vecHashBuckets.Count() * 2;
        UtlHashMap_IntFloat_EnsureCapacity(this, nNew < 16 ? 16 : nNew);
    }
    if (m_cElements >= m_memNodes.Count()) {
        m_memNodes.Grow(m_memNodes.Count() * 2);
    }

    if (m_nMinRehashedBucket < m_nMaxRehashedBucket) {
        while (m_nMinRehashedBucket < m_nMaxRehashedBucket) {
            if (m_vecHashBuckets[m_nMinRehashedBucket].m_iNode != kInvalidIndex &&
                !m_bitsMigratedBuckets.IsBitSet(m_nMinRehashedBucket)) {
                UtlHashMap_IntFloat_RehashNodesInBucket(this, m_nMinRehashedBucket);
                m_nMinRehashedBucket++;
                break;
            }
            m_nMinRehashedBucket++;
        }
        if (m_nMinRehashedBucket >= m_nMaxRehashedBucket) {
            m_nMinRehashedBucket = m_vecHashBuckets.Count();
            m_nMaxRehashedBucket = kInvalidIndex;
            m_bitsMigratedBuckets.Resize(0);
        }
    }

    int hash = (int)m_HashFunc(key);
    int cBucketsToModAgainst = m_vecHashBuckets.Count() >> 1;
    int iBucket = hash & (cBucketsToModAgainst - 1);
    while (iBucket >= m_nMinRehashedBucket && !m_bitsMigratedBuckets.IsBitSet(iBucket)) {
        UtlHashMap_IntFloat_RehashNodesInBucket(this, iBucket);
        cBucketsToModAgainst >>= 1;
        iBucket = hash & (cBucketsToModAgainst - 1);
    }

    if (!bAllowDupes && m_cElements) {
        int iBucket2 = hash & (m_vecHashBuckets.Count() - 1);
        IndexType_t iNode = FindInBucket(iBucket2, key);
        if (piNodeExistingIfDupe)
            *piNodeExistingIfDupe = iNode;
        if (iNode != kInvalidIndex)
            return kInvalidIndex;
    }

    IndexType_t iNewNode = AllocNode(*this);
    m_memNodes[iNewNode].m_iNextNode = kInvalidIndex;
    m_memNodes[iNewNode].m_key = key;

    iBucket = hash & (m_vecHashBuckets.Count() - 1);
    LinkNodeIntoBucket(iBucket, iNewNode);

    if (piNodeExistingIfDupe)
        *piNodeExistingIfDupe = kInvalidIndex;
    return iNewNode;
}
