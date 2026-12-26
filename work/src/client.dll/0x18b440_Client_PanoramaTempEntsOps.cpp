// src: imp (tier0.dll!V_stricmp_fast)
//      str ("string" @ 0xd167ec)
//      disasm client.dll:0x826560, 0x9460b0 (2 unchained fns, 124 B)
// Canonical Source 2 client string-matching and tuple initialization helpers.

#include "source2/client_panorama_tempents_ops.h"

bool Client_MatchNamedEntryStricmp(const CClientNamedEntry* pEntry, CClientNamedSearchCtx* pCtx) {
    if (!V_stricmp_fast(pEntry->m_pszName, pCtx->m_pszQuery)) {
        pCtx->m_pFound = pEntry;
        return false;
    }
    return true;
}

void* Client_InitFourStringTuple(void* pOut, const void* pSrc) {
    const char* ppTypes[4] = { "string", "string", "string", "string" };
    Client_InitStringTuple(pOut, ppTypes, 4, pSrc);
    return pOut;
}
