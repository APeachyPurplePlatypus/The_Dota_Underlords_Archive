#pragma once
// tier1 CUtlHashMapLarge<K, T, L, H>: the open hash map of the game / econ / tier1 job code of this build (85 users in
// server.dll: DAC game rules / game modes / item schema, econ 0x99b0b0..0x9cda80, CCoJobMgr 0xbf2100..0xbf3fa0).
// Text by worker ct3 (2026-11-29, formerly tier1/utlhashmaplarge_inorder.h); constructors, destructor, RemoveAll and the
// Find early-out by worker xp5.
//
// The modules contain TWO open hash maps with the same 0x58-byte member list and different bit vectors:
//   (a) THIS FILE: bit vector words at +0x08 (map +0x20), Resize(int, bool) = server.dll:0xc6910 / client.dll:0xbc370 /
//       host.dll:0x1db910. Readers of the word pointer at map +0x20: CCoJobMgr constructor server.dll:0xbefec8,
//       CDAC_GM_Duos::GetPartner 0x1d8b49, CDACPlayerItemSlots::QueuePostCombatTransfer 0x326bf4, destructor 0x1dd48f.
//   (b) tier1/utlhashmap.h (CUtlHashMap): bit vector words at +0x10 (map +0x28), Resize(int) = server.dll:0xbefcc0
//       (7 callers: the pseudo-random map of CDAC_NPC and the entity2 save / restore map).
// Name evidence for (a): mac552 __PRETTY_FUNCTION__ "void MirrorCombat(CMsgRoundCombat &, const
// CUtlHashMapLarge<const CMsgCombatEvent *, bool> &, const CMsgRoundCombat &)" (Windows counterpart server.dll:0x1b7de0
// calls 0xc6910), and the public econ sources name the item-schema maps CUtlHashMapLarge.
//
// Bodies: public tier1 utlhashmaplarge.h / utlhashmap.h (EnsureCapacity, AllocNode, RehashNodesInBucket,
// LinkNodeIntoBucket, Find, FindInBucket, RemoveAll statement order) in the bit-vector form this build has
// (m_bitsMigratedBuckets + m_nMinRehashedBucket / m_nMaxRehashedBucket).
// InsertInternal's third parameter: mac552 server 0x5a44c0 (this, key, insert, mode in ecx: `cmp r15d,2` skips the
// duplicate search, `test r15d,r15d` on a found key overwrites the element). The Windows link removed it: the shipped
// Windows bodies (server.dll:0x2d8690 and its 8 siblings) take three arguments, so they are link-time shapes.
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "generichash.h"
#include "utlmemory.h"
#include "utlvector.h"

// src: public tier1/bitvec.h CVarBitVecBase<BITCOUNTTYPE> / CBitVecT / CLargeVarBitVec; member ORDER as this build has
//      it for (a): server.dll:0xc6910 reads m_numInts at +0x04 and the word pointer at +0x08 (public order has the
//      inline word first), so the inline word is the last member.
// src: public bitvec.h CalcNumIntsForBits / GetEndMask (function-local mask table: server.dll:0x113a110)
inline int CalcNumIntsForBits(int numBits) { return (numBits + (32 - 1)) / 32; }
inline unsigned GetEndMask(int numBits)
{
    static unsigned bitStringEndMasks[] = {
        0xffffffff, 0x00000001, 0x00000003, 0x00000007, 0x0000000f, 0x0000001f, 0x0000003f, 0x0000007f,
        0x000000ff, 0x000001ff, 0x000003ff, 0x000007ff, 0x00000fff, 0x00001fff, 0x00003fff, 0x00007fff,
        0x0000ffff, 0x0001ffff, 0x0003ffff, 0x0007ffff, 0x000fffff, 0x001fffff, 0x003fffff, 0x007fffff,
        0x00ffffff, 0x01ffffff, 0x03ffffff, 0x07ffffff, 0x0fffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff,
    };

    return bitStringEndMasks[numBits & (32 - 1)];
}

template <typename BITCOUNTTYPE>
class CVarBitVecBase {
public:
    // src: public bitvec.h constructor (the whole object cleared) and destructor (FreeInts); CCoJobMgr constructor
    //      server.dll:0xbefec0 (24 bytes zeroed), map destructor server.dll:0x1dd482 (`m_numInts > 1` free, pointer cleared)
    CVarBitVecBase() { memset(this, 0, sizeof(*this)); }
    ~CVarBitVecBase() { FreeInts(); }

