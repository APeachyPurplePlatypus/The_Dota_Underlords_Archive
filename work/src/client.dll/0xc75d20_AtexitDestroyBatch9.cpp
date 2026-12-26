// src: atexit destructors for global CUtlHashMap (5 x 300 B), CUtlLinkedList (2 x 206 B),
//      and CUtlVector+2xCUtlHashMapLarge (2 x 146 B) in client.dll (tier1 domain >= 0xa44650);
//      matched callees: client.dll:0xbc370 (?Resize@?$CVarBitVecBase@H@@QEAAXH_N@Z),
//      client.dll:0xc32910 (memset),
//      client.dll:0xb8940 (??1?$CUtlHashMapLarge@HUPendingTransfer_t@CDACPlayerItemSlots@@U?$CDefEquals@H@@U?$HashFunctor@H@@@@QEAA@XZ);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "../../include/source2/tier0_memalloc_iface.h"

template <typename T>
class CVarBitVecBase {
public:
    void Resize(int numBits, bool bClearAll = false);

    int32_t m_numBits;     // +0x00
    int32_t m_totalInts;   // +0x04
    uint32_t* m_pInts;     // +0x08
    uint32_t m_iBitString; // +0x10
    int32_t m_nAlign14;    // +0x14

    ~CVarBitVecBase() {
        if (m_totalInts > 1) {
            g_pMemAlloc->Free(m_pInts);
        }
        m_pInts = nullptr;
    }
};
static_assert(sizeof(CVarBitVecBase<int>) == 0x18, "CVarBitVecBase size");

struct CClientPurgedVectorRaw {
    int32_t m_Size;             // +0x00
    int32_t m_Align04;          // +0x04
    void* m_pMemory;            // +0x08
    int32_t m_nAllocationCount; // +0x10
    int32_t m_nGrowSize;        // +0x14

    void ReleaseMemory() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CClientPurgedVectorRaw() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};

struct CClientUtlMemoryRaw {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CClientUtlMemoryRaw() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

// ---- Family B: 300 B CUtlHashMap<K, V> atexit destructors (5 RVAs / 1,500 B) ----
struct CClientUtlHashMap {
    CClientPurgedVectorRaw m_vecBuckets; // +0x00..+0x18
    CVarBitVecBase<int> m_FreeList;      // +0x18..+0x30
    CClientUtlMemoryRaw m_memNodes;      // +0x30..+0x40
    int32_t m_iFirstFree;                // +0x40
    int32_t m_nElements;                 // +0x44
    int32_t m_nUsedElements;             // +0x48
    int32_t m_iFirstUncommitted;         // +0x4c
    int32_t m_iLastFree;                 // +0x50

    void RemoveAll() {
        m_iFirstFree = -1;
        m_nElements = 0;
        m_nUsedElements = 0;
        m_iFirstUncommitted = m_vecBuckets.m_Size;
        m_iLastFree = -1;
        m_FreeList.Resize(0, false);
        memset(m_vecBuckets.m_pMemory, 0xff, static_cast<size_t>(m_vecBuckets.m_Size) * sizeof(int32_t));
    }

    ~CClientUtlHashMap() {
        RemoveAll();
    }
};

// guess: global hash map names from their .data/.bss RVAs
extern CClientUtlHashMap g_UtlHashMap_1155470;
extern CClientUtlHashMap g_UtlHashMap_11994c0;
extern CClientUtlHashMap g_UtlHashMap_112dcd0;
extern CClientUtlHashMap g_UtlHashMap_112dd30;
extern CClientUtlHashMap g_UtlHashMap_112dd90;

// client.dll:0xc75d20 (300 B)
void __cdecl AtexitDestroyUtlHashMap_1155470() { g_UtlHashMap_1155470.~CClientUtlHashMap(); }
// client.dll:0xc77220 (300 B)
void __cdecl AtexitDestroyUtlHashMap_11994c0() { g_UtlHashMap_11994c0.~CClientUtlHashMap(); }
// client.dll:0xc87a20 (300 B)
void __cdecl AtexitDestroyUtlHashMap_112dcd0() { g_UtlHashMap_112dcd0.~CClientUtlHashMap(); }
// client.dll:0xc87b50 (300 B)
void __cdecl AtexitDestroyUtlHashMap_112dd30() { g_UtlHashMap_112dd30.~CClientUtlHashMap(); }
// client.dll:0xc87c90 (300 B)
void __cdecl AtexitDestroyUtlHashMap_112dd90() { g_UtlHashMap_112dd90.~CClientUtlHashMap(); }

// ---- Family C: 206 B CUtlLinkedList<T, uint16_t> atexit destructors (2 RVAs / 412 B) ----
struct CClientLinkedListNode32 {
    uint64_t m_Element[3]; // +0x00..+0x18
    uint16_t m_Previous;   // +0x18
    uint16_t m_Next;       // +0x1a
};
static_assert(sizeof(CClientLinkedListNode32) == 0x20, "CClientLinkedListNode32 size");

struct CClientUtlLinkedList32 {
    CClientLinkedListNode32* m_pMemory; // +0x00
    int32_t m_nAllocationCount;         // +0x08
    int32_t m_nGrowSize;                // +0x0c
    uint16_t m_Head;                    // +0x10
    uint16_t m_Tail;                    // +0x12
    uint16_t m_FirstFree;               // +0x14
    uint16_t m_ElementCount;            // +0x16
    uint16_t m_NumAlloc;                // +0x18
    uint16_t m_LastAlloc;               // +0x1a

