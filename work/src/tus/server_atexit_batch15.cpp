// src: atexit destructors (batch 15) in server.dll (tier1 domain >= 0xc30000);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

extern void __cdecl operator_delete_sized(void* p, size_t size);

// ---- Shared raw tier1 container helpers ----
struct CServerUtlMemoryRaw15 {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    uint32_t m_nGrowSize;       // +0x0c

    void SetExternalBuffer(void* pMemory, int32_t numElements) {
        m_pMemory = pMemory;
        m_nAllocationCount = numElements;
        m_nGrowSize = 0x40000000u;
    }

    void Purge() {
        if ((m_nGrowSize & 0xc0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CServerUtlMemoryRaw15() {
        Purge();
    }
};
static_assert(sizeof(CServerUtlMemoryRaw15) == 0x10, "CServerUtlMemoryRaw15 size");

// ---- 1. server.dll:0xc4a2e0 (CHAININFO 21+115 B) ----
// src: guess - global pointer to CUtlVector atexit destructor
struct CServerPurgedVector20_15 {
    int32_t m_Size;                 // +0x00
    int32_t m_Align04;              // +0x04
    CServerUtlMemoryRaw15 m_Memory; // +0x08
    uint64_t m_Field18;             // +0x18

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CServerPurgedVector20_15() {
        Purge();
    }
};
static_assert(sizeof(CServerPurgedVector20_15) == 0x20, "CServerPurgedVector20_15 size");

struct CServerVecPtrOwner15 {
    CServerPurgedVector20_15* m_pVec;
    ~CServerVecPtrOwner15() {
        CServerPurgedVector20_15* p = m_pVec;
        if (p) {
            p->~CServerPurgedVector20_15();
            operator_delete_sized(p, 0x20);
            m_pVec = nullptr;
        }
    }
};
CServerVecPtrOwner15 g_ServerVecPtrOwner_125a168;

// ---- 2. server.dll:0xc3fee0 (CHAININFO 27+59+110 B) ----
// src: guess - global CUtlVector<Elem64 with CUtlString> atexit destructor
void ServerStringPurge_bdd1b0(void* pStr); // src: server.dll:0xbdd1b0

struct CServerUtlStringRaw15 {
    char* m_pString;
    ~CServerUtlStringRaw15() {
        if (m_pString) {
            ServerStringPurge_bdd1b0(this);
        }
    }
};

struct CServerElem64Str15 {
    CServerUtlStringRaw15 m_Name; // +0x00
    uint64_t m_Field08;           // +0x08
    uint64_t m_Field10;           // +0x10
    uint64_t m_Field18;           // +0x18
    uint64_t m_Field20;           // +0x20
    uint64_t m_Field28;           // +0x28
    uint64_t m_Field30;           // +0x30
    uint64_t m_Field38;           // +0x38
};
static_assert(sizeof(CServerElem64Str15) == 0x40, "CServerElem64Str15 size");

struct CServerVecElem64Str15 {
    int32_t m_Size;                 // +0x00
    int32_t m_Align04;              // +0x04
    CServerUtlMemoryRaw15 m_Memory; // +0x08

    void DestructElements() {
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            CServerElem64Str15* pBase = static_cast<CServerElem64Str15*>(m_Memory.m_pMemory);
            pBase[i].~CServerElem64Str15();
        }
    }

    ~CServerVecElem64Str15() {
        DestructElements();
        m_Size = 0;
        m_Memory.Purge();
    }
};
CServerVecElem64Str15 g_ServerVecElem64Str_11f6d60;

// ---- 3. server.dll:0xc3c440 (CHAININFO 18+120+47 B) ----
// src: guess - global CUtlVectorFixed<T, 8> atexit destructor
template <typename T, int32_t N>
struct CServerUtlVectorFixed15 {
    int32_t m_Size;                 // +0x00
    int32_t m_Align04;              // +0x04
    CServerUtlMemoryRaw15 m_Memory; // +0x08
    T m_InlineData[N];              // +0x18

    void ResetToInline() {
        m_Size = 0;
        if (m_Memory.m_pMemory != m_InlineData) {
            if (m_Memory.m_pMemory && (m_Memory.m_nGrowSize & 0xc0000000) == 0) {
                g_pMemAlloc->Free(m_Memory.m_pMemory);
            }
            uint32_t nGrow = m_Memory.m_nGrowSize & 0x3FFFFFFFu;
            m_Memory.SetExternalBuffer(m_InlineData, N);
            m_Memory.m_nGrowSize = nGrow | 0x80000000u;
        }
    }

    ~CServerUtlVectorFixed15() {
        if (m_Memory.m_nAllocationCount >= 0) {
            ResetToInline();
        } else {
            m_Size = 0;
        }
    }
};

CServerUtlVectorFixed15<uint32_t, 8> g_ServerVecFixed8_11effb0;

// ---- 4. server.dll:0xc47180 (CHAININFO 18+120+47 B) ----
// src: guess - global CUtlVectorFixed<T, 10> atexit destructor
CServerUtlVectorFixed15<uint32_t, 10> g_ServerVecFixed10_1309408;
