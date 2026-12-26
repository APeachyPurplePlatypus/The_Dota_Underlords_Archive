// src: chained atexit destructors (batch 15b) in client.dll (tier1 domain >= 0xc60000);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

void ClientStringPurge_af4d00(void* pStr); // src: client.dll:0xaf4d00 (CUtlString::Purge)

struct CClientUtlMemoryRaw15b {
    void* m_pMemory;            // +0x00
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

    ~CClientUtlMemoryRaw15b() {
        Purge();
    }
};
static_assert(sizeof(CClientUtlMemoryRaw15b) == 0x10, "CClientUtlMemoryRaw15b size");

struct CClientUtlStringRaw15b {
    char* m_pString;
    ~CClientUtlStringRaw15b() {
        if (m_pString) {
            ClientStringPurge_af4d00(this);
        }
    }
};

// ---- 1 & 2. client.dll:0xc71220, 0xc712f0 (CHAININFO 27+61+110 B each) ----
// src: guess - global CUtlVector<Elem16 with CUtlString at +0x08> atexit destructor
struct CClientElem16Str15b {
    uint64_t m_Key;               // +0x00
    CClientUtlStringRaw15b m_Str; // +0x08
};
static_assert(sizeof(CClientElem16Str15b) == 0x10, "CClientElem16Str15b size");

// ---- 3. client.dll:0xc78e40 (CHAININFO 27+59+110 B) ----
// src: guess - global CUtlVector<Elem64 with CUtlString at +0x00> atexit destructor
struct CClientElem64Str15b {
    CClientUtlStringRaw15b m_Str; // +0x00
    uint64_t m_Field08;           // +0x08
    uint64_t m_Field10;           // +0x10
    uint64_t m_Field18;           // +0x18
    uint64_t m_Field20;           // +0x20
    uint64_t m_Field28;           // +0x28
    uint64_t m_Field30;           // +0x30
    uint64_t m_Field38;           // +0x38
};
static_assert(sizeof(CClientElem64Str15b) == 0x40, "CClientElem64Str15b size");

template <typename T>
struct CClientVecDestructRaw15b {
    int32_t m_Size;                  // +0x00
    int32_t m_Align04;               // +0x04
    CClientUtlMemoryRaw15b m_Memory; // +0x08

    void DestructElements() {
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            T* pBase = static_cast<T*>(m_Memory.m_pMemory);
            pBase[i].~T();
        }
    }

    ~CClientVecDestructRaw15b() {
        DestructElements();
        m_Size = 0;
        m_Memory.Purge();
    }
};

CClientVecDestructRaw15b<CClientElem16Str15b> g_ClientVecElem16Str_11452f8;
CClientVecDestructRaw15b<CClientElem16Str15b> g_ClientVecElem16Str_1145398;
CClientVecDestructRaw15b<CClientElem64Str15b> g_ClientVecElem64Str_10b3260;
