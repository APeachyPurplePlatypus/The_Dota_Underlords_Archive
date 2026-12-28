#pragma once
// src: public/tier1/strtools.h (CStrAutoEncode lazy UTF-8/UTF-16/UTF-32 conversion helper);
//      client.dll:0x6d8e20 (PopulateUTF16), 0x6d9030 (PopulateUTF8), 0x885b80 (PopulateUTF32),
//      inlined in client.dll:0xb71590 (CTextEntryIMEControls::SetInputWindowText) and
//      client.dll:0xb669d0 (CTextEntryIMEControls::AddToList).

#include <malloc.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc.h"

#ifndef stackalloc
#define stackalloc(_size) \
    ((void*)((((uintptr_t)_alloca((((size_t)(_size) + 16) + 15) & ~(size_t)15)) + 16) & ~(uintptr_t)15))
#endif

extern "C" {
__declspec(dllimport) int V_UTF16ToUTF8(const uint16_t* pUTF16, char* pUTF8, int cubDestSizeInBytes,
                                        int eStringConvertErrorPolicy); // src: imp:tier0.dll!V_UTF16ToUTF8
__declspec(dllimport) int V_UTF32ToUTF8(const uint32_t* pUTF32, char* pUTF8, int cubDestSizeInBytes,
                                        int eStringConvertErrorPolicy); // src: imp:tier0.dll!V_UTF32ToUTF8
}

// src: public/tier1/strtools.h (V_utf16len / V_utf32len)
inline int V_utf16len(const uint16_t* pStr) {
    int n = 0;
    while (pStr[n]) {
        n++;
    }
    return n;
}

inline int V_utf32len(const uint32_t* pStr) {
    int n = 0;
    while (pStr[n]) {
        n++;
    }
    return n;
}

// src: public/tier1/strtools.h; bitfield layout verified in client.dll:0x6d9030, 0xb71590, 0xb669d0
class CStrAutoEncode {
public:
    explicit CStrAutoEncode(const uint32_t* pwsz) {
        m_pwszUTF32 = const_cast<uint32_t*>(pwsz);
        m_pchUTF8 = nullptr;
        m_pwszUTF16 = nullptr;
        m_bHasUTF8 = false;
        m_bCreatedUTF8 = false;
        m_bHasUTF16 = false;
        m_bCreatedUTF16 = false;
        m_bHasUTF32 = true;
        m_bCreatedUTF32 = false;
        m_bIsEmpty = true;
        m_bIsEmpty = (!pwsz || !*pwsz);
    }

    ~CStrAutoEncode() {
        if (m_bCreatedUTF8) {
            g_pMemAlloc->Free(m_pchUTF8);
        }
        if (m_bCreatedUTF16) {
            g_pMemAlloc->Free(m_pwszUTF16);
        }
        if (m_bCreatedUTF32) {
            g_pMemAlloc->Free(m_pwszUTF32);
        }
    }

    const char* ToString() {
        PopulateUTF8();
        return m_pchUTF8;
    }

private:
    void PopulateUTF8() {
        if (m_bHasUTF8) {
            return;
        }
        if (m_pchUTF8 != nullptr) {
            return;
        }
        if (!m_pwszUTF16 && !m_pwszUTF32) {
            return;
        }

        uint32_t nLen = m_pwszUTF32 ? static_cast<uint32_t>(V_utf32len(m_pwszUTF32))
                                    : static_cast<uint32_t>(V_utf16len(m_pwszUTF16));
        uint32_t cbMax = nLen * 4 + 1;
        bool bHeap = cbMax > 0x10000;
        char* pBuf = bHeap ? static_cast<char*>(g_pMemAlloc->Alloc(cbMax))
                           : static_cast<char*>(stackalloc(cbMax));
        int nRes = m_pwszUTF32 ? V_UTF32ToUTF8(m_pwszUTF32, pBuf, static_cast<int>(cbMax), 4)
                               : V_UTF16ToUTF8(m_pwszUTF16, pBuf, static_cast<int>(cbMax), 4);
        if (nRes) {
            uint32_t cbAlloc = static_cast<uint32_t>(strlen(pBuf)) + 1;
            char* pAlloc = static_cast<char*>(g_pMemAlloc->Alloc(cbAlloc));
            memcpy(pAlloc, pBuf, cbAlloc);
            m_bHasUTF8 = true;
            m_bCreatedUTF8 = true;
            m_pchUTF8 = pAlloc;
        }
        if (bHeap) {
            g_pMemAlloc->Free(pBuf);
        }
    }

    char* m_pchUTF8;          // +0x00
    uint16_t* m_pwszUTF16;    // +0x08
    uint32_t* m_pwszUTF32;    // +0x10
    bool m_bHasUTF8 : 1;      // +0x18 bit 0
    bool m_bCreatedUTF8 : 1;  // +0x18 bit 1
    bool m_bHasUTF16 : 1;     // +0x18 bit 2
    bool m_bCreatedUTF16 : 1; // +0x18 bit 3
    bool m_bHasUTF32 : 1;     // +0x18 bit 4
    bool m_bCreatedUTF32 : 1; // +0x18 bit 5
    bool m_bIsEmpty : 1;      // +0x18 bit 6; guess: name
};
static_assert(sizeof(CStrAutoEncode) == 0x20, "CStrAutoEncode size mismatch");
