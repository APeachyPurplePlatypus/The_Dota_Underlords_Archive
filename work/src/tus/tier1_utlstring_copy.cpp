// src: public/tier1/utlstring.h, tier1/utlstring.cpp
//      host.dll:0x2a1bb0 (CUtlString::operator=(const CUtlString&), 188B x3)
// Reconstructed Source 2 Translation Unit: tier1/utlstring.cpp (copy assignment)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "../../include/source2/tier1/kv3.h"

extern "C" {
__declspec(dllimport) void CMemAllocSystemInitialize(); // src: imp:tier0.dll!CMemAllocSystemInitialize
}

static void UtlStringCopy_Purge(char*& pString) {
    if (pString) {
        g_pMemAlloc->Free(pString);
        pString = nullptr;
    }
}

static void UtlStringCopy_AllocString(char*& pString, unsigned int nLen) {
    CMemAllocSystemInitialize();
    if (pString) {
        pString = static_cast<char*>(g_pMemAlloc->Realloc(pString, nLen + 1));
    } else {
        pString = static_cast<char*>(g_pMemAlloc->Alloc(nLen + 1));
    }
    pString[nLen] = '\0';
}

CUtlStringKV3& CUtlStringKV3::operator=(const CUtlStringKV3& src) { // src: host.dll:0x2a1bb0 (188B x3)
    const char* pValue = src.m_pString;
    if (pValue) {
        int nLen = static_cast<int>(strlen(pValue));
        if (nLen > 0) {
            if (pValue != m_pString) {
                UtlStringCopy_AllocString(m_pString, static_cast<unsigned int>(nLen));
                memcpy(m_pString, pValue, nLen);
            }
            return *this;
        }
    }
    UtlStringCopy_Purge(m_pString);
    return *this;
}
