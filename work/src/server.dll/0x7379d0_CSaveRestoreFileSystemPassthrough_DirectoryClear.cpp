// src: RTTI .?AVCSaveRestoreFileSystemPassthrough@@; str "%s:  %s WRITE DirectoryClear( %s, %s )\n", "SV"; twin of client.dll:0x6f7820
#include "source2/saverestore_filesystem.h"

// server.dll:0x7379d0 (375 B)
void CSaveRestoreFileSystemPassthrough::DirectoryClear(const char* pWildcard, const char* pReason) {
    CSrFsUtlString strSession = g_pSrSaveRestoreOwner->m_pWorldSession->GetSessionName();
    CSrFileFindHandle hFind;
    const char* pszFile = g_pSrFullFileSystem->FindFirstEx(pWildcard, "MOD", &hFind);
    while (pszFile) {
        char szPath[260];
        V_snprintf(szPath, sizeof(szPath), "%s%s", "SAVE/", pszFile);
        if (LoggingSystem_IsChannelEnabled(g_nSrLogChannel, 0)) {
            LoggingSystem_Log(
                g_nSrLogChannel, 0,
                "%s:  %s WRITE DirectoryClear( %s, %s )\n",
                "SV", strSession.Get(), szPath, pReason);
        }
        g_pSrFullFileSystem->RemoveFile(szPath, "MOD");
        pszFile = g_pSrFullFileSystem->FindNext(&hFind);
    }
    g_pSrFullFileSystem->FindClose(&hFind);
}
