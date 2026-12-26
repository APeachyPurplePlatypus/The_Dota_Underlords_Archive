// src: host.dll:0x2a5160, 0x2a5220, 0x2a52f0, 0x2a5450, 0x2a5500, 0x2a5710, 0x2a5980, 0x2a5dc0, 0x2a5ef0, 0x2a5ff0 (CUtlTextParser & CParserToken methods, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 text lexer (CUtlTextParser) and token inspection helpers (CParserToken).

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc.h"

extern "C" {
__declspec(dllimport) int Plat_IsInDebugSession(int bForceCheck);
__declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int n);
}

namespace tier1_mem {
int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMemory, bool bWasAllocated, size_t nNewSizeBytes, size_t nOldSizeBytes);
}

extern int g_nBreakTokenId;
extern int g_nNextTokenId;

template <class T, class I = int>
class CUtlMemory {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    CUtlMemory() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}

    bool IsExternallyAllocated() const { return (m_nGrowSize & EXTERNAL_FLAGS) != 0; }

    void EnsureCapacity(int num) {
        if (m_nAllocationCount >= num) {
            return;
        }
        int nFlags = m_nGrowSize & EXTERNAL_FLAGS;
        if ((nFlags & 0x7FFFFFFF) != 0) {
            return;
        }
        m_pMemory = (T*)tier1_mem::UtlMemory_Realloc(
            m_pMemory, nFlags == 0,
            (size_t)num * sizeof(T),
            (size_t)m_nAllocationCount * sizeof(T));
        if (IsExternallyAllocated()) {
            m_nGrowSize &= GROW_MASK;
        }
        m_nAllocationCount = num;
    }

    void Grow(int num = 1) {
        if (m_nGrowSize & EXTERNAL_BUFFER_MARKER) {
            return;
        }
        int nAllocationRequested = m_nAllocationCount + num;
        int nNewAllocationCount = tier1_mem::UtlMemory_CalcNewAllocationCount(
            m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(T));
        if (nNewAllocationCount < nAllocationRequested) {
            if (nNewAllocationCount == 0 && nAllocationRequested <= -1) {
                nNewAllocationCount = nNewAllocationCount - 1;
            } else {
                while (nNewAllocationCount < nAllocationRequested) {
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
                }
            }
        }
        m_pMemory = (T*)tier1_mem::UtlMemory_Realloc(
            m_pMemory, !IsExternallyAllocated(),
            (size_t)nNewAllocationCount * sizeof(T),
            (size_t)m_nAllocationCount * sizeof(T));
        if (IsExternallyAllocated()) {
            m_nGrowSize &= GROW_MASK;
        }
        m_nAllocationCount = nNewAllocationCount;
    }
};

template <class T, int MAX_SIZE>
class CUtlMemoryFixedGrowable : public CUtlMemory<T> {
public:
    alignas(T) uint8_t m_pFixedMemory[MAX_SIZE * sizeof(T)];
};

template <class T, class A = CUtlMemory<T>>
class CUtlVector {
public:
    int m_Size;
    A m_Memory;

    CUtlVector() : m_Size(0) {}
    void EnsureCapacity(int num) { m_Memory.EnsureCapacity(num); }
    T& operator[](int i) { return m_Memory.m_pMemory[i]; }

    int AddToTail() {
        int elem = m_Size;
        if (elem == m_Memory.m_nAllocationCount) {
            m_Memory.Grow(1);
        }
        ++m_Size;
        new (&m_Memory.m_pMemory[elem]) T();
        return elem;
    }

    void Remove(int elem) {
        m_Memory.m_pMemory[elem].~T();
        int numToMove = m_Size - elem - 1;
        if (numToMove > 0) {
            memmove(&m_Memory.m_pMemory[elem], &m_Memory.m_pMemory[elem + 1], (size_t)numToMove * sizeof(T));
        }
        --m_Size;
    }
};

template <class T, int MAX_SIZE>
class CUtlVectorFixedGrowable : public CUtlVector<T, CUtlMemoryFixedGrowable<T, MAX_SIZE>> {
};

struct CUtlBuffer {
    CUtlMemory<uint8_t> m_Memory;
    int m_nGet;
    int m_nPut;
    uint8_t m_nError;
    uint8_t m_nFlags;
    uint8_t m_nReserved;
    uint8_t m_nAlignmentByte;
    int m_nTab;
    int m_nMaxPut;
    int m_nOffset;
    void* m_pGetOverflowFunc;
    void* m_pPutOverflowFunc;
    int m_nByteswapFlags;
    int m_nBufferFlags;
};

