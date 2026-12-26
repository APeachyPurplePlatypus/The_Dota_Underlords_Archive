// src: atexit destructors for global CUtlVector dispatchers in host.dll (0x2cbdd0, 0x2cbe30; 82 B each);
//      reuses work/include/source2/host_systems.h read-only (ShutdownGameSystemEventDispatcher host.dll:0x1e9f60).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/host_systems.h"

struct CHostUtlVectorGlobal {
    int32_t m_Size;            // +0x00
    int32_t m_Align04;         // +0x04
    void* m_pMemory;           // +0x08
    int32_t m_nAllocationCount;// +0x10
    int32_t m_nGrowSize;       // +0x14

    ~CHostUtlVectorGlobal() {
        ShutdownGameSystemEventDispatcher(this);
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

extern CHostUtlVectorGlobal g_HostGlobalDispatcherA; // host.dll:0x3b5c28
extern CHostUtlVectorGlobal g_HostGlobalDispatcherB; // host.dll:0x3b5c40

// host.dll:0x2cbdd0 (82 B)
void __cdecl AtexitDestroyDispatcherA() {
    g_HostGlobalDispatcherA.~CHostUtlVectorGlobal();
}

// host.dll:0x2cbe30 (82 B)
void __cdecl AtexitDestroyDispatcherB() {
    g_HostGlobalDispatcherB.~CHostUtlVectorGlobal();
}
