// src: RTTI (.?AVCGameDLL_ConVarAccessor@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x846290 (218 B).
// Reconstructed Source 2 server CGameDLL_ConVarAccessor method (1 RVA / 218 B):
//   RegisterConCommandBase (0x846290, 218 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_gamedll_convar_accessor.h"

// server.dll:0x846290 (218 B)
bool CGameDLL_ConVarAccessor::RegisterConCommandBase(CGameDLLConCommandBase* pVar) {
    bool bIsReplicated = pVar->IsFlagSet(0x2000);
    void* pDefaultCallback = nullptr;
    if (bIsReplicated && !pVar->IsCommand()) {
        pDefaultCallback = Server_GetDefaultConVarCallback(pVar);
    }
    g_pCVarServerAccessor->RegisterConCommand(pVar);
    void* pRegistered = g_pCVarServerAccessor->FindRegisteredCallback(pVar->GetName());
    if (pRegistered) {
        if (!pVar->IsCommand()) {
            pVar->m_CallbackLink.InstallCallback(pRegistered);
        }
    } else if (bIsReplicated && pDefaultCallback) {
        if (!pVar->IsCommand()) {
            pVar->m_CallbackLink.InstallCallback(pDefaultCallback);
        }
    }
    return true;
}
