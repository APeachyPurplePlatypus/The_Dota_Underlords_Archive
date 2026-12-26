#pragma once
// Public Source SDK tier1/utlhash.h: a hash table of buckets, each bucket a CUtlVector. Declaration subset.
// src: server.dll:0x1feee0 (Purge), 0x1f30a0 / 0x1f3230 (GetFirstHandle / GetNextHandle, the destructor).

#include <stdint.h>

#include "utlvector.h"

typedef unsigned int UtlHashHandle_t;

template <class Data, typename C = bool (*)(const Data&, const Data&), typename K = unsigned int (*)(const Data&)>
class CUtlHash {
public:
    typedef C CompareFunc_t;
    typedef K KeyFunc_t;

    CUtlHash(int bucketCount = 0, int growCount = 0, int initCount = 0, CompareFunc_t compareFunc = 0, KeyFunc_t keyFunc = 0);
    ~CUtlHash() { Purge(); }

    bool IsValidHandle(UtlHashHandle_t handle) const {
        int ndxBucket = GetBucketIndex(handle);
        int ndxKeyData = GetKeyDataIndex(handle);
        return ndxBucket < m_Buckets.Count() && ndxKeyData < m_Buckets[ndxBucket].Count();
    }

    static UtlHashHandle_t InvalidHandle() { return (UtlHashHandle_t)~0; }
    void Purge();

    UtlHashHandle_t GetFirstHandle() const { return GetNextHandle((UtlHashHandle_t)-1); }
    UtlHashHandle_t GetNextHandle(UtlHashHandle_t handle) const;

    UtlHashHandle_t Insert(const Data& src);
    UtlHashHandle_t Insert(const Data& src, bool* pDidInsert);
    UtlHashHandle_t Find(const Data& src) const;

    Data& operator[](UtlHashHandle_t handle) { return Element(handle); }
    const Data& operator[](UtlHashHandle_t handle) const { return Element(handle); }
    Data& Element(UtlHashHandle_t handle) { return m_Buckets[GetBucketIndex(handle)][GetKeyDataIndex(handle)]; }
    const Data& Element(UtlHashHandle_t handle) const { return m_Buckets[GetBucketIndex(handle)][GetKeyDataIndex(handle)]; }

protected:
    typedef CUtlVector<Data> HashBucketList_t;

    static bool IsPowerOfTwo(int nValue) { return (nValue & (nValue - 1)) == 0; }
    // public SDK CUtlMemory::SetGrowSize; the two top bits of the grow size mark external buffers
    static void SetGrowSize(HashBucketList_t& bucket, int growSize) {
        bucket.m_Memory.m_nGrowSize &= 0xc0000000;
        bucket.m_Memory.m_nGrowSize |= growSize & 0x3fffffff;
    }

    bool DoFind(const Data& src, unsigned int* pBucket, int* pIndex) const;

    static int GetBucketIndex(UtlHashHandle_t handle) { return (handle >> 16) & 0xffff; }
    static int GetKeyDataIndex(UtlHashHandle_t handle) { return handle & 0xffff; }
    static UtlHashHandle_t BuildHandle(int ndxBucket, int ndxKeyData) {
        UtlHashHandle_t handle = ndxKeyData;
        handle |= (ndxBucket << 16);
        return handle;
    }

    CUtlVector<CUtlVector<Data> > m_Buckets; // +0x00
    CompareFunc_t m_CompareFunc;             // +0x18
    KeyFunc_t m_KeyFunc;
    bool m_bPowerOfTwo;
    unsigned int m_ModMask;
};

