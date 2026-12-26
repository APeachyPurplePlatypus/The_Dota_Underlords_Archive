// server.dll:0xb63ea0, client.dll:0xab05f0 (509 B)
// src: str "Expected '['", "Expected ',' or '%s'", "Expected value or ']'"; the same function for the text format is
//      client.dll/0xab4810_CKV3TextParserV2_ParseArray.cpp
#include "source2/tier1/kv3_json_parser.h"

// server.dll:0xb648d0, expanded at server.dll:0xb64061
void CKV3JSONParser::SetError(const char* pszText) {
    m_bSuccess = false;
    if (m_pError) {
        m_pError->Append(pszText);
        m_pError->Append("\n");
    }
}

bool CKV3JSONParser::ParseArray(KeyValues3* pValue) {
    KeyValues3ArrayEx* pTarget = static_cast<KeyValues3ArrayEx*>(pValue);
    if (!m_Lexer.ConsumeToken("[", false)) {
        Error("Expected '['");
        return false;
    }
    pTarget->SetArrayLength(0, 1);
    int nIndex = 0;
    while (!m_Lexer.ConsumeToken("]", false)) {
        pTarget->SetArrayLength(nIndex + 1, 1);
        if (!ParseValue(pTarget->GetArrayElementChecked(nIndex))) {
            CParserToken token;
            if (m_Lexer.PeekTokenText(0, &token)) {
                SetError(CFmtStrN256("Line %d at \"%s\": %s", m_Lexer.GetCurrentLine(), token.GetString(), "Expected value or ']'").Access());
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
