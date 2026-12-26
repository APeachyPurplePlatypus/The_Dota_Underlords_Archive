// src: server.dll:0xbfab70 (168 B) / client.dll:0xc1eae0 (168 B)
//      CUtlTextParser::SetInputBuffer (guess: name; str " \t\n\r" -> CharacterSetBuild).
//      Reuses CUtlTextParser layout verified against server.dll:0xbfa450 (287 B).
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include "source2/tier1/characterset.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/memstack.h"
#include "source2/tier1/kv3.h"
#include <string.h>

template <class T>
class CUtlMemoryLocal {
public:
    T* m_pMemory;
    int m_nAllocationCount;
    uint32_t m_nGrowSize;
};

template <class T>
class CUtlVectorLocal {
public:
    int m_Size;
    CUtlMemoryLocal<T> m_Memory;
};

struct CParserToken {
    int m_nLine;
    char* m_pString;
    const char* m_pStart;
    const char* m_pEnd;
    int m_nTokenType;
    int m_nFlags;
};

struct CParserContextFrame {
    CUtlStringSave m_sName;
    int m_nLine;
};

struct CUtlBufferRawLayout {
    CUtlMemoryKV3<uint8_t> m_Memory;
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

    void SetExternalBuffer(void* pMemory, int nSize, int nInitialPut, int nFlags); // src: server.dll:0xbeca70
    void SeekGet(CUtlBuffer::SeekType_t type, int offset);                         // src: server.dll:0xbec920
};

struct CUtlTextParser {
    uint8_t m_CharDelimiters[256];                          // +0x000
    CUtlBufferRawLayout* m_pBuffer;                         // +0x100
    CUtlVectorFixedGrowableKV3<CParserToken, 8> m_vecPeekTokens; // +0x108
    CParserToken m_LastToken;                               // +0x260
    int m_nCurrentLine;                                     // +0x288
    CUtlStringSave m_sDebugName;                                // +0x290
    CUtlVectorLocal<CParserContextFrame> m_vecContextStack; // +0x298
    bool m_bSkipComments;                                   // +0x2b0
    bool m_bAllowStrings;                                   // +0x2b1
    bool m_bAllowEscape;                                    // +0x2b2
    bool m_bTrackLines;                                     // +0x2b3
    CUtlBufferRawLayout m_ScratchBuffer;                    // +0x2b8

    void SetDelimiters(const char* pszDelims);
    void InitFromString(const char* pText, const char* pszDebugName);
};

void CUtlTextParser::SetDelimiters(const char* pszDelims) {
    CharacterSetBuild(reinterpret_cast<characterset_t*>(m_CharDelimiters), pszDelims);
}

void CUtlTextParser::InitFromString(const char* pText, const char* pszDebugName) {
    size_t nLen = strlen(pText) + 1;
    m_ScratchBuffer.SetExternalBuffer(const_cast<char*>(pText), (int)nLen, (int)nLen, 9);
    m_bSkipComments = true;
    m_bAllowStrings = true;
    m_bAllowEscape = true;
    m_bTrackLines = true;
    SetDelimiters(" \t\n\r");
    m_nCurrentLine = 0;
    m_pBuffer = &m_ScratchBuffer;
    m_ScratchBuffer.SeekGet(CUtlBuffer::SEEK_HEAD, 0);
    m_nCurrentLine = 1;
    m_sDebugName.Set(pszDebugName);
}
