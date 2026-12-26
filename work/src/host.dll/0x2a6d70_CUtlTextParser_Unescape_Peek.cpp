// src: host.dll:0x2a5c70, 0x2a6d70 (CUtlTextParser::PeekToken & UnescapeString, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 text parser peek-token matching and string unescaping (single-line & triple-quoted multiline).

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc.h"

extern "C" {
__declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int n);
}

namespace tier1_mem {
int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMemory, bool bWasAllocated, size_t nNewSizeBytes, size_t nOldSizeBytes);
}

class CBufferString {
public:
    int m_nLength;
    int m_nAllocatedSize;
    union {
        char* m_pString;
        char m_szFixedString[128];
    };

    int Length() const { return m_nLength & 0x3FFFFFFF; }

    void Clear() {
        if ((m_nAllocatedSize & 0x3FFFFFFF) > 0) {
            char* pBuf = (m_nAllocatedSize & 0x40000000) ? m_szFixedString : m_pString;
            pBuf[0] = '\0';
        }
        m_nLength &= (int)0xC0000000u;
    }

    void AppendChar(char ch) {
        Insert(Length(), &ch, 1, false);
    }

    __declspec(dllimport) const char* Insert(int nIndex, const char* pBuf, int nCount = -1, bool bIgnoreAlignment = false);
    __declspec(dllimport) int Replace(const char* pMatch, const char* pReplace, bool bCaseSensitive = false);
    __declspec(dllimport) const char* RemoveAt(int nIndex, int nCount);
};
static_assert(sizeof(CBufferString) == 0x88, "CBufferString size");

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
static_assert(sizeof(CUtlBuffer) == 0x40, "CUtlBuffer size");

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

inline bool CParserToken::IsEqual(const char* pszOther, bool bCaseSensitive) const {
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

bool CUtlTextParser::PeekToken(int nOffset, const char* pszToken, bool bCaseSensitive) {
    bool bRet = false;
    if (EnsureTokens(nOffset)) {
        bRet = m_vecPeekTokens[nOffset].IsEqual(pszToken, bCaseSensitive);
    }
    return bRet;
}

void UnescapeString(const char* pStart, const char* pEnd, bool bAllowEscape, CBufferString* pOut) {
    pOut->Clear();
    pOut->Insert(0, "", -1, false);
    if (pStart && pEnd && (pEnd - pStart) >= 6 &&
        _V_strncmp(pStart, "\"\"\"", 3) == 0 &&
        _V_strncmp(pEnd - 3, "\"\"\"", 3) == 0) {
        pOut->Clear();
        pOut->Insert(0, pStart + 3, (int)(pEnd - pStart) - 6, false);
        pOut->Replace("\r\n", "\n", false);
        if (pOut->Length() >= 1) {
            pOut->RemoveAt(0, 1);
        }
        if (pOut->Length() >= 1) {
            pOut->RemoveAt(pOut->Length() - 1, 1);
        }
        pOut->Replace("\\\"\"\"", "\"\"\"", false);
        return;
    }
    bool bEscaped = false;
    for (const char* p = pStart; p != pEnd; ++p) {
        char c = *p;
        if ((p == pStart || p == pEnd - 1) && c == '\"') {
            continue;
        }
        if (bAllowEscape && !bEscaped && c == '\\') {
            bEscaped = true;
            continue;
        }
        if (bEscaped) {
            switch (c) {
                case 'n': c = '\n'; break;
                case 't': c = '\t'; break;
                default: break;
            }
            bEscaped = false;
        }
        pOut->AppendChar(c);
    }
}