// src: server.dll:0xba0450, client.dll:0x8e7b0
template <class Data, typename C, typename K>
CUtlHash<Data, C, K>::CUtlHash(int bucketCount, int growCount, int initCount, CompareFunc_t compareFunc, KeyFunc_t keyFunc)
    : m_CompareFunc(compareFunc), m_KeyFunc(keyFunc) {
    bucketCount = (bucketCount < 65536) ? bucketCount : 65536;
    m_Buckets.SetCountNonDestructively(bucketCount);
    for (int i = 0; i < bucketCount; i++) {
        m_Buckets[i].SetCountNonDestructively(initCount);
        SetGrowSize(m_Buckets[i], growCount);
    }
    m_bPowerOfTwo = IsPowerOfTwo(bucketCount);
    m_ModMask = m_bPowerOfTwo ? (bucketCount - 1) : 0;
}

template <class Data, typename C, typename K>
void CUtlHash<Data, C, K>::Purge() {
    int bucketCount = m_Buckets.Count();
    for (int ndxBucket = 0; ndxBucket < bucketCount; ndxBucket++) {
        m_Buckets[ndxBucket].Purge();
    }
}

template <class Data, typename C, typename K>
UtlHashHandle_t CUtlHash<Data, C, K>::GetNextHandle(UtlHashHandle_t handle) const {
    ++handle; // start at the first possible handle after the one given

    int bi = GetBucketIndex(handle);
    int ki = GetKeyDataIndex(handle);

    int nBuckets = m_Buckets.Count();
    for (; bi < nBuckets; ++bi) {
        if (ki < m_Buckets[bi].Count()) {
            return BuildHandle(bi, ki);
        }

        ki = 0;
    }

    return InvalidHandle();
}

template <class Data, typename C, typename K>
bool CUtlHash<Data, C, K>::DoFind(const Data& src, unsigned int* pBucket, int* pIndex) const {
    // generate the data "key"
    unsigned int key = m_KeyFunc(src);

    // hash the "key" - get the correct hash table "bucket"
    unsigned int ndxBucket;
    if (m_bPowerOfTwo) {
        *pBucket = ndxBucket = (key & m_ModMask);
    } else {
        int bucketCount = m_Buckets.Count();
        *pBucket = ndxBucket = key % bucketCount;
    }

    int ndxKeyData = 0;
    const CUtlVector<Data>& bucket = m_Buckets[ndxBucket];
    int keyDataCount = bucket.Count();
    for (ndxKeyData = 0; ndxKeyData < keyDataCount; ndxKeyData++) {
        if (m_CompareFunc(bucket.Element(ndxKeyData), src))
            break;
    }

    if (ndxKeyData == keyDataCount)
        return false;

    *pIndex = ndxKeyData;
    return true;
}

template <class Data, typename C, typename K>
UtlHashHandle_t CUtlHash<Data, C, K>::Find(const Data& src) const {
    unsigned int ndxBucket;
    int ndxKeyData;

    if (DoFind(src, &ndxBucket, &ndxKeyData))
        return BuildHandle(ndxBucket, ndxKeyData);

    return InvalidHandle();
}

// src: public Source SDK utlhash.h, expanded in client.dll:0x83f420 and 0x83fc30
template <class Data, typename C, typename K>
UtlHashHandle_t CUtlHash<Data, C, K>::Insert(const Data& src) {
    unsigned int ndxBucket;
    int ndxKeyData;

    if (DoFind(src, &ndxBucket, &ndxKeyData))
        return BuildHandle(ndxBucket, ndxKeyData);

    ndxKeyData = m_Buckets[ndxBucket].AddToTail(src);
    return BuildHandle(ndxBucket, ndxKeyData);
}

// src: server.dll:0x1fb620 (string vectors), inlined in 0x1f33b0
template <class Data, typename C, typename K>
UtlHashHandle_t CUtlHash<Data, C, K>::Insert(const Data& src, bool* pDidInsert) {
    unsigned int ndxBucket;
    int ndxKeyData;

    if (DoFind(src, &ndxBucket, &ndxKeyData)) {
        *pDidInsert = false;
        return BuildHandle(ndxBucket, ndxKeyData);
    }

    CUtlVector<Data>& bucket = m_Buckets[ndxBucket];
    *pDidInsert = true;
    ndxKeyData = bucket.AddToTail(src);
    return BuildHandle(ndxBucket, ndxKeyData);
}
