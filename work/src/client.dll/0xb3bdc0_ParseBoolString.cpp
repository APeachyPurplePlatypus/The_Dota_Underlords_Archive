// src: str "true", "false"
#include <stdint.h>

extern "C" __declspec(dllimport) int __cdecl V_stricmp_fast(const char* s1, const char* s2);

bool ParseBoolString(const char* pszValue, bool* pbOut) {
    *pbOut = false;
    if (V_stricmp_fast(pszValue, "true") == 0) {
        *pbOut = true;
    } else if (V_stricmp_fast(pszValue, "false") == 0) {
        *pbOut = false;
    } else {
        return false;
    }
    return true;
}
