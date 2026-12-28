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
    void* Alloc();         // src: server.dll:0xbed560
    void Clear();          // src: server.dll:0xbeda80
    void Free(void* pMem); // src: server.dll:0xbee110
    int Count() const { return m_BlocksAllocated; }

private:
    void ClearBlobs(void* pBlobs, void* pFree); // src: server.dll:0xbee7b0; guess: name

    struct CMemPoolQueue { // guess: name; lock-free intrusive FIFO queue used for m_FreeBlocks and m_Blobs
        void* volatile m_ppTail; // volatile: atomic _InterlockedExchangePointer tail (server.dll:0xbeda80, 0xbee110)
        void* volatile m_pHead;  // volatile: atomic _InterlockedExchangePointer head (server.dll:0xbeda80, 0xbece00)

        CMemPoolQueue() {
            m_pHead = nullptr;
            m_ppTail = const_cast<void**>(&m_pHead);
        }

        // volatile: atomic head pointer exchanged with nullptr during lock-free detach (server.dll:0xbedb3c)
        void* DetachHead(void* volatile* ppHead) {
            void* pHead = _InterlockedExchangePointer(ppHead, nullptr);
            while (!pHead) {
                if (m_ppTail == const_cast<void**>(ppHead)) {
                    return nullptr;
                }
                pHead = _InterlockedExchangePointer(ppHead, nullptr);
            }
            return pHead;
        }

        // volatile: atomic head pointer and intrusive next links spun on during lock-free detach (server.dll:0xbedbac)
        void DetachTail(void* volatile* ppHead, void* pHead) {
            void** ppTail = reinterpret_cast<void**>(
                _InterlockedExchangePointer(&m_ppTail, const_cast<void**>(ppHead))
            );
            *ppTail = reinterpret_cast<void*>(static_cast<uintptr_t>(1));
            // volatile: spin-wait for concurrent Push to publish each intrusive next pointer (server.dll:0xbedbb7)
            void* volatile* pCur = reinterpret_cast<void* volatile*>(pHead);
            for (;;) {
                void* pNext = *pCur;
                if (!pNext) {
                    continue;
                }
                if (pNext == reinterpret_cast<void*>(static_cast<uintptr_t>(1))) {
                    break;
                }
                // volatile: advance to next intrusive node in lock-free queue (server.dll:0xbedbc5)
                pCur = reinterpret_cast<void* volatile*>(pNext);
            }
            *pCur = nullptr;
        }

        void* DetachAll() {
            void* pHead = DetachHead(&m_pHead);
            if (pHead) {
                DetachTail(&m_pHead, pHead);
            }
            return pHead;
        }
    };

    int m_BlockSize;       // +0x00
    int m_BlocksPerBlob;   // +0x04
    int m_GrowMode;        // +0x08
    CInterlockedIntT<int> m_BlocksAllocated; // +0x0c
    CInterlockedIntT<int> m_PeakAlloc;       // +0x10
    uint16_t m_nAlignment; // +0x14
    uint16_t m_nNumBlobs;  // +0x16 guess: name; incremented when allocating a new blob, zeroed in Ctor/Clear
    CMemPoolQueue m_FreeBlocks; // +0x18..+0x28 guess: name
    CMemPoolQueue m_Blobs;      // +0x28..+0x38 guess: name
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
