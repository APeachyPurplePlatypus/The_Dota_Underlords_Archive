// src: host.dll:0x1dbc80, 0x1dbe70, 0x1dbfa0, 0x1dc1a0 (Tier1 CUtlHashMap<K, V> leaders)
// Source 2 Tier1 CUtlHashMap<K, V> (RehashNodesInBucket, RemoveAt, Find) across host.dll, server.dll, client.dll.

#include <stdint.h>
#include <stddef.h>
#include <string.h>

int MurmurHash2(const void* key, size_t len, uint32_t seed, int unused);

template <class T, class I = int>
class CUtlMemory {
public:
    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    T* Base() { return m_pMemory; }
    const T* Base() const { return m_pMemory; }
    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
};

template <class T, class A = CUtlMemory<T>>
class CUtlVector {
public:
    int m_Size;
    A m_Memory;

    int Count() const { return m_Size; }
    T& operator[](int i) { return m_Memory[i]; }
    const T& operator[](int i) const { return m_Memory[i]; }
};

class CLargeVarBitVec {
public:
    int m_numBits;
    int m_numInts;
    uint32_t* m_pInts;
    uint32_t m_iBitStringStorage;
    uint32_t m_nReserved;

    bool IsBitSet(int bitNum) const {
        return (m_pInts[(uint32_t)bitNum >> 5] & (1u << (bitNum & 31))) != 0;
    }

    void Set(int bitNum) {
        uint32_t* pInt = &m_pInts[bitNum >> 5];
        *pInt |= (1 << (bitNum & 31));
    }
};

static_assert(sizeof(CLargeVarBitVec) == 0x18, "CLargeVarBitVec size");

struct CUtlStringKey {
    char* m_pString;
};

template <class K>
struct HashMapKeyTraits {
    static int Hash(const K& key) {
        return MurmurHash2(&key, (int)sizeof(K), 0x417, 0);
    }
    static bool Equal(const K& a, const K& b) {
        return a == b;
    }
};

template <>
struct HashMapKeyTraits<const char*> {
    static int Hash(const char* const& key) {
        return MurmurHash2(key, (int)strlen(key), 0x417, 0);
    }
    static bool Equal(const char* const& a, const char* const& b) {
        return strcmp(a, b) == 0;
    }
};

template <>
struct HashMapKeyTraits<CUtlStringKey> {
    static int Hash(const CUtlStringKey& key) {
        const char* s = key.m_pString ? key.m_pString : "";
        return MurmurHash2(s, (int)strlen(s), 0x417, 0);
    }
    static bool Equal(const CUtlStringKey& a, const CUtlStringKey& b) {
        const char* sa = a.m_pString ? a.m_pString : "";
        const char* sb = b.m_pString ? b.m_pString : "";
        return strcmp(sa, sb) == 0;
    }
};

template <class K, class V>
class CUtlHashMap {
public:
    struct Node_t {
        K m_key;
        V m_elem;
        int m_iNextNode;
    };

    CUtlVector<int> m_vecHashBuckets;
    CLargeVarBitVec m_bitsMigratedBuckets;
    CUtlMemory<Node_t> m_memNodes;
    int m_iNodeFreeListHead;
    int m_cElements;
    int m_nMaxElement;
    int m_nMinRehashedBucket;
    int m_nMaxRehashedBucket;

    static int IndexToFreeNodeID(int i) { return -3 - i; }

    bool IsValidIndex(int i) const {
        return i >= 0 && i < m_nMaxElement && m_memNodes[i].m_iNextNode >= -1;
    }

    void UnlinkNodeFromBucket(int iBucket, int iNode) {
        int iHead = m_vecHashBuckets[iBucket];
        int iNext = m_memNodes[iNode].m_iNextNode;
        if (iHead == iNode) {
            m_vecHashBuckets[iBucket] = iNext;
        } else {
            int iCur = iHead;
            while (iCur != -1) {
                if (m_memNodes[iCur].m_iNextNode == iNode) {
                    m_memNodes[iCur].m_iNextNode = iNext;
                    break;
                }
                iCur = m_memNodes[iCur].m_iNextNode;
            }
        }
    }

    void LinkNodeIntoBucket(int iBucket, int iNode) {
        m_memNodes[iNode].m_iNextNode = m_vecHashBuckets[iBucket];
        m_vecHashBuckets[iBucket] = iNode;
    }

    bool RemoveNodeFromBucket(int iBucket, int iNode) {
        int iCur = m_vecHashBuckets[iBucket];
        while (iCur != -1) {
            if (iNode == iCur) {
                UnlinkNodeFromBucket(iBucket, iNode);
                m_memNodes[iCur].m_iNextNode = IndexToFreeNodeID(m_iNodeFreeListHead);
                m_iNodeFreeListHead = iCur;
                if (--m_cElements == 0) {
                    m_nMinRehashedBucket = m_vecHashBuckets.Count();
                }
                return true;
            }
            iCur = m_memNodes[iCur].m_iNextNode;
        }
        return false;
    }

