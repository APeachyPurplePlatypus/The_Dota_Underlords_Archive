// src: kv3lib/kv3text_parser.cpp (client.dll:0xab4810, CKV3TextParserV2::ParseArray, 509 B in 4 chunks)
// str "Expected '['" @ 0xcb8b38, "Expected ',' or '%s'" @ 0xcb8b20, "Expected value or ']'" @ 0xcb8b48
#include "include/kv3_textparser_v2.h"

bool CKV3TextParserV2::ParseArray(KeyValues3ArrayEx* pTarget) {
    if (!m_Lexer.ConsumeToken("[", false)) {
        Error("Expected '['");
        return false;
    }
    pTarget->SetArrayLength(0, 1);
    int nIndex = 0;
    while (!m_Lexer.ConsumeToken("]", false)) {
        pTarget->SetArrayLength(nIndex + 1, 1);
        KeyValues3ArrayEx* pElem = pTarget->GetArrayElementChecked(nIndex);
        if (!ParseValue(pElem)) {
            CParserToken tok;
            if (m_Lexer.PeekTokenText(0, &tok)) {
                SetError(CFmtStrN256("Line %d at \"%s\": %s", m_Lexer.GetCurrentLine(), tok.GetString(), "Expected value or ']'").Access());
            } else {
                SetError(CFmtStrN256("Line %d: %s", m_Lexer.GetCurrentLine(), "Expected value or ']'").Access());
            }
            return false;
        }
        if (!m_Lexer.ConsumeToken(",", false) && !m_Lexer.PeekToken(0, "]", false)) {
            Error(CFmtStrN256("Expected ',' or '%s'", "]").Access());
            return false;
        }
        ++nIndex;
    }
    return true;
}
