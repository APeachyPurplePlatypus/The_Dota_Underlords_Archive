// src: RTTI CEntity2SaveRestore, str "%s:  StartNewRestore\n" (server.dll 0x7318f0, chained 175 B)
// Recipe: game area, toolset 14.29.30037 valve, /d2OptimizeMagicStatics-.
#include "../../include/source2/entity2saverestore.h"

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, int severity);
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, int severity, const char* pMessageFormat, ...);
extern int g_nSaveRestoreChannel; // src: server.dll .data 0x1289198, registered logging channel

void CEntity2SaveRestore::StartNewRestore() {
    CSaveContext* pCtx = m_pSaveContext;
    if (LoggingSystem_IsChannelEnabled(g_nSaveRestoreChannel, 0)) {
        LoggingSystem_Log(g_nSaveRestoreChannel, 0, "%s:  StartNewRestore\n", "SV");
    }
    pCtx->m_BlockMap.RemoveAll();
    for (int i = pCtx->m_nEntryCount - 1; i >= 0; --i) {
        pCtx->m_aEntries[i].~CSaveContextEntry();
    }
    pCtx->m_nEntryCount = 0;
}
