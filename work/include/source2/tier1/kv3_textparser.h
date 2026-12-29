#pragma once
// src: host.dll:0x2888a0 (CKV3TextParserV2::ParseLiteral; 3-DLL shared across host.dll, server.dll, client.dll)
// Shared Source 2 Tier1 KV3 Text Parser V2 header.

#include <stddef.h>
#include <stdint.h>

#include "utlbuffer.h"
#include "utlvector.h"
#include "kv3.h"

#include "../tier0/bufferstring.h" // canonical tier0 CBufferString (i8c)

// Stack-backed CBufferString specialization inheriting canonical CBufferString for exact Purge() import mangling
template <int N>
class CBufferStringFixed : public CBufferString {
public:
    CBufferStringFixed() : CBufferString(N) {}

    const char* Get() const {
        if (static_cast<int>(m_nAllocatedSize) & 0x40000000) {
            return m_szString;
        }
        return (static_cast<int>(m_nAllocatedSize) & 0x3FFFFFFF) > 0 ? m_pString : "";
    }

private:
    char m_szFixedOverflow[N - 8];
};
static_assert(sizeof(CBufferStringFixed<128>) == 0x88, "CBufferStringFixed<128> size mismatch");

// src: public/tier1/fmtstr.h (verified in host.dll:0x2888a0)
struct CFmtStrN256 {
    virtual void InitQuietTruncation() {}
    bool m_bQuietTruncation;    // +0x08
    char m_szFormattedText[256]; // +0x09
    int m_nLength;              // +0x10C

    CFmtStrN256(const char* pszFormat, ...);
    const char* Access() const { return m_szFormattedText; }
};
static_assert(sizeof(CFmtStrN256) == 0x110, "CFmtStrN256 size mismatch");

// src: host.dll:0x2858f0..0x289276, 0x2a5000..0x2a6f00 (CParserToken, CParserContextFrame, CUtlTextParser, CKV3TextParserV2)
struct CParserToken {
    int m_nLine;          // +0x00 (src: host.dll:0x2a55f0 GetLine)
    char* m_pString;      // +0x08 (src: host.dll:0x2a5140 ~CParserToken frees via g_pMemAlloc)
    const char* m_pStart; // +0x10
    const char* m_pEnd;   // +0x18
    int m_nTokenType;     // +0x20 (initialized to -1 in host.dll:0x2a5000)
    int m_nFlags;         // +0x24

    CParserToken();  // src: host.dll:0x2a5000
    ~CParserToken(); // src: host.dll:0x2a5140
    const char* GetString();
    bool IsInteger();
    bool IsBool() const;                                                // src: host.dll:0x2a5600
    bool IsEqual(const char* pszOther, bool bCaseSensitive) const;      // src: host.dll:0x2a5710
    bool IsFloat() const;                                               // src: host.dll:0x2a57b0
    bool IsIdentifier(bool bAllowBoolKeywords, bool bAllowDots) const;  // src: host.dll:0x2a57f0
    bool IsQuotedString();
    bool IsMultiLineString();
    bool TryParseSpecialDouble(double* pOut);
    void UnescapeString(CBufferString* pOut);
    void CopyUnescaped(CBufferString* pOut) const;     // src: server.dll:0xbfa810 guess: name; 0xbfc570 with true
    void CopyWithoutEscapes(CBufferString* pOut) const; // src: server.dll:0xbfa830 guess: name; 0xbfc570 with false
    void CopyTo(CBufferString* pOut) const; // src: server.dll:0xbfa7c0, client.dll:0xc1e730 (guess: name; copies [m_pStart, m_pEnd))
    int GetLine();
};
static_assert(sizeof(CParserToken) == 0x28, "CParserToken size mismatch");

struct CParserContextFrame {
    CUtlStringKV3 m_sName; // +0x00
    int m_nLine;           // +0x08
};
static_assert(sizeof(CParserContextFrame) == 0x10, "CParserContextFrame size mismatch");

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

    CUtlBufferRawLayout(int growSize = 0, int initSize = 0, int nFlags = 0);
};
static_assert(sizeof(CUtlBufferRawLayout) == 0x40, "CUtlBufferRawLayout size mismatch");

struct CUtlTextParser {
    uint8_t m_CharDelimiters[256]; // +0x000 256-byte ASCII delimiter lookup table
    CUtlBuffer* m_pBuffer;         // +0x100
    CUtlVectorFixedGrowable<CParserToken, 8> m_vecPeekTokens; // +0x108
    CParserToken m_LastToken;      // +0x260
    int m_nCurrentLine;            // +0x288
    CUtlStringKV3 m_sDebugName;    // +0x290
    CUtlVector<CParserContextFrame> m_vecContextStack; // +0x298
    bool m_bSkipComments;          // +0x2B0
    bool m_bAllowStrings;          // +0x2B1
    bool m_bAllowEscape;           // +0x2B2
    bool m_bTrackLines;            // +0x2B3
    CUtlBuffer m_ScratchBuffer; // +0x2B8

    CUtlTextParser(CUtlBuffer* pBuf, const char* pszName); // src: host.dll:0x2a5020
    ~CUtlTextParser();                                     // src: host.dll:0x285a80
    void SetDelimiters(const char* pszDelims);
    bool ReadToken(CParserToken* pOut);
};
static_assert(offsetof(CUtlTextParser, m_LastToken) == 0x260, "CUtlTextParser::m_LastToken offset mismatch");
static_assert(offsetof(CUtlTextParser, m_ScratchBuffer) == 0x2B8, "CUtlTextParser::m_ScratchBuffer offset mismatch");
static_assert(sizeof(CUtlTextParser) == 0x2F8, "CUtlTextParser size mismatch");

class CKV3TextParserV2 {
public:
    bool m_bSuccess;             // +0x000
    CUtlTextParser m_Lexer;      // +0x008
    KeyValues3* m_pRoot;         // +0x300
    CUtlStringKV3* m_pError;     // +0x308
    CUtlBuffer* m_pBuffer;       // +0x310
    KV3ID_t m_FormatID;          // +0x318
    CUtlStringKV3 m_sFormatName; // +0x328

    CKV3TextParserV2(CUtlBuffer* pBuf, const char* pszName)
        : m_Lexer(pBuf, pszName)
        , m_FormatID(g_KV3ID_Null)
        , m_sFormatName() {
        m_Lexer.SetDelimiters("{}[]=, \t\n'\":|;");
    }

    void SetError(const char* pszText);
    void Error(const char* pszMsg);
    bool Parse(bool bSkipHeader);
    bool ParseLiteral(KeyValues3* pTarget);
};
static_assert(offsetof(CKV3TextParserV2, m_pRoot) == 0x300, "CKV3TextParserV2::m_pRoot offset mismatch");
static_assert(offsetof(CKV3TextParserV2, m_FormatID) == 0x318, "CKV3TextParserV2::m_FormatID offset mismatch");
static_assert(sizeof(CKV3TextParserV2) == 0x330, "CKV3TextParserV2 size mismatch");

bool LoadKV3FromTextString(KeyValues3* pKV, CUtlStringKV3* pError, const char* pszText, const char* pszName, const CKV3FormatInfo& dstFmt, const CKV3FormatInfo* pSrcFmt); // src: host.dll:0x287710
