// src: str "UTIL_ReadEncryptedKVFile(%s)", "%s.txt", "%s.ctx", "%s: Script \"%s\" loaded.\n" (server.dll:0x792a00)
// game/shared/util_shared.cpp
#include "include/i8_util_kvfile.h"

bool UTIL_ReadEncryptedKVFile(KeyValues* pKV, const char* szFilenameWithoutExtension, const unsigned char* pICEKey) {
    if (!pKV) {
        return false;
    }

    CUtlString fileName;
    pKV->UsesEscapeSequences(true);

    fileName.Format("%s.txt", szFilenameWithoutExtension);
    COM_TimestampedLog("UTIL_ReadEncryptedKVFile(%s)", fileName.Get());

    bool bLoaded = pKV->LoadFromFile(g_pFullFileSystem, fileName.Get(), "GAME");
    if (!bLoaded) {
        if (!pICEKey) {
            return false;
        }

        fileName.Format("%s.ctx", szFilenameWithoutExtension);
        CUtlBuffer buf;
        if (g_pFullFileSystem->ReadFile(fileName.Get(), "GAME", buf)) {
            UTIL_DecodeICE((unsigned char*)buf.Base(), buf.TellPut(), pICEKey);
            bLoaded = pKV->LoadFromBuffer(fileName.Get(), (const char*)buf.Base(), g_pFullFileSystem);
        }
    }

    if (bLoaded) {
        if (LoggingSystem_IsChannelEnabled(g_nServerLogChannel, LS_MESSAGE)) {
            LoggingSystem_Log(g_nServerLogChannel, LS_MESSAGE, "%s: Script \"%s\" loaded.\n", "SV", szFilenameWithoutExtension);
        }
    }
    return bLoaded;
}
