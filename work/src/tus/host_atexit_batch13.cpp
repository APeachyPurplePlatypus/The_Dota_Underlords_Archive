// src: atexit destructors (batch 13) in host.dll (tier1 domain >= 0x2c0000).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

// ---- Shared host helpers ----
void HostCleanup_2a20e0(void* pObj); // src: host.dll:0x2a20e0

// ---- 1. host.dll:0x2cc7b0 (57 B, triple server.dll:0xc4a0d0, client.dll:0xc881c0): 2 CUtlString dtor ----
struct CHostUtlString13 {
    char* m_pData; // +0x00

    ~CHostUtlString13() {
        if (m_pData) {
            HostCleanup_2a20e0(this);
        }
    }
};

struct CHostTwoUtlStrings13 {
    CHostUtlString13 m_Str0; // +0x00
    CHostUtlString13 m_Str1; // +0x08
};
static_assert(sizeof(CHostTwoUtlStrings13) == 0x10, "CHostTwoUtlStrings13 size");

extern CHostTwoUtlStrings13 g_HostTwoUtlStrings_3ab3a8;

// src: guess - atexit destructor for pair of CUtlString globals (host.dll:0x2cc7b0)
void __cdecl AteExit_TwoUtlStrings_3ab3a8() {
    g_HostTwoUtlStrings_3ab3a8.~CHostTwoUtlStrings13();
}
