#pragma once
// src: public Source SDK 2013 public/tier1/utltshash.h (CUtlTSHash) and mempool.h (CUtlMemoryPoolBase); layouts from
//      server.dll:0xb1c790 (constructor), 0xb2c8c0 (Purge), 0xb1d4d0 (destructor) and 0xbece00 (pool constructor)

#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_threadtools.h"

class CUtlMemoryPoolBase {
public:
    enum MemoryPoolGrowType_t { // public Source 2 SDK mempool.h; guess: the value 2
        UTLMEMORYPOOL_GROW_NONE = 0,
        UTLMEMORYPOOL_GROW_FAST,
        UTLMEMORYPOOL_GROW_SLOW,
        UTLMEMORYPOOL_GROW_RBTREE,
    };

    // guess: parameter names after the public Source 2 SDK. src: server.dll:0xbece00
    CUtlMemoryPoolBase(int nBlockSize, int nBlocksPerBlob, int nAlignment, int nGrowMode, const char* pszAllocOwner);
    ~CUtlMemoryPoolBase(); // src: server.dll:0xbed120
    void Clear();          // src: server.dll:0xbeda80
    int Count() const { return m_BlocksAllocated; }

private:
    int m_BlockSize;       // +0x00
    int m_BlocksPerBlob;   // +0x04
    int m_GrowMode;        // +0x08
    CInterlockedIntT<int> m_BlocksAllocated; // +0x0c
    CInterlockedIntT<int> m_PeakAlloc;       // +0x10
    uint16_t m_nAlignment; // +0x14
    void** m_ppFreeTail;   // +0x18 guess: name; starts as &m_pFreeHead
    void* m_pFreeHead;     // +0x20 guess: name
    void** m_ppBlobTail;   // +0x28 guess: name; starts as &m_pBlobHead
    void* m_pBlobHead;     // +0x30 guess: name
};
static_assert(sizeof(CUtlMemoryPoolBase) == 0x38, "CUtlMemoryPoolBase size");

template <class T, int BUCKET_COUNT, class KEYTYPE = uint64_t>
class CUtlTSHash {
public:
    explicit CUtlTSHash(int nAllocationCount)
        : m_EntryMemory(sizeof(HashFixedData_t), nAllocationCount, alignof(HashFixedData_t),
                        CUtlMemoryPoolBase::UTLMEMORYPOOL_GROW_SLOW, nullptr) {
        m_ContentionCheck = 0;
        m_bNeedsCommit = false;
        for (int i = 0; i < BUCKET_COUNT; i++) {
            HashBucket_t& bucket = m_aBuckets[i];
            bucket.m_pFirst = nullptr;
            bucket.m_pFirstUncommitted = nullptr;
        }
    }
    ~CUtlTSHash() { Purge(); }

    void Purge();

private:
    struct HashFixedData_t {
        KEYTYPE m_uiKey;
        HashFixedData_t* m_pNext;
        T m_Data;
    };
    struct HashBucket_t {
        HashFixedData_t* m_pFirst;
        HashFixedData_t* m_pFirstUncommitted;
    };

    CUtlMemoryPoolBase m_EntryMemory;
    HashBucket_t m_aBuckets[BUCKET_COUNT];
    bool m_bNeedsCommit;
    CInterlockedIntT<int> m_ContentionCheck;
};

template <class T, int BUCKET_COUNT, class KEYTYPE>
void CUtlTSHash<T, BUCKET_COUNT, KEYTYPE>::Purge() {
    m_bNeedsCommit = false;
    if (m_EntryMemory.Count() == 0) {
        return;
    }
    for (int i = 0; i < BUCKET_COUNT; i++) {
        HashBucket_t& bucket = m_aBuckets[i];
        bucket.m_pFirst = nullptr;
        bucket.m_pFirstUncommitted = nullptr;
    }
    m_EntryMemory.Clear();
}