class CUtlString {
public:
    CUtlString() : m_pString(nullptr) {}
    explicit CUtlString(const char* pValue) : m_pString(nullptr) { Set(pValue); }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue);
    void Purge();

    char* m_pString;
};

struct CParserToken {
    int m_nLine;
    char* m_pszTempString;
    const char* m_pStart;
    const char* m_pEnd;
    int m_nTokenId;

    CParserToken() {
        m_pszTempString = nullptr;
        m_pStart = nullptr;
        m_pEnd = nullptr;
        m_nTokenId = -1;
        m_nLine = 0;
    }

    ~CParserToken() {
        if (m_pszTempString) {
            g_pMemAlloc->Free(m_pszTempString);
        }
    }

    const char* GetString();
    bool IsEqual(const char* pszOther, bool bCaseSensitive) const;
    bool IsIdentifier(bool bAllowKeywords, bool bAllowExtended) const;
    bool IsMultilineString() const;
};

struct CParserContextFrame {
    CUtlString m_sName;
    int m_nLine;
};

struct CUtlTextParser {
    uint8_t m_CharDelimiters[256]; // 256-byte ASCII delimiter lookup table initialized by SetDelimiters()
    CUtlBuffer* m_pBuffer;
    CUtlVectorFixedGrowable<CParserToken, 8> m_vecPeekTokens;
    CParserToken m_LastToken;
    int m_nCurrentLine;
    CUtlString m_sDebugName;
    CUtlVector<CParserContextFrame> m_vecContextStack;
    bool m_bSkipComments;
    bool m_bAllowStrings;
    bool m_bAllowEscape;
    bool m_bTrackLines;
    CUtlBuffer m_ScratchBuffer;

    bool ScanNextToken(const char** ppStart, const char** ppEnd, bool* pbUnused, int* pLine);
    bool ReadNextTokenInternal();

    bool EnsureTokens(int nOffset) {
        m_vecPeekTokens.EnsureCapacity(nOffset + 1);
        int nNeed = nOffset - m_vecPeekTokens.m_Size + 1;
        for (int i = 0; i < nNeed; ++i) {
            if (!ReadNextTokenInternal()) {
                return false;
            }
        }
        return true;
    }

    bool HasMoreTokens();
    bool ReadToken(CParserToken* pOut);
    bool ConsumeToken(const char* pszToken, bool bCaseSensitive);
    bool ReadIdentifier(CParserToken* pOut);
    bool PeekToken(int nOffset, const char* pszToken, bool bCaseSensitive);
    bool PeekIsIdentifier(int nOffset);
    bool PeekTokenText(int nOffset, CParserToken* pOut);
};

static_assert(sizeof(CParserToken) == 0x28, "CParserToken size");
static_assert(offsetof(CUtlTextParser, m_vecPeekTokens) == 0x108, "CUtlTextParser::m_vecPeekTokens");
static_assert(offsetof(CUtlTextParser, m_LastToken) == 0x260, "CUtlTextParser::m_LastToken");
static_assert(offsetof(CUtlTextParser, m_sDebugName) == 0x290, "CUtlTextParser::m_sDebugName");
static_assert(offsetof(CUtlTextParser, m_ScratchBuffer) == 0x2B8, "CUtlTextParser::m_ScratchBuffer");
static_assert(sizeof(CUtlTextParser) == 0x2F8, "CUtlTextParser size");

bool CUtlTextParser::HasMoreTokens() {
    return EnsureTokens(0);
}

const char* CParserToken::GetString() {
    if (m_pszTempString) {
        return m_pszTempString;
    }
    if (!m_pStart || !m_pEnd || m_pStart == m_pEnd) {
        return nullptr;
    }
    int nLen = (int)(m_pEnd - m_pStart);
    m_pszTempString = (char*)g_pMemAlloc->Alloc(nLen + 1);
    memcpy(m_pszTempString, m_pStart, (size_t)nLen);
    m_pszTempString[nLen] = '\0';
    return m_pszTempString;
}

bool CUtlTextParser::ReadToken(CParserToken* pOut) {
    if (!EnsureTokens(0)) {
        return false;
    }
    if (pOut) {
        *pOut = m_vecPeekTokens[0];
    }
    m_LastToken = m_vecPeekTokens[0];
    m_vecPeekTokens.Remove(0);
    return true;
}

