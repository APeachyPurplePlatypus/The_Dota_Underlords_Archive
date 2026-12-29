// server.dll:0xb64910, client.dll:0xab1060 (850 B)
// src: str "\\u must be followed by exactly 4 hex digits", "Invalid code point \\u%04x",
//      "Unsupported escape character '\\%c'", "Line %d at \"%s\": %s", "Line %d: %s";
//      declared in source2/tier1/kv3_json_parser.h (CKV3JSONParser::UnescapeString).
// Canonical tier1 recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include
#include "source2/tier1/kv3_json_parser.h"

int Q_UChar32ToUTF8(uint32_t uVal, char* pUTF8Out); // src: public Source SDK 2013 tier1/strtools_unicode.cpp (server.dll:0xbfd2e0)

// server.dll:0xb648d0, expanded at server.dll:0xb64c25
void CKV3JSONParser::SetError(const char* pszText) {
    m_bSuccess = false;
    if (m_pError) {
        m_pError->Append(pszText);
        m_pError->Append("\n");
    }
}

static bool IsHexDigit(char c) {
    return (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f') || (c >= '0' && c <= '9');
}

bool CKV3JSONParser::UnescapeString(CParserToken* pToken, CBufferString* pOut) {
    struct EscapePair_t {
        char chEscaped;
        char chUnescaped;
    };
    const EscapePair_t escapeTable[8] = {
        { '"', '"' },
        { '\\', '\\' },
        { '/', '/' },
        { 'b', '\b' },
        { 'f', '\f' },
        { 'n', '\n' },
        { 'r', '\r' },
        { 't', '\t' },
    };

    const char* pStart = pToken->m_pStart;
    const char* pEnd = pToken->m_pEnd;
    bool bEscaping = false;

    const char* p = pStart;
    while (p != pEnd) {
        char c = *p;
        if ((p == pStart || p == pEnd - 1) && c == '"') {
            ++p;
            continue;
        }

        if (!bEscaping) {
            ++p;
            if (c == '\\') {
                bEscaping = true;
            } else {
                pOut->AppendChar(c);
            }
            continue;
        }

        if (c == 'u') {
            ++p;
            if (p + 4 > pEnd || !IsHexDigit(p[0]) || !IsHexDigit(p[1]) || !IsHexDigit(p[2]) || !IsHexDigit(p[3])) {
                Error("\\u must be followed by exactly 4 hex digits");
                return false;
            }

            uint32_t uCodePoint = 0;
            for (int i = 0; i < 4; ++i) {
                char ch = p[i];
                uCodePoint <<= 4;
                if (ch >= '0' && ch <= '9') {
                    uCodePoint += ch - '0';
                } else if (ch >= 'a' && ch <= 'f') {
                    uCodePoint += ch - 'a' + 10;
                } else if (ch >= 'A' && ch <= 'F') {
                    uCodePoint += ch - 'A' + 10;
                }
            }

            char szUTF8[8];
            int nLen = Q_UChar32ToUTF8(uCodePoint, szUTF8);
            if (nLen < 0 || nLen > 4) {
                Error(CFmtStrN256("Invalid code point \\u%04x", uCodePoint).Access());
                return false;
            }
            szUTF8[nLen] = '\0';
            pOut->Append(szUTF8);
            p += 4;
        } else {
            bool bFound = false;
            for (const auto& esc : escapeTable) {
                if (c == esc.chEscaped) {
                    c = esc.chUnescaped;
                    bFound = true;
                    break;
                }
            }
            if (!bFound) {
                const char* pszMsg = CFmtStrN256("Unsupported escape character '\\%c'", c).Access();
                CParserToken tok;
                if (m_Lexer.PeekTokenText(0, &tok)) {
                    SetError(CFmtStrN256("Line %d at \"%s\": %s", m_Lexer.GetCurrentLine(), tok.GetString(), pszMsg).Access());
                } else {
                    SetError(CFmtStrN256("Line %d: %s", m_Lexer.GetCurrentLine(), pszMsg).Access());
                }
                return false;
            }
            ++p;
            pOut->AppendChar(c);
        }
        bEscaping = false;
    }

    return true;
}
