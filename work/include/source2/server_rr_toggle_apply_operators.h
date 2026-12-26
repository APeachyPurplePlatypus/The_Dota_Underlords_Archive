#pragma once
// src: RTTI (.?AVCToggleOperator@RR@@, .?AVCApplyContextOperator@RR@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!V_atoi, tier0.dll!V_snprintf, tier0.dll!_V_strncpy);
//      str ("%d").
// Standalone Source 2 server Response Rules toggle & apply context operators header.

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) int V_atoi(const char* pStr);                                        // src: imp:tier0.dll!V_atoi
__declspec(dllimport) int V_snprintf(char* pDest, int maxLenInCharacters, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);          // src: imp:tier0.dll!_V_strncpy
}

namespace RR {

class CApplyContextOperator {
public:
    virtual bool Apply(const char* pszCurrentValue, const char* pszOperand, char* pOutBuf, int nOutBufSize); // server.dll:0x7ae8c0 (47 B)
};

class CToggleOperator {
public:
    virtual bool Apply(const char* pszCurrentValue, const char* pszOperand, char* pOutBuf, int nOutBufSize); // server.dll:0x7ae9d0 (74 B)
};

} // namespace RR