    void Resize(int numBits, bool bClearAll = false); // src: server.dll:0xc6910 (BITCOUNTTYPE = int)
    int GetNumBits() const { return m_numBits; }
    int GetNumDWords() const { return m_numInts; }
    uint32_t* Base() { return m_pInt; }
    const uint32_t* Base() const { return m_pInt; }
    unsigned GetEndMask() const { return ::GetEndMask(GetNumBits()); }
    void AllocInts(int numInts);
    void ReallocInts(int numInts);
    void FreeInts();

    BITCOUNTTYPE m_numBits;       // +0x00
    BITCOUNTTYPE m_numInts;       // +0x04
    uint32_t* m_pInt;             // +0x08
    uint32_t m_iBitStringStorage; // +0x10 inline single-word storage
};

template <class BASE_OPS>
class CBitVecT : public BASE_OPS {
public:
    // src: public bitvec.h CBitVecT constructor ("Initialize bitstring by clearing all bits") and ClearAll; this build's
    //      ClearAll has no null test of the word pointer (server.dll:0xbefec8: count and pointer loaded, memset called)
    CBitVecT() { ClearAll(); }
    void ClearAll() { memset(this->Base(), 0, this->GetNumDWords() * sizeof(int)); }

    // src: public bitvec.h CBitVecT::Get(uint32 bitNum) (BitVec_Int = bitNum >> 5, BitVec_Bit = 1 << (bitNum & 31))
    bool Get(uint32_t bitNum) const
    {
        const uint32_t* pInt = this->Base() + (bitNum >> 5);
        return (*pInt & (1 << (bitNum & 31))) != 0;
    }
    // src: public bitvec.h CBitVecT::Set(int bitNum)
    void Set(int bitNum)
    {
        uint32_t* pInt = this->Base() + (bitNum >> 5);
        *pInt |= (1 << (bitNum & 31));
    }
};

class CLargeVarBitVec : public CBitVecT<CVarBitVecBase<int> > {};
static_assert(sizeof(CLargeVarBitVec) == 0x18, "CLargeVarBitVec size");

// src: public tier0 basetypes.h MAX (macro form: the shipped EnsureCapacity selects with `cmovl count -> 16`)
#define UTLHASHMAP_MAX(a, b) (((a) > (b)) ? (a) : (b))

// src: public tier1 utlhashmap.h functors.
template <typename K> struct CDefEquals {
    bool operator()(const K& lhs, const K& rhs) const { return lhs == rhs; }
};
// guess: name HashIntMix32 (the 32-bit finalizer mix inlined at every int-keyed call site: `x ^= x >> 16;
//        x *= 0x85ebca6b; x ^= x >> 13; x *= 0xc2b2ae35; x ^= x >> 16`, e.g. server.dll:0x2d87db..0x2d8803)
inline uint32_t HashIntMix32(uint32_t n)
{
    n ^= n >> 16;
    n *= 0x85ebca6b;
    n ^= n >> 13;
    n *= 0xc2b2ae35;
    n ^= n >> 16;
    return n;
}
// src: public tier1 generichash.h HashItem (MurmurHash3_32 of the item's bytes with seed 1047): the pointer-keyed Find
//      inlined in CDAC_GM_Duos::GetPartner, server.dll:0x1d8ad9..0x1d8aeb = 0xbdf820(&key, 8, 0x417, false).
template <typename T> inline uint32_t HashItem(const T& item)
{
    return MurmurHash3_32(&item, sizeof(item), 1047);
}
template <typename K> struct HashFunctor {
    uint32_t operator()(const K& key) const { return HashItem(key); }
};
// integer keys use the 32-bit mix (public header: HashFunctor specialisations for the integer types)
template <> struct HashFunctor<int> {
    uint32_t operator()(const int& key) const { return HashIntMix32((uint32_t)key); }
};
template <> struct HashFunctor<uint32_t> {
    uint32_t operator()(const uint32_t& key) const { return HashIntMix32(key); }
};

