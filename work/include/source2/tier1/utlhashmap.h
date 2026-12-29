#pragma once
// tier1 CUtlHashMap<K, T, L, H>: the SECOND open hash map of this build (worker h4, 2026-11-29, as tier1/utlhashmaplarge.h;
// renamed and moved here by xp5 after ct3's finding that the modules hold two maps with the same 0x58-byte member list).
// This one keeps its migrated-bucket bits in a bit vector whose word pointer is at +0x10 (map +0x28) and which is resized
// through the one-argument server.dll:0xbefcc0; it has 7 users: the pseudo-random map of CDAC_NPC (0x2d95c0, 0x2da2b0) and
// the entity2 save / restore map (0x769c80, 0x773170, 0x773320). The mainstream map (bit vector words at map +0x20,
// Resize(int, bool) server.dll:0xc6910, 85 users) is CUtlHashMapLarge in tier1/utlhashmaplarge.h.
// guess: class name CUtlHashMap (the other public tier1 open hash map; its InsertUnconstructed(key, piNodeExistingIfDupe,
//        bAllowDupes) is the public tier1 utlhashmap.h signature, mac552 server 0x5a0380). No type name of this map
//        survives in the Windows, mac or Linux build.
// src: server.dll:0x2d95c0 = InsertUnconstructed of the <int, float> instantiation (675 B): body is the Steamworks-era
//      tier1/utlhashmap.h InsertUnconstructed statement for statement (ResizeTable(MAX(16, buckets * 2)) 0x2da2b0,
//      m_memNodes.Grow(count * 2) through the CUtlMemory helpers 0xbdc690 / 0xbdc610 with element size 12,
//      IncrementalRehash with RehashNodesInBucket 0x2da460, MurmurHash2(&key, 4, 0x3501a674) 0xbdf3b0, duplicate walk,
//      AllocNode from the free list, LinkNodeIntoBucket, *piNodeExistingIfDupe).
//      Layout from the six containers the CDAC_NPC constructor server.dll:0x2aee10 initialises (+0x610, +0x698, +0x6f0,
//      +0x748, +0x7a0, +0x7f8; 0x58 bytes each: +0x40 = -1, +0x4c / +0x50 = -1) and the accesses of 0x2d95c0.
// The shipped Windows InsertUnconstructed receives two arguments (key, piNodeExistingIfDupe): the public header's third
// parameter bAllowDupes is not passed by any of the 36 call sites (r9 is never set). The mac build of the same source
// passes it (mac552 server 0x5a0380 / caller 0x551af0), so the Windows shape is a link-time argument removal and the
// declaration below keeps the three-parameter form (h5, 2026-11-29).
#include <stddef.h>
#include <stdint.h>
#include "generichash.h"
#include "utlmemory.h"
#include "utlvector.h"
#include "utlhashmaplarge.h" // CDefEquals

// The bit vector of this map: public tier1/bitvec.h member order with 32-bit counts (inline word before the pointer),
// one-argument Resize out of line in the tier1 object range (server.dll:0xbefcc0 reads m_numInts at +0x04 and tests /
// frees the pointer at +0x10; 0x2d95c0 reads the word array through +0x10).
// guess: name CUtlHashMapBitVec (it is not the CVarBitVecBase<int> of CUtlHashMapLarge, whose pointer is at +0x08; the
//        save / restore header work/include/source2/saverestore_hashmap_ops.h has the same class as CVarBitVecSave).
class CUtlHashMapBitVec {
public:
    void Resize(int nBits); // src: server.dll:0xbefcc0
    // src: guess - signed 64-bit word index (0x2da47a / 0xb97600 sar rcx, 5) with 32-bit bit offset (and eax, 0x1f).
    void Set(ptrdiff_t nBit) { m_pInt[nBit >> 5] |= 1u << (static_cast<int>(nBit) & 31); }
    bool IsBitSet(ptrdiff_t nBit) const { return (m_pInt[nBit >> 5] & (1u << (static_cast<int>(nBit) & 31))) != 0; }

