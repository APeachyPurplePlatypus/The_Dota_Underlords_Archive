// src: RTTI (.?AVCSaveRestoreFileSystemPassthrough@@, .?AVISaveRestoreFileSystem@@ in client.dll & server.dll)
//      str "MOD" @ 0xd4b648, "SAVE/" @ 0xe4b648, "%s%s" @ 0xd5f9cc, "CL" @ 0xd6d9f4,
//          "%s:  %s WRITE DirectoryClear( %s, %s )\n" @ 0xe4bc78,
//          "%s:  %s WRITE CSaveRestoreFileSystemPassthrough::AsyncWrite( %s : %d bytes )\n" @ 0xe4bf50,
//          "Not using save-in-memory path!\n" @ 0xe4bc58
// Reconstructed Source 2 CSaveRestoreFileSystemPassthrough methods (4 RVAs / +676 B):
//   AsyncWrite (client:0x6f6dc0, 253 B),
//   DirectoryClear (client:0x6f7820, 375 B),
//   LoadFileFromDisk (client:0x6f79b0 / server:0x737b60, 24 B x2; vtable slot 22, public SDK saverestore_filesystem.cpp).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/saverestore_filesystem.h"

// client.dll:0x6f6dc0 (253 B)
int32_t CSaveRestoreFileSystemPassthrough::AsyncWrite(
    const char* pFileName, const void* pSrc, int32_t nSrcBytes,
    bool bFreeMemory, bool bAppend, void* pfnCallback, void* pUserData) {
    CSrFsUtlString strSession = g_pSrSaveRestoreOwner->m_pWorldSession->GetSessionName();
    if (LoggingSystem_IsChannelEnabled(g_nSrLogChannel, 0)) {
        LoggingSystem_Log(
            g_nSrLogChannel, 0,
            "%s:  %s WRITE CSaveRestoreFileSystemPassthrough::AsyncWrite( %s : %d bytes )\n",
            "CL", strSession.Get(), pFileName, nSrcBytes);
    }
    uint32_t nFlags = bFreeMemory ? 4u : 0u;
    if (bAppend) {
        nFlags |= 0x80u;
    }
    return g_pSrFullFileSystem->AsyncWrite(pFileName, pSrc, nSrcBytes, nFlags, pfnCallback, pUserData);
}

// client.dll:0x6f7820 (375 B)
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
                "CL", strSession.Get(), szPath, pReason);
        }
        g_pSrFullFileSystem->RemoveFile(szPath, "MOD");
        pszFile = g_pSrFullFileSystem->FindNext(&hFind);
    }
    g_pSrFullFileSystem->FindClose(&hFind);
}

// client.dll:0x6f79b0 / server.dll:0x737b60 (24 B x2)
bool CSaveRestoreFileSystemPassthrough::LoadFileFromDisk(const char* pFilename) {
    (void)pFilename;
    Msg("Not using save-in-memory path!\n");
    return true;
}