bool CUtlTextParser::ConsumeToken(const char* pszToken, bool bCaseSensitive) {
    if (!PeekToken(0, pszToken, bCaseSensitive)) {
        return false;
    }
    m_LastToken = m_vecPeekTokens[0];
    m_vecPeekTokens.Remove(0);
    return true;
}

bool CUtlTextParser::ReadIdentifier(CParserToken* pOut) {
    if (!PeekIsIdentifier(0)) {
        return false;
    }
    if (pOut) {
        *pOut = m_vecPeekTokens[0];
    }
    m_LastToken = m_vecPeekTokens[0];
    m_vecPeekTokens.Remove(0);
    return true;
}

bool CParserToken::IsEqual(const char* pszOther, bool bCaseSensitive) const {
    if (!m_pStart || !m_pEnd || !pszOther) {
        return false;
    }
    const char* p = m_pStart;
    const char* q = pszOther;
    while (p != m_pEnd) {
        if (!*q) {
            return false;
        }
        char c1 = *p;
        char c2 = *q;
        if (bCaseSensitive) {
            if (c1 != c2) {
                return false;
            }
        } else {
            int lc1 = (c1 >= 'A' && c1 <= 'Z') ? (c1 + 32) : c1;
            int lc2 = (c2 >= 'A' && c2 <= 'Z') ? (c2 + 32) : c2;
            if (lc1 != lc2) {
                return false;
            }
        }
        ++p;
        ++q;
    }
    return *q == '\0';
}

bool CParserToken::IsIdentifier(bool bAllowKeywords, bool bAllowExtended) const {
    if (!m_pStart || !m_pEnd || m_pStart == m_pEnd) {
        return false;
    }
    for (const char* p = m_pStart; p != m_pEnd; ++p) {
        unsigned char c = (unsigned char)*p;
        if (bAllowExtended) {
            if (c == '_' || c == '.' || c == ':' || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
                continue;
            }
        } else {
            if (c == '_' || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
                continue;
            }
        }
        if (p != m_pStart && c >= '0' && c <= '9') {
            continue;
        }
        return false;
    }
    if (!bAllowKeywords) {
        if (IsEqual("true", false) || IsEqual("false", false)) {
            return false;
        }
    }
    return true;
}

bool CParserToken::IsMultilineString() const {
    const char* pStart = m_pStart;
    if (!pStart) {
        return false;
    }
    const char* pEnd = m_pEnd;
    if (!pEnd || pStart == pEnd) {
        return false;
    }
    if ((pEnd - pStart) < 6) {
        return false;
    }
    if (_V_strncmp(pStart, "\"\"\"", 3) != 0) {
        return false;
    }
    if (_V_strncmp(pEnd - 3, "\"\"\"", 3) != 0) {
        return false;
    }
    return true;
}

bool CUtlTextParser::PeekIsIdentifier(int nOffset) {
    if (!EnsureTokens(nOffset)) {
        return false;
    }
    return m_vecPeekTokens[nOffset].IsIdentifier(true, true);
}

bool CUtlTextParser::PeekTokenText(int nOffset, CParserToken* pOut) {
    if (!EnsureTokens(nOffset)) {
        return false;
    }
    if (pOut) {
        *pOut = m_vecPeekTokens[nOffset];
    }
    return true;
}

bool CUtlTextParser::ReadNextTokenInternal() {
    const char* pStart = nullptr;
    const char* pEnd = nullptr;
    bool bUnused;
    int nLine;
    if (g_nNextTokenId == g_nBreakTokenId) {
        if (Plat_IsInDebugSession(0)) {
            __debugbreak();
        }
    }
    if (ScanNextToken(&pStart, &pEnd, &bUnused, &nLine)) {
        int idx = m_vecPeekTokens.AddToTail();
        CParserToken& tok = m_vecPeekTokens[idx];
        int nTokenId = g_nNextTokenId;
        if (tok.m_pszTempString) {
            g_pMemAlloc->Free(tok.m_pszTempString);
        }
        int nNext = g_nNextTokenId + 1;
        tok.m_nLine = nLine;
        tok.m_pStart = pStart;
        tok.m_pEnd = pEnd;
        tok.m_pszTempString = nullptr;
        tok.m_nTokenId = nTokenId;
        g_nNextTokenId = nNext;
        return true;
    }
    return false;
}
