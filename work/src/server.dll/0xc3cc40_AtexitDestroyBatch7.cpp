// src: atexit destructors for global CStrongHandle<T> (3 RVAs / 384 B) and paired CUtlVector globals
//      (4 RVAs / 932 B) in server.dll (tier1 domain >= 0xb0fe80);
//      reuses work/include/source2/resource_strong_handle.h and tier0_memalloc_iface.h read-only.
//      Note: CStrongHandle<T> globals are spaced at 0x90 inside static .data entries (no direct .text refs
//      to the handle field itself); names are guess + RVA.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/resource_strong_handle.h"
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Family 2: 128 B CStrongHandle dynamic atexit destructors (3 RVAs / 384 B) ----
// guess: resource handle names from their .data RVAs (server.dll:0xc3cc40, 0xc41c20, 0xc41ca0)
struct InfoForResourceTypeUnknown;
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_12773e8; // server.dll:0xc3cc40
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_127c028; // server.dll:0xc41c20
CStrongHandle<InfoForResourceTypeUnknown> g_hStrongHandle_127c0b8; // server.dll:0xc41ca0

// ---- Family 1: 233 B paired CUtlVector atexit destructors (4 RVAs / 932 B) ----
struct CServerDoublePurgedVectorPairElem {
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

    ~CServerDoublePurgedVectorPairElem() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};

struct CServerDoublePurgedVectorPair {
    CServerDoublePurgedVectorPairElem m_vecFirst;  // +0x00..+0x18
    CServerDoublePurgedVectorPairElem m_vecSecond; // +0x18..+0x30
};

// guess: global vector pair names from their .bss/.data RVAs
extern CServerDoublePurgedVectorPair g_VectorPair_11f4120;
extern CServerDoublePurgedVectorPair g_VectorPair_11f42a8;
extern CServerDoublePurgedVectorPairElem g_VectorFirst_11f6b18;
extern CServerDoublePurgedVectorPairElem g_VectorSecond_11f6b38;
extern CServerDoublePurgedVectorPair g_VectorPair_11f9708;

// server.dll:0xc3dd60 (233 B)
void __cdecl AtexitDestroyVectorPair_11f4120() { g_VectorPair_11f4120.~CServerDoublePurgedVectorPair(); }
// server.dll:0xc3de80 (233 B)
void __cdecl AtexitDestroyVectorPair_11f42a8() { g_VectorPair_11f42a8.~CServerDoublePurgedVectorPair(); }
// server.dll:0xc3fb90 (233 B) - two separate CUtlVector globals (delta 0x20)
void __cdecl AtexitDestroyVectorPair_11f6b18() {
    g_VectorSecond_11f6b38.~CServerDoublePurgedVectorPairElem();
    g_VectorFirst_11f6b18.~CServerDoublePurgedVectorPairElem();
}
// server.dll:0xc44410 (233 B)
void __cdecl AtexitDestroyVectorPair_11f9708() { g_VectorPair_11f9708.~CServerDoublePurgedVectorPair(); }
