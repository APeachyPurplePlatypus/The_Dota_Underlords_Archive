// src: host.dll:0x2a5600 (CParserToken::IsBool; str "true", "false"; 3-DLL shared across host.dll, server.dll, client.dll)
// Reconstructed Source 2 Translation Unit: tier1/utltextparser.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3_textparser.h"

static inline int ToLowerAscii(char c) {
    return (c >= 'A' && c <= 'Z') ? (c + 32) : c;
}

static inline bool TokenSpanEquals(const char* pStart, const char* pEnd, const char* pszExpected, bool bCaseSensitive) {
    if (!pStart || !pEnd || !pszExpected) {
        return false;
    }
    const char* pCur = pStart;
    while (pCur != pEnd) {
        char cExp = *pszExpected;
        if (!cExp) {
            return false;
        }
        char cTok = *pCur;
        if (bCaseSensitive) {
            if (cTok != cExp) {
                return false;
            }
        } else {
            if (ToLowerAscii(cTok) != ToLowerAscii(cExp)) {
                return false;
            }
        }
        ++pszExpected;
        ++pCur;
    }
    return *pszExpected == '\0';
}

bool CParserToken::IsBool() const { // src: host.dll:0x2a5600 (260B x3)
    return TokenSpanEquals(m_pStart, m_pEnd, "true", false) || TokenSpanEquals(m_pStart, m_pEnd, "false", false);
}
