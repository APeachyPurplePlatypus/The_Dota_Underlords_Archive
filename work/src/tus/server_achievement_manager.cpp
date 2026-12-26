// src: RTTI .?AVCServerAchievementManager@@; public Source SDK 2013 achievementmgr.cpp (names and order of the members; the
//      shipped class keeps one CPlayerAchievementState for each player).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_base_achievement.h"
#include "source2/server_achievements.h"

// server.dll:0x097ca0 (323 B)
void CServerAchievementManager::SaveGlobalStateIfDirty() {
    FOR_EACH_MAP(m_mapAchievement, i) {
        CPlayerAchievementState* pPlayerAchievements = m_mapAchievement[i];
        if (pPlayerAchievements->m_bDirty)
            SaveGlobalState(pPlayerAchievements->m_nPlayerID);
    }
}

// server.dll:0x0983d0 (603 B)
void CServerAchievementManager::PreRestoreSavedGame() {
    FOR_EACH_MAP(m_mapAchievement, iPlayer) {
        FOR_EACH_MAP(m_mapAchievement[iPlayer]->m_mapAchievement, i) {
            m_mapAchievement[iPlayer]->m_mapAchievement[i]->PreRestoreSavedGame();
        }
    }
}

// server.dll:0x098630 (603 B)
void CServerAchievementManager::PostRestoreSavedGame() {
    FOR_EACH_MAP(m_mapAchievement, iPlayer) {
        FOR_EACH_MAP(m_mapAchievement[iPlayer]->m_mapAchievement, i) {
            m_mapAchievement[iPlayer]->m_mapAchievement[i]->PostRestoreSavedGame();
        }
    }
}

// server.dll:0x099120 (1,016 B)
void CServerAchievementManager::OnMapEvent(const char* pszEventName, int nPlayer) {
    if (!pszEventName || !*pszEventName)
        return;

    if (nPlayer != -1) {
        CPlayerAchievementState* pPlayerAchievements = FindPlayerState(nPlayer);
        if (!pPlayerAchievements)
            return;

        for (int iAchievement = 0; iAchievement < pPlayerAchievements->m_vecComponentListeners.Count(); iAchievement++) {
            CBaseAchievement* pAchievement = pPlayerAchievements->m_vecComponentListeners[iAchievement];
            if (0 == _V_strncmp(pszEventName, pAchievement->m_pszComponentPrefix, pAchievement->m_iComponentPrefixLen)) {
                for (int i = 0; i < pAchievement->m_iNumComponents; i++) {
                    if (0 == strcmp(pszEventName, pAchievement->m_pszComponentNames[i])) {
                        pAchievement->EnsureComponentBitSetAndEvaluate(i);
                        break;
                    }
                }
                return;
            }
        }

        for (int iAchievement = 0; iAchievement < pPlayerAchievements->m_vecMapEventListeners.Count(); iAchievement++) {
            CBaseAchievement* pAchievement = pPlayerAchievements->m_vecMapEventListeners[iAchievement];
            pAchievement->OnMapEvent(pszEventName);
        }
        return;
    }

    FOR_EACH_MAP(m_mapAchievement, iPlayer) {
        CPlayerAchievementState* pPlayerAchievements = m_mapAchievement[iPlayer];
        bool bHandled = false;
        for (int iAchievement = 0; iAchievement < pPlayerAchievements->m_vecComponentListeners.Count(); iAchievement++) {
            CBaseAchievement* pAchievement = pPlayerAchievements->m_vecComponentListeners[iAchievement];
            if (0 == _V_strncmp(pszEventName, pAchievement->m_pszComponentPrefix, pAchievement->m_iComponentPrefixLen)) {
                for (int i = 0; i < pAchievement->m_iNumComponents; i++) {
                    if (0 == strcmp(pszEventName, pAchievement->m_pszComponentNames[i])) {
                        pAchievement->EnsureComponentBitSetAndEvaluate(i);
                        break;
                    }
                }
                bHandled = true;
                break;
            }
        }

        if (bHandled)
            continue;
        for (int iAchievement = 0; iAchievement < pPlayerAchievements->m_vecMapEventListeners.Count(); iAchievement++) {
            CBaseAchievement* pAchievement = pPlayerAchievements->m_vecMapEventListeners[iAchievement];
            pAchievement->OnMapEvent(pszEventName);
        }
    }
}
