#pragma once
// src: Source SDK public/tier1/strtools.h (V_isspace inline, switch form)
//      imp:tier0.dll!_V_strnicmp_fast, imp:tier0.dll!_V_strcspn, imp:tier0.dll!_V_strncpy

#include <stddef.h>

extern "C" __declspec(dllimport) size_t _V_strcspn(const char* pszString, const char* pszCharSet); // src: imp:tier0.dll!_V_strcspn
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen);   // src: imp:tier0.dll!_V_strncpy

// The standard white-space characters: space, tab, carriage-return, newline, vertical tab and form-feed.
inline bool V_isspace(int c) {
    switch (c) {
    case ' ':
    case 9:
    case '\r':
    case '\n':
    case 11:
    case '\f':
        return true;
    default:
        return false;
    }
}
