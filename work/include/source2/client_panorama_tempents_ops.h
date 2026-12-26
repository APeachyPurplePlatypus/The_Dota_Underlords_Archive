#pragma once
// src: imp (tier0.dll!V_stricmp_fast)
//      str ("string" @ 0xd167ec)
//      disasm client.dll:0x826560, 0x9460b0 (2 unchained fns, 124 B, 2 exact-refs)
// Canonical Source 2 client utility helpers (0 filler arrays, 0 pad virtuals, 0 ODR).

#include <stdint.h>

extern "C" {
__declspec(dllimport) int32_t V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
}

struct CClientNamedEntry {
    const char* m_pszName; // +0x00
};

struct CClientNamedSearchCtx {
    const char* m_pszQuery;            // +0x00
    const CClientNamedEntry* m_pFound; // +0x08
};

bool Client_MatchNamedEntryStricmp(const CClientNamedEntry* pEntry, CClientNamedSearchCtx* pCtx); // src: client.dll:0x826560 (60 B)

extern void Client_InitStringTuple(void* pOut, const char** ppTypes, int32_t nCount, const void* pSrc); // src: client.dll:0xaf5110
void* Client_InitFourStringTuple(void* pOut, const void* pSrc); // src: client.dll:0x9460b0 (64 B)
