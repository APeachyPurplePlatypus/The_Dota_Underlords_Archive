// src: host.dll:0x2a6a70 (CUtlTextParser::Reset, 3-DLL shared, 206 B)
// src: guess - Clear the text parser buffer, release peeked token temporary strings, and reset m_LastToken.

#include <stdint.h>
#include <stddef.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc.h"

struct CParserToken {
    int m_nLine;
    char* m_pszTempString;
    const char* m_pStart;
    const char* m_pEnd;
    int m_nTokenId;

    void Clear() {
        if (m_pszTempString) {
            g_pMemAlloc->Free(m_pszTempString);
        }
        m_pszTempString = nullptr;
        m_pStart = nullptr;
        m_pEnd = nullptr;
        m_nLine = 0;
        m_nTokenId = -1;
    }

    ~CParserToken() {
        if (m_pszTempString) {
            g_pMemAlloc->Free(m_pszTempString);
        }
    }
};
static_assert(sizeof(CParserToken) == 0x28, "CParserToken size");

struct CUtlBuffer {
    void SeekGet(int seekType, int offset);
};

template <class T>
struct CUtlMemory {
    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
};

template <class T, int MAX_SIZE>
struct CUtlMemoryFixedGrowable : CUtlMemory<T> {
    alignas(T) uint8_t m_pFixedMemory[MAX_SIZE * sizeof(T)];
};

template <class T, int MAX_SIZE>
struct CUtlVectorFixedGrowable {
    int m_Size;
    CUtlMemoryFixedGrowable<T, MAX_SIZE> m_Memory;

    void RemoveAll() {
        for (int i = m_Size; --i >= 0;) {
            m_Memory.m_pMemory[i].~T();
        }
        m_Size = 0;
    }
};

struct CUtlTextParser {
    uint8_t m_CharDelimiters[256];
    CUtlBuffer* m_pBuffer;
    CUtlVectorFixedGrowable<CParserToken, 8> m_vecPeekTokens;
    CParserToken m_LastToken;
    int m_nCurrentLine;

    void Reset();
};
static_assert(offsetof(CUtlTextParser, m_pBuffer) == 0x100, "m_pBuffer");
static_assert(offsetof(CUtlTextParser, m_vecPeekTokens) == 0x108, "m_vecPeekTokens");
static_assert(offsetof(CUtlTextParser, m_LastToken) == 0x260, "m_LastToken");
static_assert(offsetof(CUtlTextParser, m_nCurrentLine) == 0x288, "m_nCurrentLine");

void CUtlTextParser::Reset() {
    m_pBuffer->SeekGet(0, 0);
    m_vecPeekTokens.RemoveAll();
    m_LastToken.Clear();
    m_nCurrentLine = 1;
}
