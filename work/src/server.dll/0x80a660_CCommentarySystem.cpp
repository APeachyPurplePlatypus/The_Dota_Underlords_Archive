// src: RTTI (.?AVCCommentarySystem@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_commentary_system.h);
//      str ("playing_commentary", "maps/%s_commentary.txt");
//      imp (tier0.dll!V_snprintf);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CCommentarySystem methods (2 RVAs / 357 B):
//   LevelInitPostEntity (0x80abd0, 126 B)
//   LevelInitPreEntity  (0x80a660, 231 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_commentary_system.h"

// server.dll:0x80abd0 (126 B)
void CCommentarySystem::LevelInitPostEntity() {
    if (!g_bInCommentaryMode && !g_pCommentaryConVar->m_nValue) {
        return;
    }
    MapLoadType_t eLoadType = gpGlobals->m_eLoadType;
    if (eLoadType == MapLoad_LoadGame || eLoadType == MapLoad_Background) {
        return;
    }
    bool bFirstLoad = m_bIsFirstSpawnGroupToLoad;
    m_bCommentaryEnabledMidGame = false;
    if (bFirstLoad) {
        m_bIsFirstSpawnGroupToLoad = false;
        InitCommentary();
        if (g_bInCommentaryMode) {
            ICommentaryGameEvent* pEvent = g_pCommentaryEventMgr->CreateEvent("playing_commentary", false, nullptr);
            g_pCommentaryEventMgr->FireEventClientSide(pEvent);
        }
    }
}

// server.dll:0x80a660 (231 B)
void CCommentarySystem::LevelInitPreEntity() {
    m_bCheatState = false;
    m_bIsFirstSpawnGroupToLoad = true;
    m_hCurrentNode.m_Index = 0xffffffffu;
    m_bCommentaryConvarsChanging = false;
    m_iClearPressedButtons = 0;

    g_bInCommentaryMode = (g_pCommentaryEngineServer->IsInCommentaryMode() != 0);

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
}
