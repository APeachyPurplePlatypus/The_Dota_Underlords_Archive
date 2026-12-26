// src: host.dll:0x2890b0, 0x2891a0, 0x289250 (CKV3TextParserV2::Error, CKV3TextParserV2::SetError, LookupKV3FlagByName, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 KeyValues3 v2 text parser error formatting and flag lookup helpers.

#include "kv3_textparser_common.h"

void CKV3TextParserV2::SetError(const char* pszText) {
    m_bSuccess = false;
    if (m_pError) {
        m_pError->Append(pszText);
        m_pError->Append("\n");
    }
}

void CKV3TextParserV2::Error(const char* pszMsg) {
    CParserToken tok;
    if (m_Lexer.PeekTokenText(0, &tok)) {
        SetError(CFmtStrN256("Line %d at \"%s\": %s", m_Lexer.GetCurrentLine(), tok.GetString(), pszMsg).Access());
    } else {
        SetError(CFmtStrN256("Line %d: %s", m_Lexer.GetCurrentLine(), pszMsg).Access());
    }
}

uint16_t LookupKV3FlagByName(const char* pszName) {
    if (V_stricmp_fast(pszName, "resource") == 0) {
        return 1;
    }
    return 0;
}
