// src: atexit destructors for global CUtlHashMap (4 x 300 B), CUtlLinkedList (2 x 206 B),
//      and CUtlVector+2xCUtlHashMapLarge (2 x 146 B) in server.dll (tier1 domain >= 0xb0fe80);
//      matched callees: server.dll:0xc6910 (?Resize@?$CVarBitVecBase@H@@QEAAXH_N@Z),
//      server.dll:0xc05190 (memset),
//      server.dll:0x1dd410 (??1?$CUtlHashMapLarge@HUPendingTransfer_t@CDACPlayerItemSlots@@U?$CDefEquals@H@@U?$HashFunctor@H@@@@QEAA@XZ);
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

    int32_t m_numBits;   // +0x00
    int32_t m_totalInts; // +0x04
    uint32_t* m_pInts;   // +0x08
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

struct CServerPurgedVectorRaw {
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

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CServerPurgedVectorRaw() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};

struct CServerUtlMemoryRaw {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CServerUtlMemoryRaw() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

// ---- Family B: 300 B CUtlHashMap<K, V> atexit destructors (4 RVAs / 1,200 B) ----
struct CServerUtlHashMap {
    CServerPurgedVectorRaw m_vecBuckets; // +0x00..+0x18
    CVarBitVecBase<int> m_FreeList;      // +0x18..+0x30
    CServerUtlMemoryRaw m_memNodes;      // +0x30..+0x40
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

    ~CServerUtlHashMap() {
        RemoveAll();
    }
};

// guess: global hash map names from their .data/.bss RVAs
extern CServerUtlHashMap g_UtlHashMap_12c90a0;
extern CServerUtlHashMap g_UtlHashMap_125b700;
extern CServerUtlHashMap g_UtlHashMap_125b760;
extern CServerUtlHashMap g_UtlHashMap_125b7c0;

// server.dll:0xc3a070 (300 B)
void __cdecl AtexitDestroyUtlHashMap_12c90a0() { g_UtlHashMap_12c90a0.~CServerUtlHashMap(); }
// server.dll:0xc4a8d0 (300 B)
void __cdecl AtexitDestroyUtlHashMap_125b700() { g_UtlHashMap_125b700.~CServerUtlHashMap(); }
// server.dll:0xc4aa00 (300 B)
void __cdecl AtexitDestroyUtlHashMap_125b760() { g_UtlHashMap_125b760.~CServerUtlHashMap(); }
// server.dll:0xc4ab40 (300 B)
void __cdecl AtexitDestroyUtlHashMap_125b7c0() { g_UtlHashMap_125b7c0.~CServerUtlHashMap(); }

// ---- Family C: 206 B CUtlLinkedList<T, uint16_t> atexit destructors (2 RVAs / 412 B) ----
struct CServerLinkedListNode16 {
    uint64_t m_Element;   // +0x00
    uint16_t m_Previous;  // +0x08
    uint16_t m_Next;      // +0x0a
};
static_assert(sizeof(CServerLinkedListNode16) == 0x10, "CServerLinkedListNode16 size");

struct CServerUtlLinkedList16 {
    CServerLinkedListNode16* m_pMemory; // +0x00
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
            CServerLinkedListNode16& internalElem = m_pMemory[i];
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

    ~CServerUtlLinkedList16() {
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

struct CServerLinkedListNode6 {
    uint16_t m_Element;   // +0x00
    uint16_t m_Previous;  // +0x02
    uint16_t m_Next;      // +0x04
};
static_assert(sizeof(CServerLinkedListNode6) == 0x06, "CServerLinkedListNode6 size");

struct CServerUtlLinkedList6 {
    CServerLinkedListNode6* m_pMemory; // +0x00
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
            CServerLinkedListNode6& internalElem = m_pMemory[i];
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

    ~CServerUtlLinkedList6() {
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
extern CServerUtlLinkedList16 g_UtlLinkedList16_11f88c0;
extern CServerUtlLinkedList6 g_UtlLinkedList6_11364a0;

// server.dll:0xc42da0 (206 B)
void __cdecl AtexitDestroyUtlLinkedList_11f88c0() { g_UtlLinkedList16_11f88c0.~CServerUtlLinkedList16(); }
// server.dll:0xc4a380 (206 B)
void __cdecl AtexitDestroyUtlLinkedList_11364a0() { g_UtlLinkedList6_11364a0.~CServerUtlLinkedList6(); }

// ---- Family D: 146 B CUtlVector + 2x CUtlHashMapLarge atexit destructors (2 RVAs / 292 B) ----
void DestroyUtlHashMapLarge_1dd410(void* pMap); // src: server.dll:0x1dd410
void DestroyUtlHashMap_1f2750(void* pMap);      // src: server.dll:0x1f2750

struct CServerHashMapLarge58 {
    uint64_t m_aFields[11]; // 0x58 bytes
    ~CServerHashMapLarge58() { DestroyUtlHashMapLarge_1dd410(this); }
};

struct CServerHashMapPair58 {
    CServerHashMapLarge58 m_mapFirst;  // +0x00..+0x58
    CServerHashMapLarge58 m_mapSecond; // +0x58..+0xb0
    CServerPurgedVectorRaw m_vecItems; // +0xb0..+0xc8
};

struct CServerHashMap30 {
    uint64_t m_aFields[6]; // 0x30 bytes
    ~CServerHashMap30() { DestroyUtlHashMap_1f2750(this); }
};

struct CServerHashMapPair30 {
    CServerHashMap30 m_mapFirst;       // +0x00..+0x30
    CServerHashMap30 m_mapSecond;      // +0x30..+0x60
    CServerPurgedVectorRaw m_vecItems; // +0x60..+0x78
};

// guess: global map-pair names from their .data/.bss RVAs
extern CServerHashMapPair58 g_HashMapPair_1270110;
extern CServerHashMapPair30 g_HashMapPair_11f4300;

// server.dll:0xc3a1a0 (146 B)
void __cdecl AtexitDestroyHashMapPair_1270110() { g_HashMapPair_1270110.~CServerHashMapPair58(); }
// server.dll:0xc3df90 (146 B)
void __cdecl AtexitDestroyHashMapPair_11f4300() { g_HashMapPair_11f4300.~CServerHashMapPair30(); }
