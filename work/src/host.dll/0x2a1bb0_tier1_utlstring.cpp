// src: Source 2 tier1/utlstring.cpp (verified via host.dll:0x2a1d30, 0x2a2100, 0x2a21b0; server.dll:0xbdcc10, 0xbdce80, 0xbdd1d0, 0xbdd2f0; client.dll:0xbf6a50, 0xbf6cc0, 0xbf70e0, 0xbf7200 3-DLL mirrors)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};

extern "C" {
__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;
__declspec(dllimport) void CMemAllocSystemInitialize();
__declspec(dllimport) void _V_FileBase(const char* in, char* out, int maxlen);
__declspec(dllimport) void _V_ExtractFileExtension(const char* path, char* dest, int destSize);
}

class CUtlString {
public:
    CUtlString() : m_pString(nullptr) {}

    const char* Get() const { return m_pString ? m_pString : ""; }
    int Length() const { return m_pString ? static_cast<int>(strlen(m_pString)) : 0; }

    void Purge();

    void AllocString(unsigned int nLen) {
        CMemAllocSystemInitialize();
        if (m_pString) {
            m_pString = static_cast<char*>(g_pMemAlloc->Realloc(m_pString, nLen + 1));
        } else {
            m_pString = static_cast<char*>(g_pMemAlloc->Alloc(nLen + 1));
        }
        m_pString[nLen] = '\0';
    }

    CUtlString& operator+=(const char* rhs);
    CUtlString GetBaseFilename() const;
    CUtlString GetExtension() const;

    char* m_pString;
};

static_assert(sizeof(CUtlString) == 8, "CUtlString size");
static_assert(offsetof(CUtlString, m_pString) == 0, "CUtlString::m_pString offset");

// server.dll:0xbdce80 (46 B), client.dll:0xbf6cc0 (46 B)
void CUtlString::Purge() {
    if (m_pString) {
        g_pMemAlloc->Free(m_pString);
        m_pString = nullptr;
    }
}

// host.dll:0x2a1d30 (182 B), server.dll:0xbdcc10 (182 B), client.dll:0xbf6a50 (182 B)
CUtlString& CUtlString::operator+=(const char* rhs) {
    int nOldLen = Length();
    int nAddLen = static_cast<int>(strlen(rhs));
    int nTotalLen = nOldLen + nAddLen;
    if (nTotalLen != 0) {
        AllocString(static_cast<unsigned int>(nTotalLen));
        memcpy(m_pString + nOldLen, rhs, nAddLen);
    }
    return *this;
}

// host.dll:0x2a2100 (169 B), server.dll:0xbdd1d0 (169 B), client.dll:0xbf70e0 (169 B)
CUtlString CUtlString::GetBaseFilename() const {
    char szBuf[512];
    _V_FileBase(Get(), szBuf, sizeof(szBuf));
    CUtlString out;
    int nLen = static_cast<int>(strlen(szBuf));
    if (nLen > 0) {
        out.AllocString(static_cast<unsigned int>(nLen));
        memcpy(out.m_pString, szBuf, nLen);
    }
    return out;
}

// host.dll:0x2a21b0 (169 B), server.dll:0xbdd2f0 (169 B), client.dll:0xbf7200 (169 B)
CUtlString CUtlString::GetExtension() const {
    char szBuf[512];
    _V_ExtractFileExtension(Get(), szBuf, sizeof(szBuf));
    CUtlString out;
    int nLen = static_cast<int>(strlen(szBuf));
    if (nLen > 0) {
        out.AllocString(static_cast<unsigned int>(nLen));
        memcpy(out.m_pString, szBuf, nLen);
    }
    return out;
}