    void RemoveAll() {
        if (m_LastAlloc == 0xffff) {
            return;
        }
        uint16_t i = m_Head;
        uint16_t next;
        while (i != 0xffff) {
            next = m_pMemory[i].m_Next;
            CClientLinkedListNode32& internalElem = m_pMemory[i];
            internalElem.m_Previous = i;
            internalElem.m_Next = next == 0xffff ? m_FirstFree : next;
            i = next;
        }
        if (m_Head != 0xffff) {
            m_FirstFree = m_Head;
        }
        m_Head = 0xffff;
        m_Tail = 0xffff;
        m_ElementCount = 0;
    }

    ~CClientUtlLinkedList32() {
        RemoveAll();
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CClientLinkedListNode6 {
    uint16_t m_Element;   // +0x00
    uint16_t m_Previous;  // +0x02
    uint16_t m_Next;      // +0x04
};
static_assert(sizeof(CClientLinkedListNode6) == 0x06, "CClientLinkedListNode6 size");

struct CClientUtlLinkedList6 {
    CClientLinkedListNode6* m_pMemory; // +0x00
    int32_t m_nAllocationCount;        // +0x08
    int32_t m_nGrowSize;               // +0x0c
    uint16_t m_Head;                   // +0x10
    uint16_t m_Tail;                   // +0x12
    uint16_t m_FirstFree;              // +0x14
    uint16_t m_ElementCount;           // +0x16
    uint32_t m_nAlign18;               // +0x18
    int32_t m_LastAlloc;               // +0x1c

    void RemoveAll() {
        if (m_LastAlloc == -1) {
            return;
        }
        int i = m_Head;
        int next;
        while (i != 0xffff) {
            next = m_pMemory[i].m_Next;
            CClientLinkedListNode6& internalElem = m_pMemory[i];
            internalElem.m_Previous = static_cast<uint16_t>(i);
            if (next == 0xffff) {
                internalElem.m_Next = m_FirstFree;
            } else {
                internalElem.m_Next = static_cast<uint16_t>(next);
            }
            i = next;
        }
        if (m_Head != 0xffff) {
            m_FirstFree = m_Head;
        }
        m_Head = 0xffff;
        m_Tail = 0xffff;
        m_ElementCount = 0;
    }

    ~CClientUtlLinkedList6() {
        RemoveAll();
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

// guess: global linked list names from their .data/.bss RVAs
extern CClientUtlLinkedList32 g_UtlLinkedList32_10b9c70;
extern CClientUtlLinkedList6 g_UtlLinkedList6_104e548;

// client.dll:0xc7dba0 (206 B)
void __cdecl AtexitDestroyUtlLinkedList_10b9c70() { g_UtlLinkedList32_10b9c70.~CClientUtlLinkedList32(); }
// client.dll:0xc87450 (206 B)
void __cdecl AtexitDestroyUtlLinkedList_104e548() { g_UtlLinkedList6_104e548.~CClientUtlLinkedList6(); }

// ---- Family D: 146 B CUtlVector + 2x CUtlHashMapLarge atexit destructors (2 RVAs / 292 B) ----
void DestroyUtlHashMapLarge_b8940(void* pMap); // src: client.dll:0xb8940
void DestroyUtlHashMap_2d3860(void* pMap);     // src: client.dll:0x2d3860

struct CClientHashMapLarge58 {
    uint64_t m_aFields[11]; // 0x58 bytes
    ~CClientHashMapLarge58() { DestroyUtlHashMapLarge_b8940(this); }
};

struct CClientHashMapPair58 {
    CClientHashMapLarge58 m_mapFirst;  // +0x00..+0x58
    CClientHashMapLarge58 m_mapSecond; // +0x58..+0xb0
    CClientPurgedVectorRaw m_vecItems; // +0xb0..+0xc8
};

struct CClientHashMap30 {
    uint64_t m_aFields[6]; // 0x30 bytes
    ~CClientHashMap30() { DestroyUtlHashMap_2d3860(this); }
};

struct CClientHashMapPair30 {
    CClientHashMap30 m_mapFirst;       // +0x00..+0x30
    CClientHashMap30 m_mapSecond;      // +0x30..+0x60
    CClientPurgedVectorRaw m_vecItems; // +0x60..+0x78
};

// guess: global map-pair names from their .data/.bss RVAs
extern CClientHashMapPair58 g_HashMapPair_115bf10;
extern CClientHashMapPair30 g_HashMapPair_10abda0;

// client.dll:0xc77350 (146 B)
void __cdecl AtexitDestroyHashMapPair_115bf10() { g_HashMapPair_115bf10.~CClientHashMapPair58(); }
// client.dll:0xc73d20 (146 B)
void __cdecl AtexitDestroyHashMapPair_10abda0() { g_HashMapPair_10abda0.~CClientHashMapPair30(); }
