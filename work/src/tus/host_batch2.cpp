// src: host.dll game-domain functions (batch 2).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- host.dll:0x1eb8e0 (400 B): composite dtor of 4 linked-list pairs + vector ----
template <typename T>
struct CUtlMemHost2 {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    uint32_t m_nGrowSize;       // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CUtlMemHost2() {
        Purge();
    }
};

struct CHostVecHeader2 {
    int32_t m_Size;               // +0x00
    int32_t m_Align04;            // +0x04
    CUtlMemHost2<uint64_t> m_Mem; // +0x08

    ~CHostVecHeader2() {
        m_Size = 0;
        m_Mem.Purge();
    }
};
static_assert(sizeof(CHostVecHeader2) == 0x18, "CHostVecHeader2 size");

void HostLinkedListRemoveAll_1ecfc0(void* pList); // src: host.dll:0x1ecfc0

struct CHostLinkedList2 {
    uint64_t m_ListState;         // +0x00
    CUtlMemHost2<uint64_t> m_Mem; // +0x08
    int32_t m_nFreeHead;          // +0x18
    int32_t m_nElementCount;      // +0x1c
    int32_t m_Head;               // +0x20
    int32_t m_Tail;               // +0x24
    uint64_t m_pElements;         // +0x28

    void RemoveAll() {
        HostLinkedListRemoveAll_1ecfc0(this);
        m_Head = -1;
        m_Mem.Purge();
        m_Tail = -1;
    }

    ~CHostLinkedList2() {
        RemoveAll();
    }
};
static_assert(sizeof(CHostLinkedList2) == 0x30, "CHostLinkedList2 size");

struct CHostListPair2 {
    CHostLinkedList2 m_First;  // +0x00
    CHostLinkedList2 m_Second; // +0x30
};
static_assert(sizeof(CHostListPair2) == 0x60, "CHostListPair2 size");

struct CHostCompositeListGroup2 {
    uint64_t m_Header00;       // +0x00
    CHostVecHeader2 m_Vec08;   // +0x08
    uint64_t m_Header20;       // +0x20
    CHostListPair2 m_Pairs[4]; // +0x28..+0x1a8

    ~CHostCompositeListGroup2();
};
static_assert(offsetof(CHostCompositeListGroup2, m_Pairs) == 0x28, "m_Pairs offset");
static_assert(sizeof(CHostCompositeListGroup2) == 0x1a8, "CHostCompositeListGroup2 size");

// src: guess - destructor for 4 linked-list pairs and leading vector (host.dll:0x1eb8e0)
CHostCompositeListGroup2::~CHostCompositeListGroup2() {}
