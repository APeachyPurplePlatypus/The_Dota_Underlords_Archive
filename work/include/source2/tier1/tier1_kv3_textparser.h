#pragma once
// src: kv3lib/kv3text_parser.cpp (host.dll:0x286360..0x286573, CKV3TextParser::ParseArray, 531B x3, 5 chunks);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 Tier1 header: KV3 V1 text parser companion (reuses read-only tier1/kv3_textparser.h).

#include <stddef.h>
#include <stdint.h>

#include "kv3_textparser.h"

struct CUtlStringAppendKV3 : public CUtlStringKV3 {
    void Append(const char* pszStr); // src: host.dll:0x2a14f0
};

struct KeyValues3ArrayEx : public KeyValues3 {
    void SetArrayLength(int nLen, uint8_t eDefaultTypeEx);   // src: host.dll:0x2822d0
    KeyValues3ArrayEx* GetArrayElementChecked(int nIndex);   // src: host.dll:0x27f060
};

struct CUtlTextParserV1 : public CUtlTextParser {
    using CUtlTextParser::CUtlTextParser;
    void Reset();                                                       // src: server.dll:0xbfc090
    bool ConsumeToken(const char* pszMatch, bool bCaseSensitive);       // src: host.dll:0x2a5a90
    bool PeekToken(int nIndex, const char* pszMatch, bool bCaseSensitive); // src: host.dll:0x2a5c70
    bool PeekTokenText(int nIndex, CParserToken* pOut);                 // src: host.dll:0x2a5ae0
    int GetCurrentLine() const;                                         // src: host.dll:0x2a55f0
};

// src: host.dll:0x286360..0x286573 (CKV3TextParser, distinct V1 layout with m_bIsV2 at +0x300)
class CKV3TextParser {
public:
    bool m_bSuccess;               // +0x000
    CUtlTextParserV1 m_Lexer;      // +0x008
    bool m_bIsV2;                  // +0x300
    KeyValues3ArrayEx* m_pRoot;    // +0x308
    CUtlStringAppendKV3* m_pError; // +0x310
    CUtlBuffer* m_pBuffer;         // +0x318

    void SetError(const char* pszText) {
        m_bSuccess = false;
        if (m_pError) {
            m_pError->Append(pszText);
            m_pError->Append("\n");
        }
    }

    void Error(const char* pszMsg);                 // src: host.dll:0x285cc0
    bool ParseMemberValue(KeyValues3ArrayEx* pTarget); // src: host.dll:0x286580
    bool ParseArray(KeyValues3ArrayEx* pTarget);    // src: host.dll:0x286360 (531B x3, 5 chunks)
};
static_assert(offsetof(CKV3TextParser, m_bIsV2) == 0x300, "CKV3TextParser::m_bIsV2");
static_assert(offsetof(CKV3TextParser, m_pRoot) == 0x308, "CKV3TextParser::m_pRoot");
static_assert(offsetof(CKV3TextParser, m_pError) == 0x310, "CKV3TextParser::m_pError");
