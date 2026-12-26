// src: guess - CStrAutoEncode lazy UTF-16/UTF-8 conversion helpers (public/tier1/strtools.h pattern)
//      client.dll:0x6d8e20 (400 B) and client.dll:0x6d9030 (378 B)

#include <malloc.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc.h"

#ifndef stackalloc
#define stackalloc(_size) ((void*)((((uintptr_t)_alloca((((size_t)(_size) + 16) + 15) & ~(size_t)15)) + 16) & ~(uintptr_t)15))
#endif

extern "C" {
__declspec(dllimport) int V_UTF8ToUTF16(const char* pUTF8, uint16_t* pUTF16, int cubDestSizeInBytes, int eStringConvertErrorPolicy);
__declspec(dllimport) int V_UTF16ToUTF8(const uint16_t* pUTF16, char* pUTF8, int cubDestSizeInBytes, int eStringConvertErrorPolicy);
__declspec(dllimport) int V_UTF32ToUTF16(const uint32_t* pUTF32, uint16_t* pUTF16, int cubDestSizeInBytes, int eStringConvertErrorPolicy);
__declspec(dllimport) int V_UTF32ToUTF8(const uint32_t* pUTF32, char* pUTF8, int cubDestSizeInBytes, int eStringConvertErrorPolicy);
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
    void PopulateUTF16(); // src: guess - client.dll:0x6d8e20
    void PopulateUTF8();  // src: guess - client.dll:0x6d9030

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

void CStrAutoEncode::PopulateUTF16() {
    if (m_bHasUTF16)
        return;
    if (m_pwszUTF16 != nullptr)
        return;
    if (!m_pchUTF8 && !m_pwszUTF32)
        return;

    uint32_t nLen = m_pwszUTF32 ? static_cast<uint32_t>(V_utf32len(m_pwszUTF32))
                                : static_cast<uint32_t>(strlen(m_pchUTF8));
    uint32_t cbMax = (nLen * 2 + 1) * sizeof(uint16_t);
    uint16_t* pBuf;
    if (cbMax > 0x10000) {
        pBuf = static_cast<uint16_t*>(g_pMemAlloc->Alloc(cbMax));
    } else {
        pBuf = static_cast<uint16_t*>(stackalloc(cbMax));
    }

    int nRes;
    if (m_pwszUTF32) {
        nRes = V_UTF32ToUTF16(m_pwszUTF32, pBuf, static_cast<int>(cbMax), 4);
    } else {
        nRes = V_UTF8ToUTF16(m_pchUTF8, pBuf, static_cast<int>(cbMax), 4);
    }

    if (nRes) {
        uint32_t cbAlloc = (static_cast<uint32_t>(V_utf16len(pBuf)) + 1) * sizeof(uint16_t);
        uint16_t* pAlloc = static_cast<uint16_t*>(g_pMemAlloc->Alloc(cbAlloc));
        memcpy(pAlloc, pBuf, cbAlloc);
        m_bHasUTF16 = true;
        m_bCreatedUTF16 = true;
        m_pwszUTF16 = pAlloc;
    }

    if (cbMax > 0x10000) {
        g_pMemAlloc->Free(pBuf);
    }
}

void CStrAutoEncode::PopulateUTF8() {
    if (m_bHasUTF8)
        return;
    if (m_pchUTF8 != nullptr)
        return;
    if (!m_pwszUTF16 && !m_pwszUTF32)
        return;

    uint32_t nLen = m_pwszUTF32 ? static_cast<uint32_t>(V_utf32len(m_pwszUTF32))
                                : static_cast<uint32_t>(V_utf16len(m_pwszUTF16));
    uint32_t cbMax = nLen * 4 + 1;
    char* pBuf;
    if (cbMax > 0x10000) {
        pBuf = static_cast<char*>(g_pMemAlloc->Alloc(cbMax));
    } else {
        pBuf = static_cast<char*>(stackalloc(cbMax));
    }

    int nRes;
    if (m_pwszUTF32) {
        nRes = V_UTF32ToUTF8(m_pwszUTF32, pBuf, static_cast<int>(cbMax), 4);
    } else {
        nRes = V_UTF16ToUTF8(m_pwszUTF16, pBuf, static_cast<int>(cbMax), 4);
    }

    if (nRes) {
        uint32_t cbAlloc = static_cast<uint32_t>(strlen(pBuf)) + 1;
        char* pAlloc = static_cast<char*>(g_pMemAlloc->Alloc(cbAlloc));
        memcpy(pAlloc, pBuf, cbAlloc);
        m_bHasUTF8 = true;
        m_bCreatedUTF8 = true;
        m_pchUTF8 = pAlloc;
    }

    if (cbMax > 0x10000) {
        g_pMemAlloc->Free(pBuf);
    }
}
