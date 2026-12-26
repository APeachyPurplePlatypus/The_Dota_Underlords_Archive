// src: neighbor CUtlTextParser::ConsumeToken (client.dll:0xc1e940), CUtlTextParser::ReadIdentifier (0xc1e9f0),
//      kv3_textparser.h (host.dll:0x2a5020); calls CUtlBuffer::SetExternalBuffer (0xc11f20),
//      CharacterSetBuild (0xc21550), CUtlBuffer::SeekGet (0xc11dd0), CUtlString::operator= (0xbf6550).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/characterset.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct ParserToken_t {
    int m_nLine;          // +0x00
    char* m_pString;      // +0x08
    const char* m_pStart; // +0x10
    const char* m_pEnd;   // +0x18
    int m_nTokenType;     // +0x20
    int m_nFlags;         // +0x24
};
static_assert(sizeof(ParserToken_t) == 0x28, "ParserToken_t size");

struct ParserContextFrame_t {
    CUtlString m_sName; // +0x00
    int m_nLine;        // +0x08
};
static_assert(sizeof(ParserContextFrame_t) == 0x10, "ParserContextFrame_t size");

struct CUtlTextParserLayout {
    characterset_t m_CharDelimiters;                            // +0x000
    CUtlBuffer* m_pBuffer;                                      // +0x100
    CUtlVectorFixedGrowable<ParserToken_t, 8> m_vecPeekTokens;  // +0x108
    ParserToken_t m_LastToken;                                  // +0x260
    int m_nCurrentLine;                                         // +0x288
    CUtlString m_sDebugName;                                    // +0x290
    CUtlVector<ParserContextFrame_t> m_vecContextStack;         // +0x298
    bool m_bSkipComments;                                       // +0x2B0
    bool m_bAllowStrings;                                       // +0x2B1
    bool m_bAllowEscape;                                        // +0x2B2
    bool m_bTrackLines;                                         // +0x2B3
    CUtlBuffer m_ScratchBuffer;                                 // +0x2B8

    void ResetInternal();
    void SetBuffer(CUtlBuffer* pBuf) {
        m_nCurrentLine = 0;
        m_pBuffer = pBuf;
        m_pBuffer->SeekGet(CUtlBuffer::SEEK_HEAD, 0);
        m_nCurrentLine = 1;
    }
    void InitFromBuffer(CUtlBuffer* pBuf, const char* pszDebugName) {
        m_bSkipComments = true;
        m_bAllowStrings = true;
        m_bAllowEscape = true;
        m_bTrackLines = true;
        CharacterSetBuild(&m_CharDelimiters, " \t\n\r");
        m_nCurrentLine = 0;
        m_pBuffer = pBuf;
        pBuf->SeekGet(CUtlBuffer::SEEK_HEAD, 0);
        m_nCurrentLine = 1;
        m_sDebugName = pszDebugName;
    }
    void InitFromString(const char* pszText, const char* pszDebugName); // src: client.dll:0xc1eae0
};
static_assert(offsetof(CUtlTextParserLayout, m_pBuffer) == 0x100, "m_pBuffer");
static_assert(offsetof(CUtlTextParserLayout, m_nCurrentLine) == 0x288, "m_nCurrentLine");
static_assert(offsetof(CUtlTextParserLayout, m_sDebugName) == 0x290, "m_sDebugName");
static_assert(offsetof(CUtlTextParserLayout, m_bSkipComments) == 0x2B0, "m_bSkipComments");
static_assert(offsetof(CUtlTextParserLayout, m_ScratchBuffer) == 0x2B8, "m_ScratchBuffer");
static_assert(sizeof(CUtlTextParserLayout) == 0x2F8, "CUtlTextParserLayout size");

// client.dll:0xc1eae0 (168 B)
void CUtlTextParserLayout::InitFromString(const char* pszText, const char* pszDebugName) {
    int nLen = static_cast<int>(strlen(pszText));
    m_ScratchBuffer.SetExternalBuffer(
        const_cast<char*>(pszText),
        nLen + 1,
        nLen + 1,
        CUtlBuffer::TEXT_BUFFER | CUtlBuffer::READ_ONLY);
    InitFromBuffer(&m_ScratchBuffer, pszDebugName);
}
