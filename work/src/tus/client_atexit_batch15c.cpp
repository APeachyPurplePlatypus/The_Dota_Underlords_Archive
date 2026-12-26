// src: chained atexit destructors (batch 15c) in client.dll (tier1 domain >= 0xc60000);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

struct CClientUtlMemoryRaw15c {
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

    ~CClientUtlMemoryRaw15c() {
        Purge();
    }
};
static_assert(sizeof(CClientUtlMemoryRaw15c) == 0x10, "CClientUtlMemoryRaw15c size");

// ---- 1. client.dll:0xc860b0 (CHAININFO 17+45+117 B) ----
// src: guess - global CUtlVector<Elem96> atexit destructor
void ClientDestroyElem96_9347b0(void* pElem); // src: client.dll:0x9347b0

struct CClientElem96_15c {
    uint64_t m_Field00; // +0x00
    uint64_t m_Field08; // +0x08
    uint64_t m_Field10; // +0x10
    uint64_t m_Field18; // +0x18
    uint64_t m_Field20; // +0x20
    uint64_t m_Field28; // +0x28
    uint64_t m_Field30; // +0x30
    uint64_t m_Field38; // +0x38
    uint64_t m_Field40; // +0x40
    uint64_t m_Field48; // +0x48
    uint64_t m_Field50; // +0x50
    uint64_t m_Field58; // +0x58

    ~CClientElem96_15c() {
        ClientDestroyElem96_9347b0(this);
    }
};
static_assert(sizeof(CClientElem96_15c) == 0x60, "CClientElem96_15c size");

struct CClientVecElem96_15c {
    int32_t m_Size;                  // +0x00
    int32_t m_Align04;               // +0x04
    CClientUtlMemoryRaw15c m_Memory; // +0x08

    void DestructElements() {
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            CClientElem96_15c* pBase = static_cast<CClientElem96_15c*>(m_Memory.m_pMemory);
            pBase[i].~CClientElem96_15c();
        }
    }

    ~CClientVecElem96_15c() {
        DestructElements();
        m_Size = 0;
        m_Memory.Purge();
    }
};

CClientVecElem96_15c g_ClientVecElem96_1180af8;

// ---- 2. client.dll:0xc82dc0 (CHAININFO 20+51+97 B) ----
// src: guess - global CUtlHash/pool-backed container atexit destructor
void ClientPoolFree_c07900(void* pPool, void* pElem); // src: client.dll:0xc07900
void ClientCleanup_6b0b70(void* pObj);                // src: client.dll:0x6b0b70
void ClientCleanup_126d30(void* pObj);                // src: client.dll:0x126d30

extern uint8_t g_ClientPool_115f8b8[];

struct CClientPoolEntry32_15c {
    uint64_t m_Field00; // +0x00
    uint64_t m_Field08; // +0x08
    uint64_t m_Field10; // +0x10
    void* m_pPoolNode;  // +0x18

    ~CClientPoolEntry32_15c() {
        ClientPoolFree_c07900(g_ClientPool_115f8b8, m_pPoolNode);
    }
};
static_assert(sizeof(CClientPoolEntry32_15c) == 0x20, "CClientPoolEntry32_15c size");

struct CClientPoolVecContainer15c {
    uint64_t m_Header00;             // +0x00
    CClientUtlMemoryRaw15c m_Memory; // +0x08
    uint32_t m_Flags18;              // +0x18
    int32_t m_Size;                  // +0x1c

    ~CClientPoolVecContainer15c() {
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            CClientPoolEntry32_15c* pBase = static_cast<CClientPoolEntry32_15c*>(m_Memory.m_pMemory);
            pBase[i].~CClientPoolEntry32_15c();
        }
        ClientCleanup_6b0b70(this);
        ClientCleanup_6b0b70(this);
        ClientCleanup_126d30(this);
    }
};

CClientPoolVecContainer15c g_ClientPoolVec_10c7f90;
