// src: RTTI (.?AVCServerAchievementManager@@ in server.dll, COLs 0xfbf430, 0xfbf480);
//      str (`"entity_killed"`, `"entity_hurt"`,
//           `"Achievements disabled: in commentary mode.\n"`,
//           `"Achievements disabled: cheats turned on in this app session.\n"`);
//      imp:tier0.dll!Msg, imp:tier0.dll!_V_strncpy, imp:tier0.dll!_V_strncmp;
//      schema (work/schemas/server.dll.json via work/include/source2/server_achievements.h)
// Reconstructed Source 2 server CServerAchievementManager methods (7 RVAs / 473 B):
//   Init (0x097a10, 109 B), Shutdown (0x097a80, 34 B),
//   FrameUpdatePostEntityThink (0x097ab0, 56 B), LevelInitPreEntity (0x097af0, 67 B),
//   CheckAchievementsEnabled (0x098890, 83 B), GetPlayerID (0x099790, 44 B),
//   HasMapPrefix (0x09a020, 80 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_achievements.h"

// server.dll:0x097a10 (109 B)
bool CServerAchievementManager::Init() {
    g_pEngineServerAch->RegisterServerAchievementMgr(this);
    ListenForGameEvent("entity_killed");
    ListenForGameEvent("entity_hurt");
    return true;
}

// server.dll:0x097a80 (34 B)
void CServerAchievementManager::Shutdown() {
    SaveGlobalStateIfDirty();
    m_mapAchievement.PurgeAndDeleteElements();
}

// server.dll:0x097ab0 (56 B)
void CServerAchievementManager::FrameUpdatePostEntityThink() {
    if (!WereCheatsEverOn()) {
        if (g_pConVar_sv_cheats_ach && g_pConVar_sv_cheats_ach->m_pParent->m_nValue != 0) {
            m_bCheatsEverOn = true;
        }
    }
}

// server.dll:0x097af0 (67 B)
void CServerAchievementManager::LevelInitPreEntity() {
    PreRestoreSavedGame();
    PostRestoreSavedGame();
    CGlobalVarsBase* pGlobals = gpGlobals;
    m_bCheatsEverOn = false;
    _V_strncpy(m_szMap, pGlobals->m_pszMapName, sizeof(m_szMap));
    m_mapAchievement.PurgeAndDeleteElements();
}

// server.dll:0x098890 (83 B)
bool CServerAchievementManager::CheckAchievementsEnabled() {
    if (g_pConVar_achievements_disabled->m_nValue != 0) {
        return false;
    }
    if (g_bInCommentaryMode) {
        Msg("Achievements disabled: in commentary mode.\n");
        return false;
    }
    if (WereCheatsEverOn()) {
        Msg("Achievements disabled: cheats turned on in this app session.\n");
        return false;
    }
    return true;
}

// server.dll:0x099790 (44 B)
int32_t CServerAchievementManager::GetPlayerID(CBasePlayer* pPlayer) {
    int32_t nEntIndex;
    Server_QueryEntityIndex(pPlayer, &nEntIndex);
    return g_pEngineServerAch->GetClientPlayerID(nEntIndex - 1);
}

// server.dll:0x09a020 (80 B)
bool CServerAchievementManager::HasMapPrefix(const char* pszPrefix) {
    if (!pszPrefix) {
        return false;
    }
    size_t nLen = strlen(pszPrefix);
    return _V_strncmp(GetMapName(), pszPrefix, static_cast<int>(nLen)) == 0;
}
