// src: RTTI (.?AVCToolGameSimulationAPI@@ in server.dll, COL off=0x0);
//      str (`"GAME"`, `"maps"`, `"save %s"`, `"disconnect"`);
//      imp (tier0.dll!V_IsAbsolutePath, tier0.dll!_V_strnicmp_fast, tier0.dll!_V_StripExtension);
//      reads work/include/source2/server_toolgamesimapi.h.
// Reconstructed Source 2 server CToolGameSimulationAPI methods (4 RVAs / 404 B):
//   LoadMap (0x96d2e0, 213 B), SaveGame (0x96d4f0, 71 B),
//   GetActiveMapName (0x96d560, 73 B), Disconnect (0x96d5c0, 47 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_toolgamesimapi.h"

// server.dll:0x96d2e0 (213 B, slot 8)
void CToolGameSimulationAPI::LoadMap(const char* pszMapName, CToolSimMapArgs* pArgs) {
    char szRelPath[260];
    if (V_IsAbsolutePath(pszMapName)) {
        if (!g_pToolSimFileSystem->FullPathToRelativePathEx(pszMapName, "GAME", szRelPath, 260)) {
            return;
        }
        pszMapName = szRelPath;
    }

    if (_V_strnicmp_fast(pszMapName, "maps", 4) == 0) {
        if (pszMapName[4] == '\\' || pszMapName[4] == '/') {
            pszMapName += 5;
        }
    }

    char szMapBase[260];
    _V_StripExtension(pszMapName, szMapBase, 260);
    g_pToolSimEngineServer->ChangeLevel(szMapBase, "", 0, pArgs->GetString());
}

// server.dll:0x96d4f0 (71 B, slot 10)
void CToolGameSimulationAPI::SaveGame(const char* pszSaveName) {
    CToolSimFmtStr fmt("save %s", pszSaveName);
    g_pToolSimEngineClientCmd->ClientCommand(4, fmt.m_szFormattedText, 0, 0);
}

// server.dll:0x96d560 (73 B, slot 12)
const char* CToolGameSimulationAPI::GetActiveMapName() {
    g_pToolSimEngineHost->EnsureHostState();
    if (!g_pToolSimEngineHost->IsActive(0, 0)) {
        return nullptr;
    }
    return g_pToolSimEngineHost->GetLevelName();
}

// server.dll:0x96d5c0 (47 B, slot 15)
void CToolGameSimulationAPI::Disconnect() {
    g_pToolSimEngineClientCmd->ClientCommand(4, "disconnect", 0, 0);
}
