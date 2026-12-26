// src: atexit destructors (batch 14) in server.dll (tier1 domain >= 0xb0fe80);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

extern void __cdecl operator_delete_sized(void* p, size_t size);

// ---- Shared raw tier1 container helpers ----
struct CServerUtlMemoryRaw14 {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CServerUtlMemoryRaw14() {
        Purge();
    }
};
static_assert(sizeof(CServerUtlMemoryRaw14) == 0x10, "CServerUtlMemoryRaw14 size");

struct CServerPurgedVectorFlat14 {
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

    ~CServerPurgedVectorFlat14() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CServerPurgedVectorFlat14) == 0x18, "CServerPurgedVectorFlat14 size");

// ---- External server helpers ----
void ServerCleanup_1f5640(void* pObj); // src: server.dll:0x1f5640
void ServerCleanup_1f5840(void* pObj); // src: server.dll:0x1f5840
void ServerCleanup_1f59a0(void* pObj); // src: server.dll:0x1f59a0
void ServerCleanup_1f9ec0(void* pObj); // src: server.dll:0x1f9ec0
void ServerCleanup_b5c5f0(void* pObj); // src: server.dll:0xb5c5f0

// ---- 1. server.dll:0xc39f50 (278 B, twin client.dll:0xc76210) ----
struct CServerSubObj30_14 {
    void* m_pOwner;                 // +0x00
    CServerUtlMemoryRaw14 m_Memory; // +0x08
    uint64_t m_Field18;             // +0x18
    uint64_t m_Field20;             // +0x20
    uint64_t m_Field28;             // +0x28

    ~CServerSubObj30_14() {
        ServerCleanup_1f9ec0(this);
    }
};
static_assert(sizeof(CServerSubObj30_14) == 0x30, "CServerSubObj30_14 size");

struct CServerSubTail18_14 {
    uint64_t m_Field00;
    uint64_t m_Field08;
    uint64_t m_Field10;
};
static_assert(sizeof(CServerSubTail18_14) == 0x18, "CServerSubTail18_14 size");

struct CServerComposite_12c8fe8 {
    CServerPurgedVectorFlat14 m_Vec; // +0x00
    CServerSubObj30_14 m_Sub0;       // +0x18
    CServerSubObj30_14 m_Sub1;       // +0x48
    CServerSubTail18_14 m_Sub2;      // +0x78

    ~CServerComposite_12c8fe8() {
        ServerCleanup_1f5640(&m_Sub0);
        ServerCleanup_1f5840(&m_Sub2);
    }
};
static_assert(offsetof(CServerComposite_12c8fe8, m_Sub0) == 0x18, "m_Sub0");
static_assert(offsetof(CServerComposite_12c8fe8, m_Sub1) == 0x48, "m_Sub1");
static_assert(offsetof(CServerComposite_12c8fe8, m_Sub2) == 0x78, "m_Sub2");

extern CServerComposite_12c8fe8 g_ServerComposite_12c8fe8;

// src: guess - atexit destructor for composite global object (server.dll:0xc39f50, twin client.dll:0xc76210)
void __cdecl AteExit_Composite_12c8fe8() {
    g_ServerComposite_12c8fe8.~CServerComposite_12c8fe8();
}

// ---- 2. server.dll:0xc3a240 (124 B, twin client.dll:0xc773f0) ----
struct CServerOwnedEntry16_14 {
    uint64_t m_Field00; // +0x00
    uint64_t m_Field08; // +0x08

    ~CServerOwnedEntry16_14() {
        ServerCleanup_b5c5f0(this);
    }
};
static_assert(sizeof(CServerOwnedEntry16_14) == 0x10, "CServerOwnedEntry16_14 size");

struct CServerHolder_12c9120 {
    CServerOwnedEntry16_14* m_pEntry; // +0x00
    uint64_t m_nReserved08;           // +0x08
    CServerSubObj30_14 m_Sub;         // +0x10

    ~CServerHolder_12c9120() {
        ServerCleanup_1f59a0(&m_Sub);
        CServerOwnedEntry16_14* pEntry = m_pEntry;
        if (pEntry) {
            pEntry->~CServerOwnedEntry16_14();
            operator_delete_sized(pEntry, sizeof(CServerOwnedEntry16_14));
        }
    }
};
static_assert(offsetof(CServerHolder_12c9120, m_Sub) == 0x10, "m_Sub");

extern CServerHolder_12c9120 g_ServerHolder_12c9120;

// src: guess - atexit destructor for pointer-owning holder global (server.dll:0xc3a240, twin client.dll:0xc773f0)
void __cdecl AteExit_Holder_12c9120() {
    g_ServerHolder_12c9120.~CServerHolder_12c9120();
}
