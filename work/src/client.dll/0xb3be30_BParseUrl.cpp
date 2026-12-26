// src: client.dll:0xb3be30 (860 B; BParseUrl - name inferred from accepted url() syntax and schemes),
//      str "url" @ 0xcc3e94, "\"'" @ 0xcc3e98, "file://" @ 0xcc3ea0, "s2r://" @ 0xcc3ea8, "" @ 0xcc3eb0,
//      " )" @ 0xea2b68, "http://" @ 0xe48400, "https://" @ 0xe483b0;
//      imp:tier0.dll!_V_strnicmp_fast, _V_strcspn
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/utlstring.h"

extern "C" {
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: imp:tier0.dll!_V_strnicmp_fast
__declspec(dllimport) size_t _V_strcspn(const char* pszString, const char* pszCharSet); // src: imp:tier0.dll!_V_strcspn
}

namespace panorama {

static bool IsStyleWhitespace(char c) {
    switch (c) {
    case '\t': case '\n': case '\v': case '\f': case '\r': case ' ':
        return true;
    }
    return false;
}

static const char* SkipStyleWhitespaceInline(const char* psz) {
    while (IsStyleWhitespace(*psz)) {
        ++psz;
    }
    return psz;
}

// src: guess - BParseUrl (inferred from url() grammar and scheme checks at client.dll:0xb3be30)
bool BParseUrl(CUtlString* pOut, const char* pszText, const char** ppEnd) {
    pszText = SkipStyleWhitespaceInline(pszText);
    if (_V_strnicmp_fast("url", pszText, 3) != 0) {
        return false;
    }
    pszText += 3;
    pszText = SkipStyleWhitespaceInline(pszText);
    if (*pszText != '(') {
        return false;
    }
    const char* pAfterParen = SkipStyleWhitespaceInline(pszText + 1);
    bool bQuoted;
    if (*pAfterParen == '"' || *pAfterParen == '\'') {
        bQuoted = true;
        pszText = pAfterParen;
    } else {
        bQuoted = false;
    }
    ++pszText;
    pszText = SkipStyleWhitespaceInline(pszText);
    int nLen = static_cast<int>(_V_strcspn(pszText, bQuoted ? "\"'" : " )"));
    if (bQuoted) {
        char chEnd = pszText[nLen];
        if (chEnd != '"' && chEnd != '\'') {
            return false;
        }
    }
    if (static_cast<int>(strlen(pszText)) >= 7 &&
        (_V_strnicmp_fast("http://", pszText, 7) == 0 ||
         _V_strnicmp_fast("https://", pszText, 8) == 0 ||
         _V_strnicmp_fast("file://", pszText, 7) == 0 ||
         _V_strnicmp_fast("s2r://", pszText, 6) == 0)) {
        pOut->SetDirect(pszText, nLen);
        pOut->Append("");
    } else {
        CUtlString strPath;
        strPath.SetDirect(pszText, nLen);
        strPath.Append("");
        *pOut = "file://";
        *pOut += strPath;
    }
    const char* pAfter = SkipStyleWhitespaceInline(pszText + (bQuoted ? nLen + 1 : nLen));
    if (*pAfter != ')') {
        return false;
    }
    const char* const& pEnd = (++pAfter);
    if (ppEnd) {
        *ppEnd = pEnd;
    }
    return true;
}

} // namespace panorama
