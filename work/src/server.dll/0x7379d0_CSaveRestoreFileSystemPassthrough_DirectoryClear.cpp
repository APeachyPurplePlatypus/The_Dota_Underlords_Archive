// src: RTTI .?AVCSaveRestoreFileSystemPassthrough@@; str "%s:  %s WRITE DirectoryClear( %s, %s )\n", "SV"; twin of client.dll:0x6f7820
#include "source2/saverestore_filesystem.h"

extern CGameEntitySystem* g_pWorldEntitySystem; // src: server.dll:0x12b3880, as in server_world_gamesystem.h

static inline IEntity2SaveRestore* GetSaveRestore() { // guess: name
    return static_cast<IEntity2SaveRestore*>(g_pWorldEntitySystem->m_pListenerAux);
}

// server.dll:0x7379d0 (375 B)
void CSaveRestoreFileSystemPassthrough::DirectoryClear(const char* pWildcard, const char* pReason) {
    CSrFsUtlString strSession = GetSaveRestore()->GetSaveName();
    CSrFileFindHandle hFind;
    const char* pszFile = g_pSrFullFileSystem->FindFirstEx(pWildcard, "MOD", &hFind);
    while (pszFile) {
        char szPath[260];
        V_snprintf(szPath, sizeof(szPath), "%s%s", "SAVE/", pszFile);
        if (LoggingSystem_IsChannelEnabled(g_nSrLogChannel, LS_MESSAGE)) {
            LoggingSystem_Log(
                g_nSrLogChannel, LS_MESSAGE,
                "%s:  %s WRITE DirectoryClear( %s, %s )\n",
                "SV", strSession.Get(), szPath, pReason);
        }
        g_pSrFullFileSystem->RemoveFile(szPath, "MOD");
        pszFile = g_pSrFullFileSystem->FindNext(&hFind);
    }
    g_pSrFullFileSystem->FindClose(&hFind);
}
