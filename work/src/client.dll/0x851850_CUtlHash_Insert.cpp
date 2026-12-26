// src: disasm (client.dll:0x851850, caller 0x83fc30 passes 8-byte {int32_t, int32_t} entry);
//      standard Source tier1 CUtlHash<T>::Insert (utlhash.h) layout:
//      +0x00 CUtlVector<CUtlVector<T>> m_Buckets, +0x18 m_CompareFunc, +0x20 m_KeyFunc,
//      +0x28 m_bPowerOfTwo, +0x2c m_ModMask; calls UtlMemory_CalcNewAllocationCount (0xc05c10)
//      and UtlMemoryGrowRealloc (0xc05b90). Element struct name HashEntry_t is guess - 8-byte pair from 0x83ff7c.

#include <stddef.h>
#include <stdint.h>

extern int32_t UtlMemory_CalcNewAllocationCount(int32_t nAllocCount, int32_t nGrowSize, int32_t nNewSize, int32_t nBytesItem); // src: client.dll:0xc05c10
extern void* UtlMemoryGrowRealloc(void* pOld, bool bOwnOld, size_t nNewBytes, size_t nOldBytes); // src: client.dll:0xc05b90

typedef uint32_t UtlHashHandle_t;

// src: guess - 8-byte {key, index} entry constructed at client.dll:0x83ff7c
struct HashKeyIndexEntry_t {
    int32_t m_nKey;
    int32_t m_nIndex;
};
static_assert(sizeof(HashKeyIndexEntry_t) == 8, "HashKeyIndexEntry_t size");

template <typename T>
class CUtlHashMemory {
public:
    T* m_pMemory;
    int32_t m_nAllocationCount;
    uint32_t m_nGrowSize;

    void Grow(int32_t nNum = 1) {
        if ((m_nGrowSize & 0x40000000u) != 0) {
            return;
        }
        int32_t nRequested = m_nAllocationCount + nNum;
        int32_t nNewAlloc = UtlMemory_CalcNewAllocationCount(
            m_nAllocationCount, static_cast<int32_t>(m_nGrowSize & 0x3FFFFFFFu), nRequested, static_cast<int32_t>(sizeof(T)));
        if (nNewAlloc < nRequested) {
            if (nNewAlloc == 0 && static_cast<int32_t>(nNewAlloc - 1) >= nRequested) {
                --nNewAlloc;
            } else {
                while (nNewAlloc < nRequested) {
                    nNewAlloc = (nNewAlloc + nRequested) / 2;
                }
            }
        }
        m_pMemory = static_cast<T*>(UtlMemoryGrowRealloc(
            m_pMemory,
            (m_nGrowSize & 0xC0000000u) == 0,
            static_cast<size_t>(nNewAlloc) * sizeof(T),
            static_cast<size_t>(m_nAllocationCount) * sizeof(T)));
        if ((m_nGrowSize & 0xC0000000u) != 0) {
            m_nGrowSize &= 0x3FFFFFFFu;
        }
        m_nAllocationCount = nNewAlloc;
    }
};

template <typename T>
class CUtlHashVector {
public:
    int32_t m_Size;
    CUtlHashMemory<T> m_Memory;

    int32_t Count() const { return m_Size; }
    T& operator[](int32_t i) { return m_Memory.m_pMemory[i]; }
    const T& operator[](int32_t i) const { return m_Memory.m_pMemory[i]; }

    int32_t AddToTail(const T& src) {
        int32_t nIndex = m_Size;
        if (nIndex == m_Memory.m_nAllocationCount) {
            m_Memory.Grow(1);
        }
        ++m_Size;
        m_Memory.m_pMemory[nIndex] = src;
        return nIndex;
    }
};
static_assert(sizeof(CUtlHashVector<HashKeyIndexEntry_t>) == 24, "CUtlHashVector size");

template <typename Data>
class CUtlHash {
public:
    typedef bool (*CompareFunc_t)(const Data&, const Data&);
    typedef uint32_t (*KeyFunc_t)(const Data&);

    UtlHashHandle_t Insert(const Data& src); // src: client.dll:0x851850

    static UtlHashHandle_t BuildHandle(int32_t ndxBucket, int32_t ndxKeyData) {
        return (static_cast<UtlHashHandle_t>(ndxBucket) << 16) | static_cast<UtlHashHandle_t>(ndxKeyData);
    }

    CUtlHashVector<CUtlHashVector<Data>> m_Buckets; // +0x00
    CompareFunc_t m_CompareFunc;                   // +0x18
    KeyFunc_t m_KeyFunc;                           // +0x20
    bool m_bPowerOfTwo;                            // +0x28
    uint32_t m_ModMask;                            // +0x2c
};
static_assert(offsetof(CUtlHash<HashKeyIndexEntry_t>, m_CompareFunc) == 0x18, "m_CompareFunc");
static_assert(offsetof(CUtlHash<HashKeyIndexEntry_t>, m_KeyFunc) == 0x20, "m_KeyFunc");
static_assert(offsetof(CUtlHash<HashKeyIndexEntry_t>, m_bPowerOfTwo) == 0x28, "m_bPowerOfTwo");
static_assert(offsetof(CUtlHash<HashKeyIndexEntry_t>, m_ModMask) == 0x2c, "m_ModMask");

template <typename Data>
UtlHashHandle_t CUtlHash<Data>::Insert(const Data& src) {
    uint32_t key = m_KeyFunc(src);
    int32_t ndxBucket;
    if (m_bPowerOfTwo) {
        ndxBucket = static_cast<int32_t>(key & m_ModMask);
    } else {
        ndxBucket = static_cast<int32_t>(key % static_cast<uint32_t>(m_Buckets.Count()));
    }

    CUtlHashVector<Data>& bucket = m_Buckets[ndxBucket];
    int32_t nCount = bucket.Count();
    int32_t ndxKeyData = 0;
    for (; ndxKeyData < nCount; ++ndxKeyData) {
        if (m_CompareFunc(bucket[ndxKeyData], src)) {
            break;
        }
    }

    if (ndxKeyData == nCount) {
        int32_t nAdded = m_Buckets[ndxBucket].AddToTail(src);
        return BuildHandle(ndxBucket, nAdded);
    }

    return BuildHandle(ndxBucket, ndxKeyData);
}

template UtlHashHandle_t CUtlHash<HashKeyIndexEntry_t>::Insert(const HashKeyIndexEntry_t& src);
