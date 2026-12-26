// src: atexit destructors (batch 14) in host.dll;
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

struct CHostPurgedVectorFlat14 {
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

    ~CHostPurgedVectorFlat14() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CHostPurgedVectorFlat14) == 0x18, "CHostPurgedVectorFlat14 size");

void HostCleanup_1e7350(void* pObj); // src: host.dll:0x1e7350
void HostCleanup_1e7270(void* pObj); // src: host.dll:0x1e7270
void HostCleanup_2a3b20(void* pObj); // src: host.dll:0x2a3b20

// ---- 1. host.dll:0x2cbbc0 (269 B): composite global object dtor ----
struct CHostSubA_14 {
    uint64_t m_Slots[5];
    ~CHostSubA_14() { HostCleanup_1e7350(this); }
};
struct CHostSubB_14 {
    uint64_t m_Slots[16];
    ~CHostSubB_14() { HostCleanup_1e7270(this); }
};
struct CHostSubC_14 {
    uint64_t m_Slots[16];
    ~CHostSubC_14() { HostCleanup_2a3b20(this); }
};

struct CHostComposite_39a4f8 {
    CHostPurgedVectorFlat14 m_VecHead; // +0x000
    uint64_t m_nFlags18;               // +0x018
    CHostSubA_14 m_SubA;               // +0x020
    CHostSubB_14 m_SubB;               // +0x048
    CHostSubC_14 m_SubC;               // +0x0c8
    CHostPurgedVectorFlat14 m_VecTail; // +0x148
};
static_assert(offsetof(CHostComposite_39a4f8, m_SubA) == 0x020, "m_SubA");
static_assert(offsetof(CHostComposite_39a4f8, m_SubB) == 0x048, "m_SubB");
static_assert(offsetof(CHostComposite_39a4f8, m_SubC) == 0x0c8, "m_SubC");
static_assert(offsetof(CHostComposite_39a4f8, m_VecTail) == 0x148, "m_VecTail");

extern CHostComposite_39a4f8 g_HostComposite_39a4f8;

// src: guess - atexit destructor for host composite global object (host.dll:0x2cbbc0)
void __cdecl AteExit_Composite_39a4f8() {
    g_HostComposite_39a4f8.~CHostComposite_39a4f8();
}
