// server.dll:0x792f20, client.dll:0x7a0250 (682 B)
// src: str "CWeaponScriptParser::LoadFileWeaponInfoDatabase", "C:\buildworker\dac_rel_win64\build\src\game\shared\weapon_parse_base.cpp" (line 120),
//      "scripts/weapon_manifest.txt", "reading weapons from %s\n", "Expecting 'file', got %s\n"; public Source SDK
//      game/shared/weapon_parse.cpp (PrecacheFileWeaponInfoDatabase)
#include "source2/filesystem.h"
#include "include/weapon_parse_rbtree.h"

extern IFileSystem* g_pFullFileSystem; // src: server.dll:0x1254320, client.dll:0x111bc20
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pszLeft, const char* pszRight); // src: imp:tier0.dll!V_stricmp_fast

void CWeaponScriptParser::LoadFileWeaponInfoDatabase(void* pKeyValuesSystem) {
    if (m_WeaponInfos.m_Elements.Count())
        return;
    KeyValues manifest("weaponscripts");
    if (!manifest.LoadFromFile(g_pFullFileSystem, "scripts/weapon_manifest.txt", "GAME"))
        return;
    char szFullPath[260];
    g_pFullFileSystem->RelativePathToFullPath("scripts/weapon_manifest.txt", "GAME", szFullPath, sizeof(szFullPath));
    if (LoggingSystem_IsChannelEnabled(LOG_WEAPONS, static_cast<LoggingSeverity_t>(0)))
        LoggingSystem_Log(LOG_WEAPONS, static_cast<LoggingSeverity_t>(0), "reading weapons from %s\n", szFullPath);
    for (KeyValues* pKey = manifest.GetFirstSubKey(); pKey; pKey = pKey->GetNextKey()) {
        if (V_stricmp_fast(pKey->GetName(), "file") == 0) {
            CUtlString sWeaponName(pKey->GetString());
            sWeaponName = sWeaponName.GetBaseFilename();
            LoadWeaponInfo(sWeaponName.Get(), pKeyValuesSystem);
        } else if (LoggingSystem_IsChannelEnabled(LOG_WEAPONS, LS_HIGHEST_SEVERITY)) {
            LoggingSystem_Log(LOG_WEAPONS, LS_HIGHEST_SEVERITY,
                              LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\weapon_parse_base.cpp", 120,
                                             "CWeaponScriptParser::LoadFileWeaponInfoDatabase"),
                              "Expecting 'file', got %s\n", pKey->GetName());
        }
    }
}