    int32_t m_numBits;            // +0x00
    int32_t m_numInts;            // +0x04
    uint32_t m_iBitStringStorage; // +0x08 inline single-word storage
    uint32_t* m_pInt;             // +0x10
};
static_assert(sizeof(CUtlHashMapBitVec) == 0x18, "CUtlHashMapBitVec size");

// The hash of this map is MurmurHash2(&key, sizeof(key), 0x3501a674) (server.dll:0x2d95c0), not the functor of
// CUtlHashMapLarge. guess: name HashFunctorMurmur2.
template <typename K> struct HashFunctorMurmur2 {
    uint32_t operator()(const K& key) const { return MurmurHash2(&key, sizeof(key), 0x3501a674u); }
};

template <typename K, typename T, typename L = CDefEquals<K>, typename H = HashFunctorMurmur2<K> >
class CUtlHashMap {
public:
    typedef K KeyType_t;
    typedef T ElemType_t;
    typedef int IndexType_t;
    enum { kInvalidIndex = -1 };

    // Inserts the key unless it is present; returns the node of the key either way (public utlhashmap.h Insert).
    IndexType_t Insert(const KeyType_t& key, const ElemType_t& insert)
    {
        IndexType_t iNodeExisting;
        IndexType_t iNodeInserted = InsertUnconstructed(key, &iNodeExisting, false);
        if (iNodeInserted != kInvalidIndex) {
            m_memNodes[iNodeInserted].m_elem = insert;
            return iNodeInserted;
        }
        return iNodeExisting;
    }

    ElemType_t& Element(IndexType_t i) { return m_memNodes[i].m_elem; }
    const ElemType_t& Element(IndexType_t i) const { return m_memNodes[i].m_elem; }
    ElemType_t& operator[](IndexType_t i) { return m_memNodes[i].m_elem; }
    int Count() const { return m_cElements; }
    IndexType_t MaxElement() const { return m_nMaxElement; }
    static IndexType_t InvalidIndex() { return kInvalidIndex; }
    // src: client.dll:0xb8aaa0, 0xb88ff0 (the three tests of the entry walk)
    bool IsValidIndex(IndexType_t i) const { return i >= 0 && i < m_nMaxElement && m_memNodes[i].m_iNextNode >= -1; }

    IndexType_t Find(const KeyType_t& key) const;
    IndexType_t FindInBucket(int iBucket, const KeyType_t& key) const;

    // Out of line in the shipped modules (server.dll:0x2d95c0 for <int, float>).
    // Three parameters as in the public header: mac552 server 0x5a0380 (the <int, float> instantiation) receives
    // bAllowDupes in ecx and its caller 0x551af0 passes 0. The Windows body and its 36 call sites do not carry it:
    // the argument was removed at link time, so 0x2d95c0 and every caller are link-time shapes (recordable only from a
    // /GL group that contains 0x2d95c0).
    IndexType_t InsertUnconstructed(const KeyType_t& key, IndexType_t* piNodeExistingIfDupe, bool bAllowDupes = false);

    void EnsureCapacity(int amount);
    void RehashNodesInBucket(int iBucketSrc);
    void LinkNodeIntoBucket(int iBucket, int iNewNode);
    bool RemoveNodeFromBucket(int iBucket, int iNodeToRemove);
    void RemoveAll();

    // src: client.dll:0x0e7bd0 releases the bucket storage before the nodes.
    void Purge() {
        for (int index = 0; index < MaxElement(); ++index) {
            if (!IsValidIndex(index))
                continue;
            Destruct(&m_memNodes[index].m_key);
            Destruct(&m_memNodes[index].m_elem);
        }
        m_cElements = 0;
        m_nMaxElement = 0;
        m_iNodeFreeListHead = kInvalidIndex;
        m_nMinRehashedBucket = kInvalidIndex;
        m_nMaxRehashedBucket = kInvalidIndex;
        m_bitsMigratedBuckets.Resize(0);
        m_vecHashBuckets.Purge();
        m_memNodes.Purge();
    }

    struct HashBucket_t {
        IndexType_t m_iNode;
    };
    struct Node_t {
        KeyType_t m_key;
        ElemType_t m_elem;
        IndexType_t m_iNextNode;
    };

