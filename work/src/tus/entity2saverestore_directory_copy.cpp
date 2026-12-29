// src: RTTI (??_7CEntity2SaveRestore@@6B@); str "%s:  %s WRITE %s in CEntity2SaveRestore::DirectoryCopy\n",
//      "Directory copy (%s)\n", "Invalid save, failed to open file\n", "ab+", "MOD", "|".
// server.dll:0x72c270 (701 B), client.dll:0x6efd10 (701 B).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include;
//                   add /DCLIENT_DLL for client.dll).

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/entity2saverestore.h"
#include "source2/saverestore_filesystem.h"

__declspec(dllimport) void V_SplitString(const char* pString, const char* pSeparator, CUtlVector<char*, CUtlMemory<char*, int> >& outStrings);

extern int g_nEntity2SaveRestoreChannel; // src: server.dll:0x127ac48, client.dll:0x1153a7c
extern int g_nSaveRestoreChannel;        // src: server.dll:0x1289198, client.dll:0x11617e8

void CEntity2SaveRestore::DirectoryCopy(const char* pPath, const char* pDestFileName) {
    ISaveRestoreFileSystem& fileSystem = g_SaveRestoreFileSystem;
    int nFileCount = 0;
    if (LoggingSystem_IsChannelEnabled(g_nSaveRestoreChannel, static_cast<LoggingSeverity_t>(1))) {
        LoggingSystem_Log(g_nSaveRestoreChannel, static_cast<LoggingSeverity_t>(1), "Directory copy (%s)\n", pPath);
    }

    fileSystem.AsyncFinishAllWrites();

    nFileCount = 0;
    CUtlVector<char*> vecPaths;
    V_SplitString(pPath, "|", vecPaths);
    for (int i = 0; i < vecPaths.Count(); ++i) {
        nFileCount += fileSystem.DirectoryCount(vecPaths[i]);
    }

    LoggingSystem_IsChannelEnabled(g_nEntity2SaveRestoreChannel, static_cast<LoggingSeverity_t>(0)) &&
        LoggingSystem_Log(g_nEntity2SaveRestoreChannel, static_cast<LoggingSeverity_t>(0), "%s:  %s WRITE %s in CEntity2SaveRestore::DirectoryCopy\n",
#ifdef CLIENT_DLL
            "CL",
#else
            "SV",
#endif
            GetSaveName().Get(), pDestFileName);

    void* pFile = fileSystem.Open(pDestFileName, "ab+", "MOD");
    if (pFile) {
        fileSystem.Write(&nFileCount, sizeof(int), pFile);
        fileSystem.Close(pFile);
        for (int i = 0; i < vecPaths.Count(); ++i) {
            fileSystem.DirectoryCopy(vecPaths[i], pDestFileName, m_sSavePathID.Get());
        }
    } else {
        if (LoggingSystem_IsChannelEnabled(g_nSaveRestoreChannel, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_nSaveRestoreChannel, static_cast<LoggingSeverity_t>(2), "Invalid save, failed to open file\n");
        }
    }

    for (int i = 0; i < vecPaths.Count(); ++i) {
        g_pMemAlloc->Free(vecPaths[i]);
    }
}