// src: mac552 server 0x5a44c0 (values of the third InsertInternal argument). guess: the three names.
enum EUtlHashMapInsertMode {
    k_EUtlHashMapInsert_ReplaceExisting = 0, // found key: element overwritten, existing index returned
    k_EUtlHashMapInsert_LeaveExisting = 1,   // found key: existing index returned
    k_EUtlHashMapInsert_AllowDupes = 2,      // no search
};

template <typename K, typename T, typename L = CDefEquals<K>, typename H = HashFunctor<K> >
class CUtlHashMapLarge {
public:
    typedef K KeyType_t;
    typedef T ElemType_t;
    typedef int IndexType_t;
    typedef L EqualityFunc_t;
    typedef H HashFunc_t;
    enum { kInvalidIndex = -1 };

    // src: public utlhashmaplarge.h constructor; store order of the CCoJobMgr constructor server.dll:0xbefee6..0xbefef2
    CUtlHashMapLarge()
    {
        m_cElements = 0;
        m_nMaxElement = 0;
        m_nMinRehashedBucket = InvalidIndex();
        m_nMaxRehashedBucket = InvalidIndex();
        m_iNodeFreeListHead = InvalidIndex();
    }
    // src: public utlhashmaplarge.h; out of line server.dll:0x1dd410 (241 B, maps with trivially destructible nodes)
    ~CUtlHashMapLarge() { RemoveAll(); }

    void RemoveAll();
    // src: public utlhashmaplarge.h IsValidIndex (CCoJobMgr destructor server.dll:0xbf01c0..0xbf01d2)
    bool IsValidIndex(IndexType_t i) const { return i >= 0 && i < m_nMaxElement && m_memNodes[i].m_iNextNode >= -1; }

    ElemType_t& Element(IndexType_t i) { return m_memNodes[i].m_elem; }
    const ElemType_t& Element(IndexType_t i) const { return m_memNodes[i].m_elem; }
    ElemType_t& operator[](IndexType_t i) { return m_memNodes[i].m_elem; }
    const ElemType_t& operator[](IndexType_t i) const { return m_memNodes[i].m_elem; }
    const KeyType_t& Key(IndexType_t i) const { return m_memNodes[i].m_key; }
    int Count() const { return m_cElements; }
    IndexType_t MaxElement() const { return m_nMaxElement; }
    static IndexType_t InvalidIndex() { return kInvalidIndex; }

    IndexType_t Find(const KeyType_t& key) const;
    // public utlhashmap.h (assert text "!m_mapSlotIndexToPendingTransfer.HasElement( nSlotIndex )", server.dll:0xdfc850)
    // src: public SDK CUtlMap::FindElement; server.dll:0x1a0cd0
    ElemType_t FindElement(const KeyType_t& key, const ElemType_t& defaultValue) const
    {
        IndexType_t i = Find(key);
        if (i == InvalidIndex())
            return defaultValue;
        return Element(i);
    }
    bool HasElement(const KeyType_t& key) const { return Find(key) != kInvalidIndex; }
    void EnsureCapacity(int num);
    // src: public utlhashmap.h Remove(key); expanded in CCoJobMgr::RemoveJob (server.dll:0xbf4f0b..0xbf4fe9)
    void Remove(const KeyType_t& key)
    {
        int iMap = Find(key);
        if (iMap != InvalidIndex())
            RemoveAt(iMap);
    }
    void RemoveAt(IndexType_t i);

    // guess: both wrapper names (public utlhashmap.h has FindOrInsert(key) and FindOrInsert(key, insert) with these
    //        meanings). Shipped out of line with InsertInternal expanded in them: server.dll:0x2d8690 (key, insert:
    //        an existing key is returned untouched) and server.dll:0x2d8370 (key only: Find first, then an insert of a
    //        default element without a second search).
    // src: public utlhashmap.h Insert(key, insert) ("if key exists, update its value"): mac552 server 0x5d896b passes
    //      mode 0 to InsertInternal 0x635b40 from CDACPlayerItemSlots::QueuePostCombatTransfer.
    IndexType_t Insert(const KeyType_t& key, const ElemType_t& insert)
    {
        return InsertInternal(key, insert, k_EUtlHashMapInsert_ReplaceExisting);
    }
    IndexType_t FindOrInsert(const KeyType_t& key, const ElemType_t& insert)
    {
        return InsertInternal(key, insert, k_EUtlHashMapInsert_LeaveExisting);
    }
    IndexType_t FindOrInsert(const KeyType_t& key)
    {
        IndexType_t i = Find(key);
        if (i != kInvalidIndex)
            return i;
        return InsertInternal(key, ElemType_t(), k_EUtlHashMapInsert_AllowDupes);
    }

