// src: guess - destructor clearing bucket free-list, intrusive link array, heap buffer, and two CUtlMemory buffers
// client.dll:0x883910 (377 B, build 552) - guess: IndexedFreeListDtor::~IndexedFreeListDtor

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

template <class T>
struct FlUtlMemory {
    enum { EXTERNAL_FLAGS = 0xC0000000u };

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~FlUtlMemory() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    T& operator[](int i) { return m_pMemory[i]; }
};

struct FlBucket24 {
    uint64_t m_nField00;
    uint64_t m_nField08;
    uint16_t m_nSelf;    // +0x10
    uint16_t m_nNext;    // +0x12
    uint32_t m_nField14; // +0x14
};
static_assert(sizeof(FlBucket24) == 0x18, "FlBucket24");

struct FlLink10 {
    uint16_t m_Prev;     // +0x00
    uint16_t m_Next;     // +0x02
    uint16_t m_Used;     // +0x04
    uint16_t m_ListPrev; // +0x06
    uint16_t m_ListNext; // +0x08
};
static_assert(sizeof(FlLink10) == 0x0a, "FlLink10");

struct FlLinkedList {
    FlUtlMemory<FlLink10> m_Memory; // +0x00
    uint16_t m_Head;                // +0x10
    uint16_t m_Tail;                // +0x12
    uint16_t m_FirstFree;           // +0x14
    uint16_t m_ElementCount;        // +0x16
    uint16_t m_NumAlloced;          // +0x18
    uint16_t m_LastAlloc;           // +0x1a

    void RemoveAll() {
        if (m_LastAlloc == 0xFFFF)
            return;
        uint16_t i = m_Head;
        uint16_t next;
        while (i != 0xFFFF) {
            next = m_Memory[i].m_ListNext;
            FlLink10& elem = m_Memory[i];
            elem.m_ListPrev = i;
            elem.m_ListNext = (next == 0xFFFF) ? m_FirstFree : next;
            i = next;
        }
        if (m_Head != 0xFFFF) {
            m_FirstFree = m_Head;
        }
        m_Head = 0xFFFF;
        m_Tail = 0xFFFF;
        m_ElementCount = 0;
    }

    ~FlLinkedList() {
        RemoveAll();
    }
};

struct FlBucketPool {
    FlUtlMemory<FlBucket24> m_Buckets; // +0x00
    FlLinkedList m_Links;              // +0x10
    uint64_t m_nField30;               // +0x30
    void* m_pHeapBuf;                  // +0x38
    uint16_t m_nBucketCount;           // +0x40
    uint16_t m_nActiveCount;           // +0x42
    uint32_t m_nBucketCap;             // +0x44

    void ClearBuckets() {
        if (m_nBucketCap != 0) {
            uint16_t prev = 0xFFFF;
            int i = static_cast<int>(m_nBucketCap) - 1;
            while (i >= 0) {
                uint16_t idx = static_cast<uint16_t>(i--);
                m_Buckets[idx].m_nNext = prev;
                prev = idx;
                m_Buckets[idx].m_nSelf = idx;
            }
            m_nBucketCount = 0;
            for (uint16_t cur = m_Links.m_Head; cur != 0xFFFF; cur = m_Links.m_Memory[cur].m_ListNext) {
                m_Links.m_Memory[cur].m_Prev = 0xFFFF;
                m_Links.m_Memory[cur].m_Next = 0xFFFF;
                m_Links.m_Memory[cur].m_Used = 0;
            }
            m_nActiveCount = 0;
        }
    }

    ~FlBucketPool();
};
static_assert(offsetof(FlBucketPool, m_Links) == 0x10, "m_Links");
static_assert(offsetof(FlBucketPool, m_Links.m_LastAlloc) == 0x2a, "m_LastAlloc");
static_assert(offsetof(FlBucketPool, m_pHeapBuf) == 0x38, "m_pHeapBuf");
static_assert(offsetof(FlBucketPool, m_nBucketCap) == 0x44, "m_nBucketCap");

FlBucketPool::~FlBucketPool() {
    ClearBuckets();
    if (m_pHeapBuf) {
        g_pMemAlloc->Free(m_pHeapBuf);
    }
}
