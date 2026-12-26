#pragma once
// src: public/tier1/utlsymbol.h; host.dll:0x1e7270, server.dll:0x76b130, client.dll:0x71d650 (210B, 3-DLL shared);
//      imp:tier0.dll!g_pMemAlloc; reuses read-only tier1/utlsymbol.h & tier1/kv3.h.
// Distinct cleanup container layout matching the 0x1e7270 ~CUtlSymbolTable instantiation with pool at +0x50.

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "utlsymbol.h"
#include "kv3.h"

struct CUtlSymbolBlockPool {
    void Clear(); // src: host.dll:0x2a4510
};

struct CUtlSymbolTableCleanup {
    CUtlSymbolHashtable m_Lookup;         // +0x00..+0x2f
    CUtlVectorKV3<uint32_t> m_Strings;    // +0x30..+0x47
    uint64_t m_nPoolState;                // +0x48..+0x4f
    CUtlSymbolBlockPool m_StringPool;     // +0x50

    ~CUtlSymbolTableCleanup();
};
static_assert(offsetof(CUtlSymbolTableCleanup, m_Strings) == 0x30, "m_Strings offset");
static_assert(offsetof(CUtlSymbolTableCleanup, m_StringPool) == 0x50, "m_StringPool offset");
