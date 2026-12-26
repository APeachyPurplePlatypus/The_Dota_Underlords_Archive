// src: public/tier1/utlsymbol.h, tier1/utlsymbol.cpp
//      host.dll:0x2a38c0, 0x2a3b20, 0x2a3c70, 0x2a3f10
// Reconstructed Source 2 Translation Unit: tier1/utlsymbol.cpp (CUtlSymbolTable core methods)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/utlsymbol.h"

int CUtlSymbolHashtable::DoLookup(int nKey, uint32_t nHash, int* pPrev) { // src: host.dll:0x2a38c0 (400B x3)
    if (m_nCount == 0)
        return -1;
    uint32_t nMask = (uint32_t)(m_table.NumAllocated() - 1);
    CUtlSymbolHashBucket* pBuckets = m_table.Base();
    uint32_t nHome = nMask & nHash;
    uint32_t nSlot = nHome;
    uint32_t nFirst = pBuckets[nHome].m_nFlagsAndHash;
    if (((nFirst & nMask) | (uint32_t)((int)nFirst >> 31)) != nHome)
        return -1;

    int nLast = -1;
    while (true) {
        CUtlSymbolHashBucket* pCur = &pBuckets[nSlot];
        uint32_t nFlags = pCur->m_nFlagsAndHash;
        if (((nFlags & nMask) | (uint32_t)((int)nFlags >> 31)) == nHome) {
            if (((nFlags ^ nHash) & 0x3FFFFFFFu) == 0) {
                if (m_Eq.GetTable()->CompareKeys(pCur->m_nKey, nKey)) {
                    if (pPrev) {
                        *pPrev = nLast;
                    }
                    return (int)nSlot;
                }
            }
            if (pCur->m_nFlagsAndHash & 0x40000000u)
                return -1;
            nLast = (int)nSlot;
        }
        nSlot = (nSlot + 1) & nMask;
    }
}

CUtlSymbolTable::~CUtlSymbolTable() { // src: host.dll:0x2a3b20 (325B x3)
    m_StringIndices.Purge();
    m_StringPool.Purge();
    m_Lookup.RemoveAll();
}

CUtlSymbol CUtlSymbolTable::AddString(const char* pString) { // src: host.dll:0x2a3c70 (67B x3)
    int nLen = pString ? (int)strlen(pString) : 0;
    return AddString(pString, nLen);
}

CUtlSymbol CUtlSymbolTable::Find(const char* pString, int nLen, uint32_t nHash) const { // src: host.dll:0x2a3f10 (351B x3)
    if (m_Lookup.m_nCount == 0)
        return CUtlSymbol(0xFFFF);

    const CUtlSymbolHashBucket* pBuckets = m_Lookup.m_table.Base();
    uint32_t nMask = (uint32_t)(m_Lookup.m_table.NumAllocated() - 1);
    uint32_t nHome = nMask & nHash;
    uint32_t nFirst = pBuckets[nHome].m_nFlagsAndHash;
    if (((nFirst & nMask) | (uint32_t)((int)nFirst >> 31)) != nHome)
        return CUtlSymbol(0xFFFF);

    int nSlot = (int)nHome;
    while (true) {
        const CUtlSymbolHashBucket* pCur = &pBuckets[(uint32_t)nSlot];
        uint32_t nFlags = pCur->m_nFlagsAndHash;
        if (((nFlags & nMask) | (uint32_t)((int)nFlags >> 31)) == nHome) {
            if (((nFlags ^ nHash) & 0x3FFFFFFFu) == 0) {
                const char* pCandidate = m_StringPool.GetString(m_StringIndices.m_Memory.m_pMemory[pCur->m_nKey]);
                if ((!m_bInsensitive || _V_strnicmp_fast(pString, pCandidate, nLen) == 0) &&
                    (m_bInsensitive || _V_strncmp(pString, pCandidate, nLen) == 0) &&
                    pCandidate[nLen] == '\0') {
                    if (nSlot == -1)
                        return CUtlSymbol(0xFFFF);
                    return CUtlSymbol((uint16_t)m_Lookup.m_table.Base()[nSlot].m_nKey);
                }
            }
            if (pCur->m_nFlagsAndHash & 0x40000000u)
                return CUtlSymbol(0xFFFF);
        }
        nSlot = (int)(((uint32_t)nSlot + 1) & nMask);
    }
}

//-----------------------------------------------------------------------------
// Look up the string associated with a particular symbol
//-----------------------------------------------------------------------------
// src: public tier1/utlsymbol.cpp CUtlSymbolTable::String (Source SDK 2013). The shipped standalone copy is a leaf
//      without unwind data (server.dll:0xbe9550); it is expanded in CUtlSymbolTableMT::String below.
const char* CUtlSymbolTable::String(CUtlSymbol id) const {
    if (!id.IsValid())
        return "";

    return m_StringPool.GetString(m_StringIndices[id]);
}

//-----------------------------------------------------------------------------
// string getter
//-----------------------------------------------------------------------------
// src: public tier1/utlsymbol.cpp CUtlSymbol::String (Source SDK 2013); client.dll:0xc0a670 (166 B), last
//      CUtlSymbol / CUtlSymbolTable member of the object (after Find, 0xc0a530); CurrTable = client.dll:0xc0a2b0
const char* CUtlSymbol::String() const {
    return CurrTable()->String(m_Id);
}

//-----------------------------------------------------------------------------
// globals
//-----------------------------------------------------------------------------
// src: public tier1/utlsymbol.cpp (Source SDK 2013). The static object deletes the table when the module is unloaded:
//      client.dll:0xc879e0, server.dll:0xc4a7c0, host.dll:0x2cc490 (the registered destructor calls of g_CleanupSymbolTable)
class CCleanupUtlSymbolTable {
public:
    ~CCleanupUtlSymbolTable() {
        delete CUtlSymbol::s_pSymbolTable;
        CUtlSymbol::s_pSymbolTable = nullptr;
    }
};

static CCleanupUtlSymbolTable g_CleanupSymbolTable;
