// server.dll:0x915a70, client.dll:0x87e3c0 (855 B, 1CH, /GL)
// src: RTTI CPrecacheGameSystem (caller server.dll:0x915eaf loads g_pPrecacheGameSystem and passes ".vpcf", "vpcf_c");
//      str "GAME", "/*", ".."; imp:tier0.dll!V_stricmp_fast, V_GetFileExtension, _V_strncpy, _V_SetExtension;
//      src: guess - BuildDirectoryPrecacheList recursively scans a GAME directory for files matching pszSearchExt
//      and appends their paths with pszTargetExt to pOutList.
// Canonical game recipe with optional /GL: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /GL /Iwork/include
#include "source2/precache_network_tables_g12.h"
#include "source2/server_nav_commands.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) void _V_SetExtension(char* path, const char* extension, int pathBufferSize);
}

void CPrecacheGameSystem::BuildDirectoryPrecacheList(
    const char* pszDirectory,
    const char* pszSearchExt,
    const char* pszTargetExt,
    CUtlVector<CUtlString>* pOutList,
    bool bSubDir) {
    (void)bSubDir;
    CUtlString sWildCard(pszDirectory);
    sWildCard.FixSlashes('/');
    sWildCard.Append("/*");

    FileFindHandle_t findHandle;
    const char* pszFile = g_pFullFileSystem->FindFirstEx(sWildCard.Get(), "GAME", &findHandle);
    while (pszFile) {
        if (g_pFullFileSystem->FindIsDirectory(&findHandle)) {
            if (pszFile[0] != '.' && V_stricmp_fast(pszFile, "..") != 0) {
                CUtlString sSubDir(pszDirectory);
                sSubDir.Append('/');
                sSubDir.Append(pszFile);
                BuildDirectoryPrecacheList(sSubDir.Get(), pszSearchExt, pszTargetExt, pOutList, true);
            }
        } else {
            const char* pszExt = V_GetFileExtension(pszFile);
            if (pszExt && V_stricmp_fast(pszExt, pszSearchExt) == 0) {
                char szFileName[260];
                _V_strncpy(szFileName, pszFile, sizeof(szFileName));
                _V_SetExtension(szFileName, pszTargetExt, sizeof(szFileName));
                CUtlString sFullPath(pszDirectory);
                sFullPath.Append('/');
                sFullPath.Append(szFileName);
                pOutList->AddToTail(sFullPath);
            }
        }
        pszFile = g_pFullFileSystem->FindNext(&findHandle);
    }
    g_pFullFileSystem->FindClose(&findHandle);
}
