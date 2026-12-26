// src: RTTI (.?AVCIncrementOperator@RR@@, .?AVCDecrementOperator@RR@@ in server.dll, COL off=0x0);
//      str ("%d");
//      imp (tier0.dll!V_atoi, tier0.dll!V_snprintf);
//      disasm server.dll:0x7ae8f0 (109 B), 0x7ae960 (110 B).
// Reconstructed Source 2 server RR::CIncrementOperator & RR::CDecrementOperator methods (2 RVAs / 219 B):
//   CIncrementOperator::Evaluate (0x7ae8f0, 109 B), CDecrementOperator::Evaluate (0x7ae960, 110 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_rr_inc_dec_operators.h"

namespace RR {

// server.dll:0x7ae8f0 (109 B)
bool CIncrementOperator::Evaluate(const char* pszOldVal, const char* pszExpr, char* pOutBuf, int32_t nOutBufLen) {
    int32_t nBase = pszOldVal ? V_atoi(pszOldVal) : 0;
    int32_t nDelta = V_atoi(pszExpr + m_nPrefixLen);
    V_snprintf(pOutBuf, nOutBufLen, "%d", nBase + nDelta);
    return true;
}

// server.dll:0x7ae960 (110 B)
bool CDecrementOperator::Evaluate(const char* pszOldVal, const char* pszExpr, char* pOutBuf, int32_t nOutBufLen) {
    int32_t nBase = pszOldVal ? V_atoi(pszOldVal) : 0;
    int32_t nDelta = V_atoi(pszExpr + m_nPrefixLen);
    V_snprintf(pOutBuf, nOutBufLen, "%d", nBase - nDelta);
    return true;
}

} // namespace RR