    // Three-argument form on mac552; the Windows link folded the mode into each body (see the file comment).
    IndexType_t InsertInternal(const KeyType_t& key, const ElemType_t& insert, EUtlHashMapInsertMode eMode);

    struct HashBucket_t {
        IndexType_t m_iNode;
    };
    struct Node_t {
        KeyType_t m_key;
        ElemType_t m_elem;
        IndexType_t m_iNextNode;
    };

    IndexType_t FreeNodeIDToIndex(IndexType_t i) const { return (0 - i) - 3; }
    IndexType_t FreeNodeIndexToID(IndexType_t i) const { return (-3) - i; }

    IndexType_t FindInBucket(int iBucket, const KeyType_t& key) const;
    IndexType_t AllocNode();
    void RehashNodesInBucket(int iBucket);
    void LinkNodeIntoBucket(int iBucket, int iNewNode);
    bool RemoveNodeFromBucket(int iBucket, int iNodeToRemove);
    void FreeNode(int iNode);
    bool FreeNodeInBucket(int iBucket, int iNodeToFree);
    void IncrementalRehash();

    CUtlVector<HashBucket_t> m_vecHashBuckets; // +0x00
    CLargeVarBitVec m_bitsMigratedBuckets;     // +0x18
    CUtlMemory<Node_t> m_memNodes;             // +0x30
    IndexType_t m_iNodeFreeListHead;           // +0x40
    IndexType_t m_cElements;                   // +0x44
    IndexType_t m_nMaxElement;                 // +0x48
    IndexType_t m_nMinRehashedBucket;          // +0x4c
    IndexType_t m_nMaxRehashedBucket;          // +0x50
    EqualityFunc_t m_EqualityFunc;             // +0x54
    HashFunc_t m_HashFunc;                     // +0x55
};
typedef CUtlHashMapLarge<int, int> CUtlHashMapLargeInOrderLayoutCheck_t;
static_assert(sizeof(CUtlHashMapLargeInOrderLayoutCheck_t) == 0x58, "CUtlHashMapLarge size");
static_assert(offsetof(CUtlHashMapLargeInOrderLayoutCheck_t, m_memNodes) == 0x30, "CUtlHashMapLarge::m_memNodes");
static_assert(offsetof(CUtlHashMapLargeInOrderLayoutCheck_t, m_nMinRehashedBucket) == 0x4c, "CUtlHashMapLarge::m_nMinRehashedBucket");

// src: public utlhashmap.h EnsureCapacity; one body per node size: server.dll:0x1fbf10 (12-byte nodes), client.dll:0xbcd80.
// Node sizes 8, 16, 32 and 64 differ from shipped in the padding in front of one label only (client.dll:0xc0ce70).
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMapLarge<K, T, L, H>::EnsureCapacity(int amount)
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

// src: public utlhashmap.h AllocNode
template <typename K, typename T, typename L, typename H>
inline int CUtlHashMapLarge<K, T, L, H>::AllocNode()
{
    // if we're out of free elements, get the max
    if (m_cElements == m_nMaxElement) {
        m_cElements++;
        return m_nMaxElement++;
    }

    // pull from the free list
    int iNewNode = m_iNodeFreeListHead;
    m_iNodeFreeListHead = FreeNodeIDToIndex(m_memNodes[iNewNode].m_iNextNode);
    m_cElements++;
    return iNewNode;
}

// src: public utlhashmap.h LinkNodeIntoBucket
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMapLarge<K, T, L, H>::LinkNodeIntoBucket(int iBucket, int iNewNode)
{
    // add into the start of the bucket's list
    m_memNodes[iNewNode].m_iNextNode = m_vecHashBuckets[iBucket].m_iNode;
    m_vecHashBuckets[iBucket].m_iNode = iNewNode;
}

