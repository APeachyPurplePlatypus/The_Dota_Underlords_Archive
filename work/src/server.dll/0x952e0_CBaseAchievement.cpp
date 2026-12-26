// src: RTTI (.?AVCBaseAchievement@@, .?AVIAchievement@@, .?AVCGameEventListener@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_base_achievement.h);
//      imp (tier0.dll!V_stricmp_fast);
//      reads gameeventlistener.h read-only.
// Reconstructed Source 2 server CBaseAchievement methods (3 RVAs / 259 B):
//   OnMapEvent (0x95820, 66 B), IsActive (0x95b90, 101 B),
//   LocalPlayerCanEarn (0x95c50, 92 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_base_achievement.h"

// server.dll:0x95820 (66 B, slot 13)
void CBaseAchievement::OnMapEvent(const char* pszEventName) {
    if (V_stricmp_fast(pszEventName, GetName()) == 0) {
        IncrementCount();
    }
}

// server.dll:0x95b90 (101 B, slot 11)
bool CBaseAchievement::IsActive() {
    if (IsAchieved()) {
        return false;
    }
    if (m_pMapNameFilter) {
        if (strcmp(m_pAchievementMgr->GetMapName(), m_pMapNameFilter) != 0) {
            return false;
        }
    }
    return true;
}

// server.dll:0x95c50 (92 B, slot 22)
bool CBaseAchievement::LocalPlayerCanEarn() {
    if (g_pAchievementGameRules && !g_pAchievementGameRules->AllowAchievement(GetAchievementID())) {
        return false;
    }
    return m_pAchievementMgr->CheckAchievementsEnabled();
}
