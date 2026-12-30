// src: RTTI (.?AVCStylePropertyFont@panorama@@, client.dll:0xb4b8e0, 805 B, 3 chunks);
//      str "normal", "medium", "semi-bold", "bold", "black", "thin", "light", "italic", "condensed", "expanded";
//      imp:tier0.dll!_V_strncpy, V_StrTrim, V_stristr_fast; CUtlString::operator=(const char*) (0xbf6550).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/panorama_style_props2_p20.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
__declspec(dllimport) void V_StrTrim(char* pStr);                                   // src: imp:tier0.dll!V_StrTrim
}
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch); // src: imp:tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z

namespace panorama {

extern CStyleSymbol g_SymFontSize;    // src: client.dll:0x11231de
extern CStyleSymbol g_SymFontFamily;  // src: client.dll:0x1122336
extern CStyleSymbol g_SymFontWeight;  // src: client.dll:0x1122c3b
extern CStyleSymbol g_SymFontStyle;   // src: client.dll:0x1122c3e
extern CStyleSymbol g_SymFontStretch; // src: client.dll:0x1123142

bool BParseStyleFloat(float* pflValue, const char* pchText, const char** ppchEnd);    // src: client.dll:0xb3a290
bool BParsePixelLength(float* pOut, const char* pszText, const char** ppEnd);         // src: client.dll:0xb3a190
bool BParseLeadingFontQuote(const char* pszText, const char** ppEnd);                 // src: guess - skips leading quote on font-family (client.dll:0xb3c890)

// client.dll:0xb4b8e0 (805 B)
bool CStylePropertyFont::BSetFromString(CStyleSymbol symParsedName, const char* pchString) {
    if (symParsedName == g_SymFontSize) {
        bool bParsed = false;
        if (BParseStyleFloat(&m_flFontSize, pchString, nullptr) ||
            BParsePixelLength(&m_flFontSize, pchString, nullptr)) {
            bParsed = true;
        }
        return bParsed;
    } else if (symParsedName == g_SymFontFamily) {
        char szFontFamily[512] = {};
        pchString = SkipStyleWhitespace(pchString);
        BParseLeadingFontQuote(pchString, &pchString);
        _V_strncpy(szFontFamily, pchString, sizeof(szFontFamily));
        int nLen = static_cast<int>(strlen(szFontFamily));
        if (nLen > 1 && (szFontFamily[nLen - 1] == '\'' || szFontFamily[nLen - 1] == '"')) {
            szFontFamily[nLen - 1] = '\0';
        }
        V_StrTrim(szFontFamily);
        m_strFontFamily = szFontFamily;
        if (!m_strFontFamily.IsEmpty()) {
            return true;
        }
    } else if (symParsedName == g_SymFontWeight) {
        if (V_stristr_fast(pchString, "normal")) {
            m_eFontWeight = 0;
        } else if (V_stristr_fast(pchString, "medium")) {
            m_eFontWeight = 1;
        } else if (V_stristr_fast(pchString, "semi-bold")) {
            m_eFontWeight = 6;
        } else if (V_stristr_fast(pchString, "bold")) {
            m_eFontWeight = 2;
        } else if (V_stristr_fast(pchString, "black")) {
            m_eFontWeight = 3;
        } else if (V_stristr_fast(pchString, "thin")) {
            m_eFontWeight = 4;
        } else if (V_stristr_fast(pchString, "light")) {
            m_eFontWeight = 5;
        }
        if (m_eFontWeight != -1) {
            return true;
        }
    } else if (symParsedName == g_SymFontStyle) {
        if (V_stristr_fast(pchString, "normal")) {
            m_eFontStyle = 0;
        } else if (V_stristr_fast(pchString, "italic")) {
            m_eFontStyle = 2;
        }
        if (m_eFontStyle != -1) {
            return true;
        }
    } else if (symParsedName == g_SymFontStretch) {
        if (V_stristr_fast(pchString, "normal")) {
            m_eFontVariant = 0;
        } else if (V_stristr_fast(pchString, "condensed")) {
            m_eFontVariant = 1;
        } else if (V_stristr_fast(pchString, "expanded")) {
            m_eFontVariant = 2;
        }
        if (m_eFontVariant != -1) {
            return true;
        }
    }
    return false;
}

} // namespace panorama