// src: public utlhashmap.h FindInBucket
template <typename K, typename T, typename L, typename H>
inline int CUtlHashMapLarge<K, T, L, H>::FindInBucket(int iBucket, const KeyType_t& key) const
{
    if (m_vecHashBuckets[iBucket].m_iNode != kInvalidIndex) {
        IndexType_t iNode = m_vecHashBuckets[iBucket].m_iNode;
        do {
            // equality check
            if (m_EqualityFunc(key, m_memNodes[iNode].m_key))
                return iNode;

            iNode = m_memNodes[iNode].m_iNextNode;
        } while (iNode != kInvalidIndex);
    }

    return kInvalidIndex;
}

// src: public utlhashmap.h RehashNodesInBucket in the bit-vector form (server.dll:0x2d9870, 287 B)
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMapLarge<K, T, L, H>::RehashNodesInBucket(int iBucketSrc)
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

// src: public utlhashmap.h IncrementalRehash in the bit-vector form (inlined in server.dll:0x2d8690 at 0x2d8763)
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMapLarge<K, T, L, H>::IncrementalRehash()
{
    if (m_nMinRehashedBucket < m_nMaxRehashedBucket) {
        while (m_nMinRehashedBucket < m_nMaxRehashedBucket) {
            // see if the bucket needs rehashing
            if (m_vecHashBuckets[m_nMinRehashedBucket].m_iNode != kInvalidIndex
                && !m_bitsMigratedBuckets.Get(m_nMinRehashedBucket)) {
                // rehash this bucket
                RehashNodesInBucket(m_nMinRehashedBucket);
                // only actively do one - don't want to do it too fast since we may be on a rapid growth path
                ++m_nMinRehashedBucket;
                break;
            }

            // nothing to rehash in that bucket - increment and look again
            ++m_nMinRehashedBucket;
        }

        if (m_nMinRehashedBucket >= m_nMaxRehashedBucket) {
            // we're done; don't need any bits anymore
            m_nMinRehashedBucket = m_vecHashBuckets.Count();
            m_nMaxRehashedBucket = kInvalidIndex;
            m_bitsMigratedBuckets.Resize(0);
        }
    }
}

// src: server.dll:0x2d990b..0x2d9954 (inlined in RehashNodesInBucket: head test, then a walk that compares each
//      node's link with the node to remove); statement form after the public utlhashmap.h RemoveNodeFromBucket.
template <typename K, typename T, typename L, typename H>
inline bool CUtlHashMapLarge<K, T, L, H>::RemoveNodeFromBucket(int iBucket, int iNodeToRemove)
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

// src: public utlhashmap.h Find in the bit-vector form (inlined at server.dll:0x2d83b8..0x2d845f)
// InsertInternal matches where the insert mode is a live argument (client.dll:0xc0db60, 0xc0e860); where every caller passes
// the same mode the shipped body has it folded in at link time.
template <typename K, typename T, typename L, typename H>
inline int CUtlHashMapLarge<K, T, L, H>::Find(const KeyType_t& key) const
{
    // the early-out precedes the hash: server.dll:0x1d8ac9 (CDAC_GM_Duos::GetPartner, `cmp m_cElements,0; je` before the
    // MurmurHash3_32 call) and 0x326b6c (CDACPlayerItemSlots::QueuePostCombatTransfer)
    if (m_cElements == 0)
        return kInvalidIndex;

    // hash the item
    int hash = (int)m_HashFunc(key);

    // look in the current bucket first (keeping cBucketsToModAgainst after the first lookup matches
    // shipped MSVC 14.29 r9/r8 allocation byte-for-byte, e.g. client.dll:0x6ac3b0 260/260 B)
    int iNode = FindInBucket(hash & (m_vecHashBuckets.Count() - 1), key);
    if (iNode != kInvalidIndex)
        return iNode;

    // not found? may be in an older bucket
    int cBucketsToModAgainst = m_vecHashBuckets.Count() >> 1;
    while (cBucketsToModAgainst >= m_nMinRehashedBucket) {
        int iBucket = hash & (cBucketsToModAgainst - 1);

        if (!m_bitsMigratedBuckets.Get(iBucket)) {
            int iNode2 = FindInBucket(iBucket, key);
            if (iNode2 != kInvalidIndex)
                return iNode2;
        }

        cBucketsToModAgainst >>= 1;
    }

    return kInvalidIndex;
}

