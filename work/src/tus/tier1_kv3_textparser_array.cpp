// src: kv3lib/kv3text_parser.cpp (host.dll:0x286360..0x286573, server.dll:0xb68560, client.dll:0xab5e60;
//      CKV3TextParser::ParseArray, 531B x3, 5 chunks x3 = 15 rows).
// Reconstructed Source 2 Translation Unit: CKV3TextParser::ParseArray.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/tier1/tier1_kv3_textparser.h"

bool CKV3TextParser::ParseArray(KeyValues3ArrayEx* pTarget) { // src: host.dll:0x286360 (531B x3, 5 chunks)
    const char* pszEndToken;
    if (m_Lexer.ConsumeToken("[", false)) {
        pszEndToken = "]";
    } else if (m_Lexer.ConsumeToken("(", false)) {
        pszEndToken = ")";
    } else {
        Error("Expected '[' or '('");
        return false;
    }

    pTarget->SetArrayLength(0, 1);
    int nIndex = 0;
    while (!m_Lexer.ConsumeToken(pszEndToken, false)) {
        pTarget->SetArrayLength(nIndex + 1, 1);
        KeyValues3ArrayEx* pElem = pTarget->GetArrayElementChecked(nIndex);
        if (!ParseMemberValue(pElem)) {
            CParserToken tok;
            if (m_Lexer.PeekTokenText(0, &tok)) {
                SetError(CFmtStrN256("Line %d at \"%s\": %s", m_Lexer.GetCurrentLine(), tok.GetString(), "Expected value or ']'").Access());
            } else {
                SetError(CFmtStrN256("Line %d: %s", m_Lexer.GetCurrentLine(), "Expected value or ']'").Access());
            }
            return false;
        }
        if (!m_Lexer.ConsumeToken(",", false) && !m_Lexer.PeekToken(0, pszEndToken, false)) {
            Error(CFmtStrN256("Expected ',' or '%s'", pszEndToken).Access());
            return false;
        }
        ++nIndex;
    }
    return true;
}
