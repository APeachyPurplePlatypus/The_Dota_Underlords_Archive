// src: RTTI (.?AVCToolGameSimulationAPI@@ in server.dll, slot 9);
//      str ("MOD", "CToolGameSimulationAPI::LoadSavegame:  no such save file '%s'\n");
//      reads server_toolgamesimapi.h, server_gameinterface.h, filesystem.h, tier1/utlstring.h.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_toolgamesimapi.h"
#include "source2/server_gameinterface.h"
#include "source2/filesystem.h"
#include "source2/tier1/utlstring.h"

extern IFileSystem* g_pFullFileSystem; // src: server.dll:0x1254320

// server.dll:0x96d3c0 (293 B across 5 chunks: 0x96d3c0, 0x96d3cb, 0x96d413, 0x96d4bf, 0x96d4d6)
void CToolGameSimulationAPI::LoadSavegame(const char* pszSaveName, CToolSimMapArgs* pArgs) {
    CUtlString sSaveFile;
    if (!g_pServerGameDLL->GetSaveFilePath(pszSaveName, &sSaveFile))
        return;

    if (!g_pFullFileSystem->FileExists(sSaveFile.Get(), "MOD")) {
        Warning("CToolGameSimulationAPI::LoadSavegame:  no such save file '%s'\n", sSaveFile.Get());
        return;
    }

    CUtlString sMapName;
    if (g_pServerGameDLL->QueryEntityKeyValues(const_cast<char*>(pszSaveName), &sMapName)) {
        g_pToolSimEngineServer->LoadSaveGame(pszSaveName, sMapName.Get(), pArgs ? pArgs->GetString() : nullptr);
    }
}

// src: RTTI (.?AVCToolGameSimulationAPI@@, vtable server.dll:0xf91e18); singleton instance emitting the vtable
CToolGameSimulationAPI g_ToolGameSimulationAPI;
