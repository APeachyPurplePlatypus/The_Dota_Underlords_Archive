// src: RTTI (.?AVCFlexSceneFileManager@@, .?AVIFlexSceneFileManager@@ via client_flexscene.h);
//      str ("expressions", "%s/*.*", ".", "..", "%s/%s", "vfe");
//      imp:tier0.dll!V_snprintf, V_GetFileExtension, V_stricmp_fast, _V_StripExtension, V_FixSlashes;
//      disasm server.dll:0x948250 / client.dll:0x88fee0 (461 B x2).
// Reconstructed Source 2 CFlexSceneFileManager::LoadAllSceneFiles.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/flexscene_filesystem.h"

// server.dll:0x948250 / client.dll:0x88fee0 (461 B x2)
bool CFlexSceneFileManager::LoadAllSceneFiles(const char* pszSubDir) {
    const char* pszDir = pszSubDir ? pszSubDir : "expressions";
    char szName[260];
    char szWildcard[260];
    char szSubDirPath[260];
    char szPath[260];
    V_snprintf(szWildcard, sizeof(szWildcard), "%s/*.*", pszDir);
    CFlexFileFindHandle findHandle;
    const char* pFile = g_pFlexFullFileSystem->FindFirst(szWildcard, &findHandle);
    while (pFile) {
        if (strcmp(pFile, ".") != 0 && strcmp(pFile, "..") != 0) {
            if (g_pFlexFullFileSystem->FindIsDirectory(&findHandle)) {
                V_snprintf(szSubDirPath, sizeof(szSubDirPath), "%s/%s", pszDir, pFile);
                LoadAllSceneFiles(szSubDirPath);
            } else {
                const char* pszExt = V_GetFileExtension(pFile);
                if (!pszExt || V_stricmp_fast(pszExt, "vfe") == 0) {
                    V_snprintf(szPath, sizeof(szPath), "%s/%s", pszDir, pFile);
                    _V_StripExtension(szPath + 12, szName, sizeof(szName));
                    V_FixSlashes(szName, '\\');
                    FindOrAddFile(nullptr, szName, true);
                }
            }
        }
        pFile = g_pFlexFullFileSystem->FindNext(&findHandle);
    }
    g_pFlexFullFileSystem->FindClose(&findHandle);
    return true;
}