    CUtlVector<HashBucket_t> m_vecHashBuckets;   // +0x00
    CUtlHashMapBitVec m_bitsMigratedBuckets;     // +0x18
    CUtlMemory<Node_t> m_memNodes;               // +0x30
    IndexType_t m_iNodeFreeListHead;             // +0x40
    IndexType_t m_cElements;                     // +0x44
    IndexType_t m_nMaxElement;                   // +0x48
    IndexType_t m_nMinRehashedBucket;            // +0x4c
    IndexType_t m_nMaxRehashedBucket;            // +0x50
    L m_EqualityFunc;                            // +0x54
    H m_HashFunc;                                // +0x55
};
typedef CUtlHashMap<int, float> CUtlHashMapLayoutCheck_t;
static_assert(sizeof(CUtlHashMapLayoutCheck_t) == 0x58, "CUtlHashMap size");
static_assert(offsetof(CUtlHashMapLayoutCheck_t, m_memNodes) == 0x30, "CUtlHashMap::m_memNodes");
static_assert(offsetof(CUtlHashMapLayoutCheck_t, m_nMinRehashedBucket) == 0x4c, "CUtlHashMap::m_nMinRehashedBucket");

// src: public tier1 utlhashmap.h FindInBucket
template <typename K, typename T, typename L, typename H>
inline int CUtlHashMap<K, T, L, H>::FindInBucket(int iBucket, const KeyType_t& key) const
{
    if (m_vecHashBuckets[iBucket].m_iNode != kInvalidIndex) {
        IndexType_t iNode = m_vecHashBuckets[iBucket].m_iNode;
        do {
            if (m_EqualityFunc(key, m_memNodes[iNode].m_key))
                return iNode;

            iNode = m_memNodes[iNode].m_iNextNode;
        } while (iNode != kInvalidIndex);
    }

    return kInvalidIndex;
}

// src: public tier1 utlhashmap.h Find. The lower bound of the walk over the older tables is at least 1 here
// (client.dll:0xb8a9e9..0xb8a9f6), CUtlHashMapLarge has no such limit.
template <typename K, typename T, typename L, typename H>
inline int CUtlHashMap<K, T, L, H>::Find(const KeyType_t& key) const
{
    if (m_cElements == 0)
        return kInvalidIndex;

    // hash the item
    int hash = (int)m_HashFunc(key);

    // look in the current bucket first
    int cBucketsToModAgainst = m_vecHashBuckets.Count();
    int iNode = FindInBucket(hash & (cBucketsToModAgainst - 1), key);
    if (iNode != kInvalidIndex)
        return iNode;

    // not found? may be in an older bucket
    int cMinBucketsToMod = UTLHASHMAP_MAX(1, m_nMinRehashedBucket);
    cBucketsToModAgainst >>= 1;
    while (cBucketsToModAgainst >= cMinBucketsToMod) {
        int iBucket = hash & (cBucketsToModAgainst - 1);

        if (!m_bitsMigratedBuckets.IsBitSet(iBucket)) {
            int iNode2 = FindInBucket(iBucket, key);
            if (iNode2 != kInvalidIndex)
                return iNode2;
        }

        cBucketsToModAgainst >>= 1;
    }

    return kInvalidIndex;
}

// src: public utlhashmap.h EnsureCapacity; server.dll:0x2da2b0, client.dll:0xbe040 (the body of CUtlHashMapLarge with the
//      one-argument Resize of this map's bit vector)
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMap<K, T, L, H>::EnsureCapacity(int amount)
{
    m_memNodes.EnsureCapacity(amount);

    if (amount <= m_vecHashBuckets.Count())
        return;
    int cBucketsNeeded = UTLHASHMAP_MAX(16, m_vecHashBuckets.Count());
    while (cBucketsNeeded < amount)
        cBucketsNeeded *= 2;

    // grow the hash buckets
    int grow = cBucketsNeeded - m_vecHashBuckets.Count();
    int iFirst = m_vecHashBuckets.AddMultipleToTail(grow);
    // clear all the new data to invalid bits
    memset(&m_vecHashBuckets[iFirst], 0xFFFFFFFF, grow * sizeof(m_vecHashBuckets[iFirst]));

    // we'll have to rehash, all the buckets that existed before growth
    m_nMinRehashedBucket = 0;
    m_nMaxRehashedBucket = iFirst;
    if (m_cElements > 0) {
        // remove all the current bits
        m_bitsMigratedBuckets.Resize(0);
        // re-add new bits; these will all be reset to 0
        m_bitsMigratedBuckets.Resize(m_vecHashBuckets.Count());
    } else {
        // no elements - no rehashing
        m_nMinRehashedBucket = m_vecHashBuckets.Count();
    }
}

