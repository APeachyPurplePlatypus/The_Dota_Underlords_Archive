#pragma once
// src: RTTI (.?AVCIncrementOperator@RR@@, .?AVCDecrementOperator@RR@@ in server.dll, COL off=0x0);
//      str ("%d");
//      imp (tier0.dll!V_atoi, tier0.dll!V_snprintf);
//      disasm server.dll:0x7ae8f0 (109 B), 0x7ae960 (110 B).
// Standalone Source 2 server RR::CIncrementOperator / RR::CDecrementOperator header.

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) int V_atoi(const char* pStr);
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}

namespace RR {

class CIncrementOperator {
public:
    virtual bool Evaluate(const char* pszOldVal, const char* pszExpr, char* pOutBuf, int32_t nOutBufLen); // server.dll:0x7ae8f0 (109 B)

    int32_t m_nPrefixLen; // +0x08
};
static_assert(offsetof(CIncrementOperator, m_nPrefixLen) == 0x08, "RR::CIncrementOperator::m_nPrefixLen");

class CDecrementOperator {
public:
    virtual bool Evaluate(const char* pszOldVal, const char* pszExpr, char* pOutBuf, int32_t nOutBufLen); // server.dll:0x7ae960 (110 B)

    int32_t m_nPrefixLen; // +0x08
};
static_assert(offsetof(CDecrementOperator, m_nPrefixLen) == 0x08, "RR::CDecrementOperator::m_nPrefixLen");

} // namespace RR