// src: public utlhashmaplarge.h RemoveAll; server.dll:0x1dd41a..0x1dd454 (inlined in the destructor)
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMapLarge<K, T, L, H>::RemoveAll()
{
    for (IndexType_t i = 0; i < m_nMaxElement; ++i) {
        if (IsValidIndex(i))
            Destruct(&m_memNodes[i]);
    }

    m_cElements = 0;
    m_nMaxElement = 0;
    m_iNodeFreeListHead = InvalidIndex();
    m_nMinRehashedBucket = m_vecHashBuckets.Count();
    m_nMaxRehashedBucket = InvalidIndex();
    m_bitsMigratedBuckets.Resize(0);
    memset(m_vecHashBuckets.Base(), 0xFF, m_vecHashBuckets.Count() * sizeof(HashBucket_t));
}

// src: mac552 server 0x5a44c0 (statement order and the mode tests); public utlhashmap.h InsertUnconstructed for the
//      statements both share.
template <typename K, typename T, typename L, typename H>
inline int CUtlHashMapLarge<K, T, L, H>::InsertInternal(const KeyType_t& key, const ElemType_t& insert, EUtlHashMapInsertMode eMode)
{
    // make sure we have room in the hash table
    if (m_cElements >= m_vecHashBuckets.Count())
        EnsureCapacity(UTLHASHMAP_MAX(16, m_vecHashBuckets.Count() * 2));
    if (m_cElements >= m_memNodes.Count())
        m_memNodes.Grow(m_memNodes.Count() * 2);

    // rehash incrementally
    IncrementalRehash();

    // hash the item
    int hash = (int)m_HashFunc(key);

    // migrate data forward, if necessary
    int cBucketsToModAgainst = m_vecHashBuckets.Count() >> 1;
    int iBucket = hash & (cBucketsToModAgainst - 1);
    while (iBucket >= m_nMinRehashedBucket && !m_bitsMigratedBuckets.Get(iBucket)) {
        RehashNodesInBucket(iBucket);
        cBucketsToModAgainst >>= 1;
        iBucket = hash & (cBucketsToModAgainst - 1);
    }

    // prevent duplicates if necessary
    if (eMode != k_EUtlHashMapInsert_AllowDupes && m_cElements) {
        // look in the bucket to see if we have a conflict
        int iBucket2 = hash & (m_vecHashBuckets.Count() - 1);
        IndexType_t iNode = FindInBucket(iBucket2, key);
        if (iNode != kInvalidIndex) {
            // a duplicate - update in place when asked to
            if (eMode == k_EUtlHashMapInsert_ReplaceExisting)
                Element(iNode) = insert;
            return iNode;
        }
    }

    // make an item
    int iNewNode = AllocNode();
    m_memNodes[iNewNode].m_iNextNode = kInvalidIndex;
    CopyConstruct(&m_memNodes[iNewNode].m_key, key);
    CopyConstruct(&m_memNodes[iNewNode].m_elem, insert);

    iBucket = hash & (m_vecHashBuckets.Count() - 1);

    // link ourselves in
    LinkNodeIntoBucket(iBucket, iNewNode);

    // return the new node
    return iNewNode;
}

// src: server.dll:0x9cb950 (statement order); public utlhashmap.h FreeNode
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMapLarge<K, T, L, H>::FreeNode(int iNode)
{
    Destruct(&m_memNodes[iNode]);
    m_memNodes[iNode].m_iNextNode = FreeNodeIndexToID(m_iNodeFreeListHead);
    m_iNodeFreeListHead = iNode;
    if (--m_cElements == 0)
        m_nMinRehashedBucket = m_vecHashBuckets.Count();
}

// guess: name. Looks for the node itself, not for an equal key (server.dll:0x9cb9e0 compares indices).
template <typename K, typename T, typename L, typename H>
inline bool CUtlHashMapLarge<K, T, L, H>::FreeNodeInBucket(int iBucket, int iNodeToFree)
{
    IndexType_t iNode = m_vecHashBuckets[iBucket].m_iNode;
    while (iNode != kInvalidIndex) {
        if (iNodeToFree == iNode) {
            RemoveNodeFromBucket(iBucket, iNodeToFree);
            FreeNode(iNode);
            return true;
        }
        iNode = m_memNodes[iNode].m_iNextNode;
    }
    return false;
}