// src: public tier1/utlhashmap.h, server.dll:0x2da460
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMap<K, T, L, H>::LinkNodeIntoBucket(int iBucket, int iNewNode)
{
    // add into the start of the bucket's list
    m_memNodes[iNewNode].m_iNextNode = m_vecHashBuckets[iBucket].m_iNode;
    m_vecHashBuckets[iBucket].m_iNode = iNewNode;
}

// src: public tier1/utlhashmap.h, server.dll:0x2da460
template <typename K, typename T, typename L, typename H>
inline bool CUtlHashMap<K, T, L, H>::RemoveNodeFromBucket(int iBucket, int iNodeToRemove)
{
    IndexType_t iNodeHead = m_vecHashBuckets[iBucket].m_iNode;
    IndexType_t iNodeNext = m_memNodes[iNodeToRemove].m_iNextNode;
    if (iNodeHead == iNodeToRemove) {
        m_vecHashBuckets[iBucket].m_iNode = iNodeNext;
        return true;
    }

    IndexType_t iNode = iNodeHead;
    while (iNode != kInvalidIndex) {
        if (m_memNodes[iNode].m_iNextNode == iNodeToRemove) {
            m_memNodes[iNode].m_iNextNode = iNodeNext;
            return true;
        }
        iNode = m_memNodes[iNode].m_iNextNode;
    }

    return false;
}

// src: public tier1/utlhashmap.h, server.dll:0x2da460
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMap<K, T, L, H>::RehashNodesInBucket(int iBucketSrc)
{
    // mark us as migrated
    m_bitsMigratedBuckets.Set(iBucketSrc);

    // walk the list of items, re-hashing them
    IndexType_t iNode = m_vecHashBuckets[iBucketSrc].m_iNode;
    while (iNode != kInvalidIndex) {
        IndexType_t iNodeNext = m_memNodes[iNode].m_iNextNode;

        // work out where the node should go
        const KeyType_t& key = m_memNodes[iNode].m_key;
        int hash = (int)m_HashFunc(key);
        int iBucketDest = hash & (m_vecHashBuckets.Count() - 1);

        // if the hash bucket has changed, move it
        if (iBucketDest != iBucketSrc) {
            // remove from this bucket list
            RemoveNodeFromBucket(iBucketSrc, iNode);

            // link into new bucket list
            LinkNodeIntoBucket(iBucketDest, iNode);
        }
        iNode = iNodeNext;
    }
}

// src: public tier1 utlhashmap.h RemoveAll; client.dll:0xb88635, 0xb889bc (CDebugLayout::Rebuild)
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMap<K, T, L, H>::RemoveAll()
{
    if (m_cElements > 0) {
        for (int i = 0; i < m_nMaxElement; i++) {
            if (IsValidIndex(i)) {
                Destruct(&m_memNodes[i].m_key);
                Destruct(&m_memNodes[i].m_elem);
            }
        }
        m_cElements = 0;
        m_nMaxElement = 0;
        m_iNodeFreeListHead = kInvalidIndex;
        m_nMinRehashedBucket = m_vecHashBuckets.Count();
        m_nMaxRehashedBucket = kInvalidIndex;
        m_bitsMigratedBuckets.Resize(0);
        memset(m_vecHashBuckets.Base(), 0xFF, m_vecHashBuckets.Count() * sizeof(HashBucket_t));
    }
}
