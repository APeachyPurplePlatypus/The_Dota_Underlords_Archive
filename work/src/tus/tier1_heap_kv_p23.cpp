// Reconstructed Source 2 Translation Unit: tier1_heap_kv_p23.cpp
// src: server.dll:0xbdd3a0, 0xbd09a0, 0xbd0a40, 0xbd4600, 0xbce7e0 &
//      client.dll:0xbf2430, 0xbf24d0, 0xbf35b0, 0xbe4a40.
// Canonical recipe: area=tier1/engine (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1_heap_kv_p23.h"

char* CUtlStringEnsure::GetForModify() {
    if (!m_pString) {
        m_pString = static_cast<char*>(g_pMemAlloc->Alloc(1));
        m_pString[0] = '\0';
    }
    return m_pString;
}

namespace rr2 {

int32_t CResponseSymbolTable::FindToken(const char* pszName) const {
    CBufferStringFixed<200> buf;
    if (!FixupResourceName(pszName, &buf)) {
        return -1;
    }
    uint16_t nId = m_SymbolTable.Find(buf.Get()).m_Id;
    return (nId != 0xFFFFu) ? static_cast<int32_t>(nId) : -1;
}

const char* CResponseSymbolTable::GetString(uint16_t nSym) const {
    return m_SymbolTable.String(CUtlSymbol(nSym));
}

CResponseRuleRegistrar::CResponseRuleRegistrar(const char* pszName)
    : m_sName() {
    m_sName.Set(pszName);
    m_nFlags = 0;
    m_pNext = g_pResponseRuleList;
    g_pResponseRuleList = this;
}

} // namespace rr2
