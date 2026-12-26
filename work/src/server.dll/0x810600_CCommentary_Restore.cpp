// src: RTTI - CCommentary_SaveRestoreBlockHandler, server.dll:0x810600
#include "source2/server_commentary_saverestore.h"
#include "source2/server_commentary_system.h"

// src: guess - restore commentary state when the saved version is supported.
void CCommentary_SaveRestoreBlockHandler::Restore(CommentarySaveRestoreDetail::ICommentaryRestore* pRestore)
{
    if (!m_bDoLoad)
        return;

    pRestore->ReadData(&g_bInCommentaryMode, sizeof(g_bInCommentaryMode), 0);
    if (g_bInCommentaryMode)
        pRestore->ReadAll(g_pCommentarySystem, g_pCommentarySystem->GetDataDescMap());

    g_CommentaryFirstrunConVar.SetValue(g_bInCommentaryMode);
}
