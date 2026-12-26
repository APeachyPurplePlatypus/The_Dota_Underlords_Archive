// src: RTTI (.?AVCEntFireAutoCompletionFunctor@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!g_pMemAlloc);
//      reads tier0_memalloc.h read-only.
// Reconstructed Source 2 server CEntFireAutoCompletionFunctor method (1 RVA / 232 B):
//   QueueEntityInput (0x7db720, 232 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_entfire_autocomp.h"

// server.dll:0x7db720 (232 B)
void CEntFireAutoCompletionFunctor::QueueEntityInput(const char* pszTarget, const char* pszAction, CEntFireVariant param,
                                                     float flDelay, void* pActivator, void* pCaller) {
    CEntFireVariant localParam;
    localParam.m_nType = 0;
    localParam.m_nFlags = 0;
    Server_EntFireCopyVariant(&param, &localParam);
    g_pEntFireEntitySystem->QueueEvent(7, pszTarget, pszAction, pActivator, pCaller, &localParam, flDelay, 0);
}
