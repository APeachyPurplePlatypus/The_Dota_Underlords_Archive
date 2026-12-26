// src: client.dll:0xaf55a0 (chain 300 B, 4 chunks) and client.dll:0xaf56d0 (388 B): the token
//      readers behind the panorama event-argument parsers (0xaf4490..0xaf4c80 call 0xaf55a0,
//      which tail-calls 0xaf56d0 for a quoted argument); real names unknown.
//      imp:tier0.dll!_V_strncpy, V_StrTrim; CUtlBuffer::EnsureCapacity (client.dll:0xc109d0)
// Area recipe: tier1/panorama (14.29.30037, --profile valve, /fp:fast).
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#include "../../include/source2/tier1/utlbuffer.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen); // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) void V_StrTrim(char* pStr);                                 // src: imp:tier0.dll!V_StrTrim

namespace panorama {

static bool IsEventArgWhitespace(char c)
{
    switch (c) {
    case '\t': case '\n': case '\v': case '\f': case '\r': case ' ':
        return true;
    }
    return false;
}

static const char* SkipEventArgWhitespace(const char* psz)
{
    while (IsEventArgWhitespace(*psz))
        ++psz;
    return psz;
}

bool FUN_af56d0(CUtlBuffer& buf, const char* pszText, const char** ppEnd);

// client.dll:0xaf55a0 - copies the next comma-separated event argument (nested parentheses
// kept together) into buf, trimmed, and returns the position after the separator in *ppEnd.
bool FUN_af55a0(CUtlBuffer& buf, const char* pszText, const char** ppEnd)
{
    pszText = SkipEventArgWhitespace(pszText);
    if (*pszText == '\'')
        return FUN_af56d0(buf, pszText, ppEnd);

    int nLen = 0;
    int nDepth = 0;
    for (; pszText[nLen] != '\0'; ++nLen) {
        if (pszText[nLen] == '(')
            ++nDepth;
        if (pszText[nLen] == ')') {
            if (nDepth <= 0)
                break;
            --nDepth;
        }
        if (nDepth == 0 && pszText[nLen] == ',')
            break;
    }

    int nSize = nLen + 1;
    buf.EnsureCapacity(nSize);
    char* pszOut = (char*)buf.Base();
    _V_strncpy(pszOut, pszText, nSize);
    pszOut[nLen] = '\0';
    V_StrTrim(pszOut);
    if (pszText[nLen] == ',')
        *ppEnd = pszText + nSize;
    else
        *ppEnd = pszText + nLen;
    return true;
}

// client.dll:0xaf56d0 - quoted argument: 'text' with \' and \\ escapes, followed by optional
// whitespace and the end of the string, ')' or ','; the unescaped text goes into buf.
bool FUN_af56d0(CUtlBuffer& buf, const char* pszText, const char** ppEnd)
{
    if (*pszText != '\'')
        return false;
    ++pszText;

    int nLen = 0;
    while (pszText[nLen] != '\0') {
        if (pszText[nLen] == '\\') {
            if (pszText[nLen + 1] != '\'' && pszText[nLen + 1] != '\\')
                return false;
            nLen += 2;
        } else {
            if (pszText[nLen] == '\'')
                break;
            nLen += 1;
        }
    }
    if (pszText[nLen] != '\'')
        return false;

    int nEnd = nLen + 1;
    while (IsEventArgWhitespace(pszText[nEnd]))
        ++nEnd;
    const char* pszEnd = pszText + nEnd;
    if (*pszEnd != '\0' && *pszEnd != ')' && *pszEnd != ',')
        return false;

    buf.EnsureCapacity(nLen + 1);
    char* pszOut = (char*)buf.Base();
    memcpy(pszOut, pszText, nLen);
    pszOut[nLen] = '\0';

    const char* pszSrc = pszOut;
    char* pszDst = pszOut;
    while (*pszSrc) {
        if (*pszSrc == '\\') {
            ++pszSrc;
            if (*pszSrc == '\0')
                break;
        }
        *pszDst++ = *pszSrc++;
    }
    *pszDst = '\0';

    if (*pszEnd == ',')
        pszEnd = pszText + (nEnd + 1);
    *ppEnd = pszEnd;
    return true;
}

} // namespace panorama
