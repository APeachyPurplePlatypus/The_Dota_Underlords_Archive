// src: str "%s=%c" @ 0xcc08a8 (client.dll:0xb0f8c0); imp:tier0.dll!_V_strnicmp_fast, imp:tier0.dll!_V_strncpy
// Panorama label markup helper: finds `name=<quote>value<quote>` inside one tag (stops at an unquoted '>')
// and copies the value out. Only caller is the label markup parser at client.dll:0xb10d10; real name unknown.
// Panorama area recipe: 14.29.30037 valve /fp:fast.
#include <string.h>

#include "include/w162_fmtstr.h"

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

extern "C" __declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: imp:tier0.dll!_V_strnicmp_fast
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy

// client.dll:0xb0f8c0
bool FUN_00b0f8c0(const char* pchTag, const char* pchAttribute, char chQuote, char* pchValue, int cchValue)
{
    CFmtStr strAttr("%s=%c", pchAttribute, chQuote);
    int nAttrLen = (int)strlen(strAttr);

    bool bInQuotes = false;
    for (const char* pch = pchTag; *pch; ++pch) {
        if (!bInQuotes && *pch == '>')
            break;

        if (*pch == '"') {
            bInQuotes = !bInQuotes;
        } else if (!bInQuotes && _V_strnicmp_fast(pch, strAttr, nAttrLen) == 0) {
            const char* pchStart = pch + strAttr.Length();
            const char* pchEnd = strchr(pchStart, chQuote);
            if (!pchEnd || pchEnd == pchStart)
                return false;
            _V_strncpy(pchValue, pchStart, MIN(pchEnd - pchStart + 1, cchValue));
            return true;
        }
    }
    return false;
}
