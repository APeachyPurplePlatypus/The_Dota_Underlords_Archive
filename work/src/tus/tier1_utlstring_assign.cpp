// src: public/tier1/utlstring.h, tier1/utlstring.cpp
//      host.dll:0x2a1c70 (operator=(const char*), 188B x3), 0x2a22d0 (Set(const char*), 181B x3)
// Reconstructed Source 2 Translation Unit: tier1/utlstring.cpp (Set & C-string assignment)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "../../include/source2/tier1_containers.h"
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../../include/source2/tier0_memalloc.h"

extern "C" {
__declspec(dllimport) void CMemAllocSystemInitialize(); // src: imp:tier0.dll!CMemAllocSystemInitialize
}

static void UtlString_Purge(char*& pString) {
    if (pString) {
        g_pMemAlloc->Free(pString);
        pString = nullptr;
    }
}

static void UtlString_AllocString(char*& pString, unsigned int nLen) {
    CMemAllocSystemInitialize();
    if (pString) {
        pString = static_cast<char*>(g_pMemAlloc->Realloc(pString, nLen + 1));
    } else {
        pString = static_cast<char*>(g_pMemAlloc->Alloc(nLen + 1));
    }
    pString[nLen] = '\0';
}

void CUtlString::Set(const char* pValue) { // src: host.dll:0x2a22d0 (181B x3)
    if (pValue) {
        int nLen = static_cast<int>(strlen(pValue));
        if (nLen > 0) {
            if (pValue != m_pString) {
                UtlString_AllocString(m_pString, static_cast<unsigned int>(nLen));
                memcpy(m_pString, pValue, nLen);
            }
            return;
        }
    }
    UtlString_Purge(m_pString);
}

// Subclass adds operator=(const char*) without modifying read-only tier1_containers.h CUtlString.
class CUtlStringAssignable : public CUtlString {
public:
    CUtlStringAssignable& operator=(const char* src); // src: host.dll:0x2a1c70 (188B x3)
};

CUtlStringAssignable& CUtlStringAssignable::operator=(const char* src) { // src: host.dll:0x2a1c70 (188B x3)
    Set(src);
    return *this;
}
