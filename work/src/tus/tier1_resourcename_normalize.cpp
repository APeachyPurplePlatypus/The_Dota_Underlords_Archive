// src: public/resourcefile/resourcename.h, tier1/resourcename.cpp
//      server.dll:0xbcf950..0xbcfbf6, client.dll:0xbf1700..0xbf19a6 (FixupResourceName, 678 B x2/3, 5 chunks)
// Reconstructed Source 2 Translation Unit: tier1/resourcename.cpp path normalization.
// Recipe: tier1 area, 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include <string.h>

#include "../../include/source2/tier0/bufferstring.h"

extern "C" {
__declspec(dllimport) bool V_IsAbsolutePath(const char* pStr);                 // src: imp:tier0.dll!V_IsAbsolutePath
__declspec(dllimport) const char* V_GetFileExtension(const char* path);        // src: imp:tier0.dll!V_GetFileExtension
__declspec(dllimport) bool V_RemoveDotSlashes(char* pFilename, char separator); // src: imp:tier0.dll!V_RemoveDotSlashes
__declspec(dllimport) void Warning(const char* pMsg, ...);                     // src: imp:tier0.dll!Warning
}

// src: server.dll:0xbcf950, client.dll:0xbf1700 (678 B, 5 chunks)
bool FixupResourceName(CBufferString& sResourceName) {
    if (sResourceName.Length() == 0) {
        return true;
    }

    if (V_IsAbsolutePath(sResourceName.Get()) || sResourceName.Get()[0] == '/') {
        Warning("FixupResourceName: Illegal full path passed in (\"%s\")!\n", sResourceName.Get());
        sResourceName.Clear();
        return false;
    }

    const char* pszExt = V_GetFileExtension(sResourceName.Get());
    if (!pszExt) {
        Warning("FixupResourceName: Illegal path, missing extension passed in (\"%s\")!\n", sResourceName.Get());
        sResourceName.Clear();
        return false;
    }

    const char* pSrc = sResourceName.Get();
    int nLen = sResourceName.Length();
    const char* pDot = pszExt - 1;

    char szOut[260];
    int nOut = 0;
    bool bRemoveDotSlashes = false;
    int nLastChar = 0;

    for (int i = 0; i < nLen; ++i) {
        int ch = pSrc[i];
        if (static_cast<unsigned int>(ch - 'A') <= ('Z' - 'A')) {
            ch += 'a' - 'A';
        }
        char c = static_cast<char>(ch);
        if (c == '\\' || c == '/') {
            c = '/';
            if (nLastChar == '/') {
                continue;
            }
        }
        bRemoveDotSlashes |= ((c == '.' || c == ':') && (pSrc + i) < pDot);
        szOut[nOut++] = c;
        nLastChar = c;
    }

    szOut[nOut] = '\0';
    if (bRemoveDotSlashes) {
        V_RemoveDotSlashes(szOut, '/');
        nOut = static_cast<int>(strlen(szOut));
    }

    sResourceName.Set(szOut, nOut, false);
    return true;
}
