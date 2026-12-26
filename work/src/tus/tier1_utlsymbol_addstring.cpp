// src: public/tier1/utlsymbol.h, tier1/utlsymbol.cpp (CUtlSymbolTable::AddString(const char*, int))
//      host.dll:0x2a3cc0, server.dll:0xbe8f40, client.dll:0xc0a060 (588 B, 5 chunks each)
// Kept apart from work/src/tus/tier1_utlsymbol.cpp: the shipped body calls the hashtable DoLookup instantiation
// (host.dll:0x2a38c0) out of line, and a definition of DoLookup in the same file gets inlined instead.

#include "../../include/source2/tier1/utlsymbol.h"

CUtlSymbol CUtlSymbolTable::AddString(const char* pString, int nLen) { // src: host.dll:0x2a3cc0
    if (!pString)
        return CUtlSymbol();

    uint32_t nHash = HashString(pString, nLen);
    CUtlSymbol id = Find(pString, nLen, nHash);
    if (id.m_Id != 0xFFFF)
        return id;

    uint32_t nHandle = m_StringPool.Alloc(nLen + 1);
    char* pDest = m_StringPool.GetString(nHandle);
    memcpy(pDest, pString, nLen);
    pDest[nLen] = '\0';

    int nIndex = m_StringIndices.AddToTail(nHandle);
    m_Lookup.DoInsert(nIndex, nHash);
    return CUtlSymbol((uint16_t)nIndex);
}
