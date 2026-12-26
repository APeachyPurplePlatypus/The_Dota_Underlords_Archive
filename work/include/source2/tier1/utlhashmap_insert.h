#pragma once
// CUtlHashMap::InsertUnconstructed for the sources that instantiate it. IncrementalRehash and AllocNode are members in the public
// header; they are free functions here because tier1/utlhashmap.h does not declare them.
#include "utlhashmap.h"

// src: public utlhashmap.h IncrementalRehash in the bit-vector form (expanded at client.dll:0xb97906)
template <typename K, typename T, typename L, typename H>
inline void UtlHashMap_IncrementalRehash(CUtlHashMap<K, T, L, H>& map)
{
    if (map.m_nMinRehashedBucket < map.m_nMaxRehashedBucket) {
        while (map.m_nMinRehashedBucket < map.m_nMaxRehashedBucket) {
            // see if the bucket needs rehashing
            if (map.m_vecHashBuckets[map.m_nMinRehashedBucket].m_iNode != map.kInvalidIndex
                && !map.m_bitsMigratedBuckets.IsBitSet(map.m_nMinRehashedBucket)) {
                // rehash this bucket
                map.RehashNodesInBucket(map.m_nMinRehashedBucket);
                // only actively do one - don't want to do it too fast since we may be on a rapid growth path
                ++map.m_nMinRehashedBucket;
                break;
            }

            // nothing to rehash in that bucket - increment and look again
            ++map.m_nMinRehashedBucket;
        }

        if (map.m_nMinRehashedBucket >= map.m_nMaxRehashedBucket) {
            // we're done; don't need any bits anymore
            map.m_nMinRehashedBucket = map.m_vecHashBuckets.Count();
            map.m_nMaxRehashedBucket = map.kInvalidIndex;
            map.m_bitsMigratedBuckets.Resize(0);
        }
    }
}

// src: public utlhashmap.h AllocNode
template <typename K, typename T, typename L, typename H>
inline int UtlHashMap_AllocNode(CUtlHashMap<K, T, L, H>& map)
{
    // if we're out of free elements, get the max
    if (map.m_cElements == map.m_nMaxElement) {
        map.m_cElements++;
        return map.m_nMaxElement++;
    }

    // pull from the free list
    int iNewNode = map.m_iNodeFreeListHead;
    map.m_iNodeFreeListHead = (0 - map.m_memNodes[iNewNode].m_iNextNode) - 3;
    map.m_cElements++;
    return iNewNode;
}

// src: public utlhashmap.h InsertUnconstructed; client.dll:0xb97810. Returns kInvalidIndex when the key is there already.
template <typename K, typename T, typename L, typename H>
int CUtlHashMap<K, T, L, H>::InsertUnconstructed(const KeyType_t& key, IndexType_t* piNodeExistingIfDupe, bool bAllowDupes)
{
    // make sure we have room in the hash table
    if (m_cElements >= m_vecHashBuckets.Count())
        EnsureCapacity(UTLHASHMAP_MAX(16, m_vecHashBuckets.Count() * 2));
    if (m_cElements >= m_memNodes.Count())
        m_memNodes.Grow(m_memNodes.Count() * 2);

    // rehash incrementally
    UtlHashMap_IncrementalRehash(*this);

    // hash the item
    int hash = (int)m_HashFunc(key);

    // migrate data forward, if necessary
    int cBucketsToModAgainst = m_vecHashBuckets.Count() >> 1;
    int iBucket = hash & (cBucketsToModAgainst - 1);
    while (iBucket >= m_nMinRehashedBucket && !m_bitsMigratedBuckets.IsBitSet(iBucket)) {
        RehashNodesInBucket(iBucket);
        cBucketsToModAgainst >>= 1;
        iBucket = hash & (cBucketsToModAgainst - 1);
    }

    // prevent duplicates if necessary
    if (!bAllowDupes && m_cElements) {
        // look in the bucket to see if we have a conflict
        int iBucket2 = hash & (m_vecHashBuckets.Count() - 1);
        IndexType_t iNode = FindInBucket(iBucket2, key);
        if (piNodeExistingIfDupe)
            *piNodeExistingIfDupe = iNode;
        if (iNode != kInvalidIndex)
            return kInvalidIndex;
    }

    // make an item
    int iNewNode = UtlHashMap_AllocNode(*this);
    m_memNodes[iNewNode].m_iNextNode = kInvalidIndex;
    CopyConstruct(&m_memNodes[iNewNode].m_key, key);

    iBucket = hash & (m_vecHashBuckets.Count() - 1);

    // link ourselves in
    LinkNodeIntoBucket(iBucket, iNewNode);

    if (piNodeExistingIfDupe)
        *piNodeExistingIfDupe = kInvalidIndex;

    // return the new node
    return iNewNode;
}

// src: public utlhashmap.h InsertOrReplace; expanded at client.dll:0x80742a and 0x8076cd. Returns the node of the key.
template <typename K, typename T, typename L, typename H>
inline int UtlHashMap_InsertOrReplace(CUtlHashMap<K, T, L, H>& map, const K& key, const T& insert)
{
    int iNodeExisting;
    int iNodeInserted = map.InsertUnconstructed(key, &iNodeExisting, false);
    if (iNodeInserted != map.kInvalidIndex) {
        map.m_memNodes[iNodeInserted].m_elem = insert;
        return iNodeInserted;
    }
    map.m_memNodes[iNodeExisting].m_elem = insert;
    return iNodeExisting;
}
