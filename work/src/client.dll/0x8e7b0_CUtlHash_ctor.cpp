// src: public SDK tier1/utlhash.h CUtlHash(int bucketCount, int growCount, int initCount, compare, key): the bucket cap
//      0x10000, the per-bucket count and grow size, the power-of-two flag (+0x1a) and the modulo mask (+0x1c) are in the
//      shipped body (server.dll:0xba0450).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier1/utlvector.h"

template <class T, class C, class K>
class CUtlHash {
public:
    CUtlHash(int bucketCount, int growCount, int initCount, C compareFunc, K keyFunc);

private:
    typedef CUtlVector<T> HashBucketList_t;

    static bool IsPowerOfTwo(int nValue) { return (nValue & (nValue - 1)) == 0; }
    // src: public SDK CUtlMemory::SetGrowSize; the two top bits of the grow size mark external buffers.
    static void SetGrowSize(HashBucketList_t& bucket, int growSize) {
        bucket.m_Memory.m_nGrowSize &= 0xc0000000;
        bucket.m_Memory.m_nGrowSize |= growSize & 0x3fffffff;
    }

    CUtlVector<HashBucketList_t> m_Buckets; // +0x00
    C m_CompareFunc;                        // +0x18
    K m_KeyFunc;                            // +0x19
    bool m_bPowerOfTwo;                     // +0x1a
    unsigned int m_ModMask;                 // +0x1c
};

template <class T, class C, class K>
CUtlHash<T, C, K>::CUtlHash(int bucketCount, int growCount, int initCount, C compareFunc, K keyFunc)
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

// guess: names. The 32-byte element and the two empty functors of the hash built at client.dll:0x2ce7.
struct Hash8e7b0Element_t {
    Hash8e7b0Element_t() : m_pReserved08(nullptr), m_pReserved10(nullptr) {}
    uint64_t m_nReserved00;
    void* m_pReserved08;
    void* m_pReserved10;
    uint64_t m_nReserved18;
};
struct Hash8e7b0Compare_t {};
struct Hash8e7b0Key_t {};
// client.dll:0x8e7b0
template CUtlHash<Hash8e7b0Element_t, Hash8e7b0Compare_t, Hash8e7b0Key_t>::CUtlHash(int, int, int, Hash8e7b0Compare_t, Hash8e7b0Key_t);