// src: public utlhashmap.h RemoveAt in the bit-vector form (server.dll:0x9cb950)
template <typename K, typename T, typename L, typename H>
inline void CUtlHashMapLarge<K, T, L, H>::RemoveAt(IndexType_t i)
{
    if (!IsValidIndex(i))
        return;

    int hash = (int)m_HashFunc(m_memNodes[i].m_key);
    int cBucketsToModAgainst = m_vecHashBuckets.Count();
    if (FreeNodeInBucket(hash & (cBucketsToModAgainst - 1), i))
        return;

    // may be in an older bucket
    cBucketsToModAgainst >>= 1;
    while (cBucketsToModAgainst >= m_nMinRehashedBucket) {
        int iBucket = hash & (cBucketsToModAgainst - 1);
        if (!m_bitsMigratedBuckets.Get(iBucket) && FreeNodeInBucket(iBucket, i))
            return;
        cBucketsToModAgainst >>= 1;
    }
}

// src: public bitvec.h CVarBitVecBase<BITCOUNTTYPE>::Resize / AllocInts / ReallocInts / FreeInts (malloc / realloc /
//      free = g_pMemAlloc); server.dll:0xc6910 (452 B). Differences of this build from the public text, read from the
//      shipped body: (1) a heap block that shrinks to one word is copied into the inline word with a library copy of
//      numInts words (call at 0xc69bc; the callee is the CRT body recorded as memcpy, which is also memmove);
//      (2) the inline word is copied out AFTER m_pInt is stored (0xc69a2..0xc69a9: the overlap-safe order of memmove;
//      `*m_pInt = m_iBitStringStorage` and memcpy both load the word before the store); (3) the one-word tests are
//      `<= 1` / `> 1`; (4) the end-mask index is masked, not a signed remainder.
template <typename BITCOUNTTYPE>
inline void CVarBitVecBase<BITCOUNTTYPE>::Resize(int resizeNumBits, bool bClearAll)
{
    int newIntCount = CalcNumIntsForBits(resizeNumBits);
    if (newIntCount != GetNumDWords()) {
        if (Base()) {
            ReallocInts(newIntCount);
            if (!bClearAll && resizeNumBits >= GetNumBits()) {
                Base()[GetNumDWords() - 1] &= GetEndMask();
                memset(Base() + GetNumDWords(), 0, (newIntCount - GetNumDWords()) * sizeof(int));
            }
        } else {
            // Figure out how many ints are needed
            AllocInts(newIntCount);
            // Initialize bitstring by clearing all bits
            bClearAll = true;
        }

        m_numInts = newIntCount;
    } else if (!bClearAll && resizeNumBits >= GetNumBits() && Base()) {
        Base()[GetNumDWords() - 1] &= GetEndMask();
    }

    if (bClearAll && Base()) {
        memset(Base(), 0, newIntCount * sizeof(int));
    }

    // store the new size and end mask
    m_numBits = resizeNumBits;
}

template <typename BITCOUNTTYPE>
inline void CVarBitVecBase<BITCOUNTTYPE>::AllocInts(int numInts)
{
    if (numInts == 0)
        return;

    if (numInts <= 1) {
        m_pInt = &m_iBitStringStorage;
        return;
    }

    m_pInt = (uint32_t*)g_pMemAlloc->Alloc(numInts * sizeof(int));
}

template <typename BITCOUNTTYPE>
inline void CVarBitVecBase<BITCOUNTTYPE>::ReallocInts(int numInts)
{
    if (numInts == 0) {
        FreeInts();
        return;
    }

    if (m_pInt == &m_iBitStringStorage) {
        if (numInts > 1) {
            m_pInt = ((uint32_t*)g_pMemAlloc->Alloc(numInts * sizeof(int)));
            memmove(m_pInt, &m_iBitStringStorage, sizeof(m_iBitStringStorage));
        }

        return;
    }

    if (numInts <= 1) {
        memcpy(&m_iBitStringStorage, m_pInt, numInts * sizeof(int));
        g_pMemAlloc->Free(m_pInt);
        m_pInt = &m_iBitStringStorage;
        return;
    }

    m_pInt = (uint32_t*)g_pMemAlloc->Realloc(m_pInt, numInts * sizeof(int));
}

template <typename BITCOUNTTYPE>
inline void CVarBitVecBase<BITCOUNTTYPE>::FreeInts()
{
    if (m_numInts > 1) {
        g_pMemAlloc->Free(m_pInt);
    }
    m_pInt = nullptr;
}
