// server.dll:0x737670 (710 B), client.dll:0x6f74c0 (710 B, CLIENT_DLL)
// src: public Source SDK 2013 game/shared/saverestore_filesystem.cpp (CSaveRestoreFileSystemPassthrough::DirectoryExtract, FileCopy);
//      str "%s:  %s WRITE DirectoryExtract( %s, %s )\n", "Unexpected end of file expanding save game\n"
#include "source2/saverestore_filesystem.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);                   // src: imp:tier0.dll!Warning
extern "C" __declspec(dllimport) void CMemAllocSystemInitialize();              // src: imp:tier0.dll!CMemAllocSystemInitialize
extern "C" __declspec(dllimport) void V_FixSlashes(char* pname, char separator); // src: imp:tier0.dll!V_FixSlashes

#ifdef CLIENT_DLL
extern CGameEntitySystem* g_pClientEntitySystem; // src: client.dll:0x118d6b0, as in client_entity_index_lookup.h
#define MODULE_ENTITY_SYSTEM g_pClientEntitySystem
static const char* const MODULE_TAG = "CL";
#else
extern CGameEntitySystem* g_pWorldEntitySystem; // src: server.dll:0x12b3880, as in server_world_gamesystem.h
#define MODULE_ENTITY_SYSTEM g_pWorldEntitySystem
static const char* const MODULE_TAG = "SV";
#endif

static inline IEntity2SaveRestore* GetSaveRestore() { // guess: name
    return static_cast<IEntity2SaveRestore*>(MODULE_ENTITY_SYSTEM->m_pListenerAux);
}

extern CSaveRestoreFileSystemPassthrough s_SaveRestoreFileSystemPassthrough; // src: server.dll:0x11f6a18 (public SDK name)
static ISaveRestoreFileSystem* const g_pSaveRestoreFileSystem = &s_SaveRestoreFileSystemPassthrough;

static const unsigned int FILECOPYBUFSIZE = 1024 * 1024;

// The allocation functions of tier0 as the game modules expand them
static void* MemAlloc_Alloc(size_t nSize) {
    CMemAllocSystemInitialize();
    return g_pMemAlloc->Alloc(nSize);
}

static void MemAlloc_Free(void* pMem) {
    if (pMem)
        g_pMemAlloc->Free(pMem);
}

static bool FileCopy(void* pOutput, void* pInput, int fileSize) {
    // allocate a reasonably large file copy buffer, since otherwise write performance under steam suffers
    char* buf = static_cast<char*>(MemAlloc_Alloc(FILECOPYBUFSIZE));
    bool success = true;
    while (fileSize > 0) {
        int size = (static_cast<unsigned int>(fileSize) < FILECOPYBUFSIZE) ? fileSize : FILECOPYBUFSIZE;
        int readSize = g_pSaveRestoreFileSystem->Read(buf, size, pInput);
        if (readSize < size) {
            Warning("Unexpected end of file expanding save game\n");
            success = false;
            break;
        }
        g_pSaveRestoreFileSystem->Write(buf, readSize, pOutput);
        fileSize -= size;
    }
    MemAlloc_Free(buf);
    return success;
}

bool CSaveRestoreFileSystemPassthrough::DirectoryExtract(void* pFile, int32_t nFileCount, const char* pReason) {
    CSrFsUtlString strSession = GetSaveRestore()->GetSaveName();
    bool success = true;
    for (int i = 0; i < nFileCount && success; i++) {
        char fileName[260];
        int fileSize;
        if (g_pSaveRestoreFileSystem->Read(fileName, sizeof(fileName), pFile) != sizeof(fileName))
            return false;
        fileSize = 0;
        if (g_pSaveRestoreFileSystem->Read(&fileSize, sizeof(fileSize), pFile) != sizeof(fileSize))
            return false;
        if (!fileSize)
            return false;
        if (LoggingSystem_IsChannelEnabled(g_nSrLogChannel, LS_MESSAGE)) {
            LoggingSystem_Log(g_nSrLogChannel, LS_MESSAGE, "%s:  %s WRITE DirectoryExtract( %s, %s )\n", MODULE_TAG, strSession.Get(), fileName, pReason);
        }
        CFmtStr szName("%s%s", "SAVE/", fileName);
        V_FixSlashes(const_cast<char*>(szName.Access()), '\\');
        void* pCopy = g_pSaveRestoreFileSystem->Open(szName.Access(), "wb", "MOD");
        if (!pCopy) {
            success = false;
        } else {
            success = FileCopy(pCopy, pFile, fileSize);
            g_pSaveRestoreFileSystem->Close(pCopy);
        }
    }
    return success;
}
