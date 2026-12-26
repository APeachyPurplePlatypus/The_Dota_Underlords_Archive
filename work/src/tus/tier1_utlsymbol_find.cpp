// src: public/tier1/utlsymbol.h, tier1/utlsymbol.cpp
//      host.dll:0x2a4070 (CUtlSymbolTable::Find(const char*) const, 167B x3, 3 CHAININFO)
// Reconstructed Source 2 Translation Unit: tier1/utlsymbol.cpp (C-string Find wrapper)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/utlsymbol.h"

CUtlSymbol CUtlSymbolTable::Find(const char* pString) const { // src: host.dll:0x2a4070 (167B x3, CHAININFO)
    if (pString) {
        int nLen = (int)strlen(pString);
        uint32_t nHash = HashString(pString, nLen);
        return Find(pString, nLen, nHash);
    }
    return CUtlSymbol(0xFFFF);
}
