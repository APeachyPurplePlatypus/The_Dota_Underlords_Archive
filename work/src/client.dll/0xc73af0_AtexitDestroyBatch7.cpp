// src: atexit destructors for global CStrongHandle<T> (21 RVAs / 2,688 B) and paired CUtlVector globals
//      (2 RVAs / 466 B) in client.dll (tier1 domain >= 0xa44650);
//      reuses work/include/source2/resource_strong_handle.h and tier0_memalloc_iface.h read-only.
//      Note: CStrongHandle<T> globals are spaced at 0x90 inside static .data entries (no direct .text refs
//      to the handle field itself); names are guess + RVA.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/resource_strong_handle.h"
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Family 2: 128 B CStrongHandle dynamic atexit destructors (21 RVAs / 2,688 B) ----
// guess: resource handle names from their .data RVAs
struct InfoForResourceTypeUnknown;
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_11520b8; // client.dll:0xc75990
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_11565c8; // client.dll:0xc7be40
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_1156658; // client.dll:0xc7bec0
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_11566e8; // client.dll:0xc7bf40
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_1156778; // client.dll:0xc7bfc0
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_1156808; // client.dll:0xc7c040
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_1156898; // client.dll:0xc7c0c0
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_1156928; // client.dll:0xc7c140
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_1156c58; // client.dll:0xc7c1c0
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_115e5e8; // client.dll:0xc81750
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_115e8a8; // client.dll:0xc817d0
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_115e938; // client.dll:0xc81850
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_115ea88; // client.dll:0xc818d0
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_115ebd8; // client.dll:0xc81a00
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_115ec68; // client.dll:0xc81a80
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_115ecf8; // client.dll:0xc81b00
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_115ed88; // client.dll:0xc81b80
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_115ee78; // client.dll:0xc81c00
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_115ef08; // client.dll:0xc81c80
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_11600f8; // client.dll:0xc83330
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_1161088; // client.dll:0xc861a0

// ---- Family 1: 233 B paired CUtlVector atexit destructors (2 RVAs / 466 B) ----
struct CClientDoublePurgedVectorPairElem {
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

    ~CClientDoublePurgedVectorPairElem() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};

struct CClientDoublePurgedVectorPair {
    CClientDoublePurgedVectorPairElem m_vecFirst;  // +0x00..+0x18
    CClientDoublePurgedVectorPairElem m_vecSecond; // +0x18..+0x30
};

// guess: global vector pair names from their .bss/.data RVAs
extern CClientDoublePurgedVectorPair g_VectorPair_10abbc8;
extern CClientDoublePurgedVectorPair g_VectorPair_10abd50;

// client.dll:0xc73af0 (233 B)
void __cdecl AtexitDestroyVectorPair_10abbc8() { g_VectorPair_10abbc8.~CClientDoublePurgedVectorPair(); }
// client.dll:0xc73c10 (233 B)
void __cdecl AtexitDestroyVectorPair_10abd50() { g_VectorPair_10abd50.~CClientDoublePurgedVectorPair(); }
