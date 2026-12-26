// src: RTTI (.?AVCToggleOperator@RR@@, .?AVCApplyContextOperator@RR@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!V_atoi, tier0.dll!V_snprintf, tier0.dll!_V_strncpy);
//      str ("%d").
// Reconstructed Source 2 server Response Rules operator methods (2 RVAs / 121 B):
//   RR::CApplyContextOperator::Apply (0x7ae8c0, 47 B),
//   RR::CToggleOperator::Apply (0x7ae9d0, 74 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_rr_toggle_apply_operators.h"

namespace RR {

// server.dll:0x7ae8c0 (47 B)
bool CApplyContextOperator::Apply(const char* pszCurrentValue, const char* pszOperand, char* pOutBuf, int nOutBufSize) {
    (void)pszCurrentValue;
    if (pszOperand) {
        _V_strncpy(pOutBuf, pszOperand, nOutBufSize);
        return true;
    }
    pOutBuf[0] = '\0';
    return true;
}

// server.dll:0x7ae9d0 (74 B)
bool CToggleOperator::Apply(const char* pszCurrentValue, const char* pszOperand, char* pOutBuf, int nOutBufSize) {
    (void)pszOperand;
    int nVal = pszCurrentValue ? V_atoi(pszCurrentValue) : 0;
    V_snprintf(pOutBuf, nOutBufSize, "%d", (nVal == 0) ? 1 : 0);
    return true;
}

} // namespace RR
