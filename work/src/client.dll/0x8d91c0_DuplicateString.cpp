// src: guess - duplicate C-string via g_pMemAlloc->Alloc and memcpy (client.dll:0x8d91c0)
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IMemAllocStrDup {
public:
    virtual void m0();
    virtual void* Alloc(size_t nSize) = 0; // slot 1 (+0x08)
};

extern "C" __declspec(dllimport) IMemAllocStrDup* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

// src: guess - null-safe string duplication using engine allocator
char* DuplicateString(const char* pSrc) {
    if (!pSrc) {
        return nullptr;
    }
    size_t nLen = strlen(pSrc) + 1;
    char* pDst = static_cast<char*>(g_pMemAlloc->Alloc(nLen));
    if (pDst) {
        memcpy(pDst, pSrc, nLen);
    }
    return pDst;
}
