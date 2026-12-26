// src: str "maps/%s_commentary.txt"; public Source SDK game/server/commentarysystem.cpp (CommentaryChanged, the change callback of the convar
//      "commentary", and CCommentarySystem::SetCommentaryMode).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_commentary_system.h"
#include "source2/server_convar_ref.h"

inline void CCommentarySystem::SetCommentaryMode(bool bCommentaryMode)
{
    g_bInCommentaryMode = bCommentaryMode;

    char szFileName[512];
    V_snprintf(szFileName, sizeof(szFileName), "maps/%s_commentary.txt", gpGlobals->m_pszMapName);
    if (g_pCommentaryFileSys->m_BaseFileSystem.FileExists(szFileName, nullptr)) {
        g_CommentaryAvailableConVar.SetValue(1);
        if (g_pCommentaryFirstrunConVar->m_nValue != 0) {
            g_bInCommentaryMode = true;
        }
    } else {
        g_bInCommentaryMode = false;
        g_CommentaryAvailableConVar.SetValue(0);
    }

    if (g_bInCommentaryMode) {
        CCommentaryCheatConVar* pCheats = g_pSvCheatsConVar;
        m_bCheatState = (pCheats->m_pParent->m_nValue != 0);
        pCheats->m_Setter.SetValueInt(1);
    }

    if (g_bInCommentaryMode) {
        m_bCommentaryEnabledMidGame = true;
        InitCommentary();
    } else {
        ShutDownCommentary();
    }
}

// server.dll:0x80d2c0 (292 B)
void CommentaryChanged(IConVar* pConVar, const char* pOldString, float flOldValue)
{
    ConVarRef var(pConVar);
    if (var.GetBool() != g_bInCommentaryMode && g_pCommentarySystem) {
        g_pCommentarySystem->SetCommentaryMode(var.GetBool());
    }
}
