// src: str "saves", "DEFAULT_WRITE_PATH", "SaveGame: Completed write in %.3f milliseconds.\n" (0x1ce8b0)
//      imp tier0.dll!Plat_USTime, LoggingSystem_IsChannelEnabled, LoggingSystem_Log
//      src: guess - SaveGame_WriteKV3File (server.dll:0x1ce8b0, 296 B) writes a KV3 savegame file to "saves" and logs elapsed ms.
#include <stdint.h>
#include "source2/filesystem.h"
#include "source2/tier1/kv3.h"
#include "source2/tier1/utlstring.h"

extern "C" {
__declspec(dllimport) uint64_t Plat_USTime();
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannelID, int eSeverity);
__declspec(dllimport) int LoggingSystem_Log(int nChannelID, int eSeverity, const char* pMessageFormat, ...);
}

extern IFileSystem* g_pFullFileSystem;
extern int LOG_DACGameRules;
extern const CKV3FormatInfo g_KV3Format_Generic;

bool SaveKV3AsFile(const CKV3FormatInfo* pEncoding, const CKV3FormatInfo* pFormat, const KeyValues3* pKV,
                   CUtlString* pErrOut, const char* pszFilename, const char* pszPathID);

inline KeyValues3::~KeyValues3() {
    SetToNull();
}

void SaveGame_WriteKV3File(KeyValues3 kv, const CKV3FormatInfo* pEncoding, CUtlString strFileName) {
    uint64_t nStartTime = Plat_USTime();
    g_pFullFileSystem->CreateDirHierarchy("saves", "DEFAULT_WRITE_PATH");
    SaveKV3AsFile(pEncoding, &g_KV3Format_Generic, &kv, nullptr, strFileName.Get(), "DEFAULT_WRITE_PATH");
    uint64_t nEndTime = Plat_USTime();
    if (LoggingSystem_IsChannelEnabled(LOG_DACGameRules, 1)) {
        LoggingSystem_Log(LOG_DACGameRules, 1, "SaveGame: Completed write in %.3f milliseconds.\n",
                          static_cast<float>(nEndTime - nStartTime) * 0.001f);
    }
}
