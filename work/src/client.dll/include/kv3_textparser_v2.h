#pragma once
// src: kv3lib/kv3text_parser.cpp (host.dll:0x287970 CKV3TextParserV2; shared with server.dll and client.dll)
// Own class header for the KV3 v2 text parser with the member functions this module defines.
// Layout is the one asserted in work/include/source2/tier1/kv3_textparser.h (frozen); the frozen file's data-only
// CKV3TextParserV2 is renamed on include so this full class can carry the methods.

#define CKV3TextParserV2 CKV3TextParserV2DataOnly
#include "source2/tier1/tier1_kv3_textparser.h"
#undef CKV3TextParserV2

class CKV3TextParserV2 {
public:
    bool m_bSuccess;                 // +0x000
    CUtlTextParserV1 m_Lexer;        // +0x008
    KeyValues3* m_pRoot;             // +0x300
    CUtlStringAppendKV3* m_pError;   // +0x308
    CUtlBuffer* m_pBuffer;           // +0x310
    KV3ID_t m_FormatID;              // +0x318
    CUtlStringKV3 m_sFormatName;     // +0x328

    void SetError(const char* pszText) {
        m_bSuccess = false;
        if (m_pError) {
            m_pError->Append(pszText);
            m_pError->Append("\n");
        }
    }

    void Error(const char* pszMsg);                       // src: client.dll:0xab0f30
    bool ParseValue(KeyValues3* pTarget);                 // src: client.dll:0xab53f0
    bool ParseArray(KeyValues3ArrayEx* pTarget);          // src: client.dll:0xab4810
};
static_assert(offsetof(CKV3TextParserV2, m_pRoot) == 0x300, "CKV3TextParserV2::m_pRoot");
static_assert(offsetof(CKV3TextParserV2, m_pError) == 0x308, "CKV3TextParserV2::m_pError");
