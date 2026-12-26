// src: guess - CStrAutoEncode::PopulateUTF32 lazy UTF-32 string conversion helper (public/tier1/strtools.h pattern)
//      client.dll:0x885b80 (399 B), calls tier0.dll!V_UTF16ToUTF32, tier0.dll!V_UTF8ToUTF32, tier0.dll!g_pMemAlloc.

#include <malloc.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc.h"

#ifndef stackalloc
#define stackalloc(_size) ((void*)((((uintptr_t)_alloca((((size_t)(_size) + 16) + 15) & ~(size_t)15)) + 16) & ~(uintptr_t)15))
#endif

extern "C" {
__declspec(dllimport) int V_UTF16ToUTF32(const uint16_t* pUTF16, uint32_t* pUTF32, int cubDestSizeInBytes, int eStringConvertErrorPolicy);
__declspec(dllimport) int V_UTF8ToUTF32(const char* pUTF8, uint32_t* pUTF32, int cubDestSizeInBytes, int eStringConvertErrorPolicy);
}

static inline int V_utf16len(const uint16_t* pStr) {
    int n = 0;
    while (pStr[n]) {
        n++;
    }
    return n;
}

static inline int V_utf32len(const uint32_t* pStr) {
    int n = 0;
    while (pStr[n]) {
        n++;
    }
    return n;
}

class CStrAutoEncode {
public:
    void PopulateUTF32(); // src: guess - client.dll:0x885b80

private:
    char* m_pchUTF8;
    uint16_t* m_pwszUTF16;
    uint32_t* m_pwszUTF32;
    bool m_bHasUTF8 : 1;
    bool m_bCreatedUTF8 : 1;
    bool m_bHasUTF16 : 1;
    bool m_bCreatedUTF16 : 1;
    bool m_bHasUTF32 : 1;
    bool m_bCreatedUTF32 : 1;
};

void CStrAutoEncode::PopulateUTF32() {
    if (m_bHasUTF32)
        return;
    if (m_pwszUTF32 != nullptr)
        return;
    if (!m_pchUTF8 && !m_pwszUTF16)
        return;

    uint32_t nLen = m_pwszUTF16 ? static_cast<uint32_t>(V_utf16len(m_pwszUTF16))
                                : static_cast<uint32_t>(strlen(m_pchUTF8));
    uint32_t cbMax = (nLen + 1) * sizeof(uint32_t);
    uint32_t* pBuf;
    if (cbMax > 0x10000) {
        pBuf = static_cast<uint32_t*>(g_pMemAlloc->Alloc(cbMax));
    } else {
        pBuf = static_cast<uint32_t*>(stackalloc(cbMax));
    }

    int nRes;
    if (m_pwszUTF16) {
        nRes = V_UTF16ToUTF32(m_pwszUTF16, pBuf, static_cast<int>(cbMax), 4);
    } else {
        nRes = V_UTF8ToUTF32(m_pchUTF8, pBuf, static_cast<int>(cbMax), 4);
    }

    if (nRes) {
        uint32_t cbAlloc = (static_cast<uint32_t>(V_utf32len(pBuf)) + 1) * sizeof(uint32_t);
        uint32_t* pAlloc = static_cast<uint32_t*>(g_pMemAlloc->Alloc(cbAlloc));
        memcpy(pAlloc, pBuf, cbAlloc);
        m_bHasUTF32 = true;
        m_bCreatedUTF32 = true;
        m_pwszUTF32 = pAlloc;
    }

    if (cbMax > 0x10000) {
        g_pMemAlloc->Free(pBuf);
    }
}
