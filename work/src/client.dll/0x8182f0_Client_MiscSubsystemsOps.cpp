// src: RTTI (.?AVCBoundedCvar_Predict@@, .?AV?$CConCommandMemberAccessor@VCFPSStats@@@@,
//            in client.dll)
//      disasm client.dll:0x8182f0, 0x818310, 0x188e20 (3 unchained fns, 66 B)
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_misc_subsystems_ops.h"

// client.dll:0x8182f0 (19 B, exact-refs)
int32_t CBoundedCvar_Predict::GetInt() {
    return static_cast<int32_t>(GetFloat());
}

// client.dll:0x818310 (20 B, exact-refs)
bool CBoundedCvar_Predict::GetBool() {
    return GetInt() != 0;
}

// client.dll:0x188e20 (27 B, exact-refs)
template <>
int32_t CClientConCommandCompletionOps<CFPSStats>::CommandCompletionCallback(
    const char* pszPartial,
    CConCommandCompletionList& commands) {
    (m_pOwner->*m_pfnCompletion)(pszPartial, commands);
    return commands.m_nCount;
}
