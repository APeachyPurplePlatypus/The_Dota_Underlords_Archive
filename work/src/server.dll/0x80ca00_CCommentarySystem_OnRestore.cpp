// src: public SDK commentarysystem.cpp CCommentarySystem::OnRestore (same body); RTTI vtable of CCommentarySystem slot 32.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_commentary_system.h"
#include "../../include/source2/server_gamedll_convar_accessor.h"

// server.dll:0x80ca00
void CCommentarySystem::OnRestore() {
    g_pCVarServerAccessor->RemoveGlobalChangeCallback(CV_GlobalChange_Commentary);

    if (!g_bInCommentaryMode)
        return;

    // Set any convars that have already been changed by the commentary before the save
    for (int i = 0; i < m_SavedModifications.Count(); i++) {
        ConVar* pConVar = g_pCVarServerAccessor->FindVar(m_SavedModifications[i].m_szName);
        if (pConVar)
            reinterpret_cast<CCommentaryCheatConVar*>(pConVar)->m_Setter.SetValue(m_SavedModifications[i].m_szCommentaryValue);
    }

    // Install the global cvar callback
    g_pCVarServerAccessor->InstallGlobalChangeCallback(CV_GlobalChange_Commentary);
}