    void RehashNodesInBucket(int iSrcBucket) {
        m_bitsMigratedBuckets.Set(iSrcBucket);
        int iNode = m_vecHashBuckets[iSrcBucket];
        while (iNode != -1) {
            int iNodeNext = m_memNodes[iNode].m_iNextNode;
            int hash = HashMapKeyTraits<K>::Hash(m_memNodes[iNode].m_key);
            int iDstBucket = hash & (m_vecHashBuckets.Count() - 1);
            if (iDstBucket != iSrcBucket) {
                UnlinkNodeFromBucket(iSrcBucket, iNode);
                LinkNodeIntoBucket(iDstBucket, iNode);
            }
            iNode = iNodeNext;
        }
    }

    void RemoveAt(int iNode) {
        if (!IsValidIndex(iNode))
            return;

        int hash = HashMapKeyTraits<K>::Hash(m_memNodes[iNode].m_key);
        int nBuckets = m_vecHashBuckets.Count();
        int iBucket = hash & (nBuckets - 1);
        if (!RemoveNodeFromBucket(iBucket, iNode)) {
            for (nBuckets >>= 1; nBuckets >= m_nMinRehashedBucket; nBuckets >>= 1) {
                iBucket = hash & (nBuckets - 1);
                if (!m_bitsMigratedBuckets.IsBitSet(iBucket)) {
                    if (RemoveNodeFromBucket(iBucket, iNode))
                        return;
                }
            }
        }
    }

    int Find(const K& key) const {
        if (m_cElements == 0)
            return -1;
        int hash = HashMapKeyTraits<K>::Hash(key);
        int nBuckets = m_vecHashBuckets.Count();
        int iBucket = hash & (nBuckets - 1);
        int iNode = m_vecHashBuckets[iBucket];
        while (iNode != -1) {
            if (HashMapKeyTraits<K>::Equal(m_memNodes[iNode].m_key, key))
                return iNode;
            iNode = m_memNodes[iNode].m_iNextNode;
        }
        for (nBuckets >>= 1; nBuckets >= m_nMinRehashedBucket; nBuckets >>= 1) {
            iBucket = hash & (nBuckets - 1);
            if (!m_bitsMigratedBuckets.IsBitSet(iBucket)) {
                iNode = m_vecHashBuckets[iBucket];
                while (iNode != -1) {
                    if (HashMapKeyTraits<K>::Equal(m_memNodes[iNode].m_key, key))
                        return iNode;
                    iNode = m_memNodes[iNode].m_iNextNode;
                }
            }
        }
        return -1;
    }
};

static_assert(sizeof(CUtlHashMap<uint64_t, void*>) == 0x58, "CUtlHashMap size");

struct UtlHashVec3Value {
    float x;
    float y;
    float z;
};

struct UtlHashPairPtrValue {
    void* m_pFirst;
    void* m_pSecond;
};

struct UtlHashVecRefValue {
    int m_nCount;
    void* m_pElements;
    int m_nAlloc;
    int m_nGrow;
};

static_assert(sizeof(UtlHashVec3Value) == 12, "UtlHashVec3Value size");
static_assert(sizeof(UtlHashPairPtrValue) == 16, "UtlHashPairPtrValue size");
static_assert(sizeof(UtlHashVecRefValue) == 24, "UtlHashVecRefValue size");

// Explicit instantiations matching observed Source 2 CUtlHashMap node layouts across host/server/client.
template void CUtlHashMap<uint8_t, int>::RehashNodesInBucket(int);
template void CUtlHashMap<uint8_t, UtlHashVec3Value>::RehashNodesInBucket(int);
template void CUtlHashMap<uint16_t, void*>::RehashNodesInBucket(int);
template void CUtlHashMap<uint32_t, int>::RehashNodesInBucket(int);
template void CUtlHashMap<uint32_t, void*>::RehashNodesInBucket(int);
template void CUtlHashMap<uint32_t, void*>::RemoveAt(int);
template int  CUtlHashMap<uint32_t, void*>::Find(const uint32_t&) const;
template void CUtlHashMap<uint32_t, UtlHashPairPtrValue>::RehashNodesInBucket(int);
template void CUtlHashMap<uint32_t, UtlHashVecRefValue>::RehashNodesInBucket(int);
template void CUtlHashMap<uint64_t, int>::RehashNodesInBucket(int);
template void CUtlHashMap<uint64_t, int>::RemoveAt(int);
template void CUtlHashMap<uint64_t, void*>::RehashNodesInBucket(int);
template void CUtlHashMap<uint64_t, void*>::RemoveAt(int);
template int  CUtlHashMap<uint64_t, void*>::Find(const uint64_t&) const;
template void CUtlHashMap<const char*, void*>::RehashNodesInBucket(int);
template void CUtlHashMap<const char*, void*>::RemoveAt(int);
template void CUtlHashMap<CUtlStringKey, void*>::RehashNodesInBucket(int);
