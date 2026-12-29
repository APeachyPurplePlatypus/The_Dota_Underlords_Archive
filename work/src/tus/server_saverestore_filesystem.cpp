// src: RTTI (.?AVCSaveRestoreFileSystemPassthrough@@, .?AVISaveRestoreFileSystem@@ in server.dll & client.dll)
//      str "SV",
//          "%s:  %s WRITE CSaveRestoreFileSystemPassthrough::AsyncWrite( %s : %d bytes )\n"
//      twin of work/src/client.dll/0x6f6dc0_CSaveRestoreFileSystemPassthrough.cpp ("SV" vs "CL");
//      reads frozen work/include/source2/saverestore_filesystem.h read-only.
// Reconstructed Source 2 server-side CSaveRestoreFileSystemPassthrough::AsyncWrite
//   (server.dll:0x736f70, 253 B, exact-refs).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`)

#include <stddef.h>
#include <stdint.h>

#include "source2/saverestore_filesystem.h"

extern CGameEntitySystem* g_pWorldEntitySystem; // src: server.dll:0x12b3880, as in server_world_gamesystem.h

static inline IEntity2SaveRestore* GetSaveRestore() { // guess: name
    return static_cast<IEntity2SaveRestore*>(g_pWorldEntitySystem->m_pListenerAux);
}

// server.dll:0x736f70 (253 B)
int32_t CSaveRestoreFileSystemPassthrough::AsyncWrite(
    const char* pFileName, const void* pSrc, int32_t nSrcBytes,
    bool bFreeMemory, bool bAppend, void* pfnCallback, void* pUserData) {
    CSrFsUtlString strSession = GetSaveRestore()->GetSaveName();
    if (LoggingSystem_IsChannelEnabled(g_nSrLogChannel, LS_MESSAGE)) {
        LoggingSystem_Log(
            g_nSrLogChannel, LS_MESSAGE,
            "%s:  %s WRITE CSaveRestoreFileSystemPassthrough::AsyncWrite( %s : %d bytes )\n",
            "SV", strSession.Get(), pFileName, nSrcBytes);
    }
    uint32_t nFlags = bFreeMemory ? 4u : 0u;
    if (bAppend) {
        nFlags |= 0x80u;
    }
    return g_pSrFullFileSystem->AsyncWrite(pFileName, pSrc, nSrcBytes, nFlags, pfnCallback, pUserData);
}
