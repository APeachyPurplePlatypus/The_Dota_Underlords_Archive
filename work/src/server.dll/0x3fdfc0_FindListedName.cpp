// src: called with an entity's name and the text of two console variables (server.dll:0x3fe148)
// server.dll:0x3fdfc0 (344 B): does a name contain one of the words of a blank-separated list? guess: names
#include <stddef.h>
#include <string.h>

__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch);

#define MIN(a, b) (((a) < (b)) ? (a) : (b)) // public SDK basetypes.h

static inline bool IsSpace(int c) {
    switch (c) {
    case ' ':
    case '\t':
    case '\n':
    case '\v':
    case '\f':
    case '\r':
        return true;
    default:
        return false;
    }
}

// server.dll:0x3fdfc0
const char* FindListedWord(const char* pszName, const char* pszList) {
    while (*pszList) {
        while (*pszList && IsSpace(*pszList))
            ++pszList;

        const char* pszEnd = pszList;
        while (*pszEnd && !IsSpace(*pszEnd))
            ++pszEnd;

        char szWord[128];
        int nLength = MIN(pszEnd - pszList, sizeof(szWord) - 1);
        if (nLength > 0) {
            memcpy(szWord, pszList, nLength);
            szWord[nLength] = 0;
            if (const char* pszFound = V_stristr_fast(pszName, szWord))
                return pszFound;
        }
        pszList = pszEnd;
    }
    return nullptr;
}
