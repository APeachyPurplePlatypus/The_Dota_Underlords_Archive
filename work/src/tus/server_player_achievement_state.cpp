// The achievements of one player and their exchange with the Steam game server statistics.
// src: RTTI .?AV?$CCallback@VCPlayerAchievementState@@UGSStatsReceived_t@@$0A@@@; public Source SDK 2013 achievementmgr.cpp
#include "source2/server_achievement_steam.h"
#include "source2/gameeventmanager.h"
#include "source2/server_achievements.h"

__declspec(dllimport) void DevMsg(const char* pMsg, ...); // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ
extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int maxLen, const char* pFormat, ...);

const int k_EResultOK = 1; // Steamworks SDK

// server.dll:0x097310 (952 B)
void CPlayerAchievementState::OnUserStatsReceived(GSStatsReceived_t* pUserStatsReceived) {
    if (!g_SteamGameServerAPIContext.SteamGameServerStats())
        return;

    CSteamID steamIDPlayer(m_ulSteamID);
    if (!steamIDPlayer.IsValid() || steamIDPlayer.ConvertToUint64() != pUserStatsReceived->m_steamIDUser)
        return;
    if (pUserStatsReceived->m_eResult != k_EResultOK)
        return;

    for (int i = 0; i < m_vecAchievement.Count(); i++) {
        CBaseAchievement* pAchievement = m_vecAchievement[i];
        bool bAchieved = false;
        if (g_SteamGameServerAPIContext.SteamGameServerStats()->GetUserAchievement(steamIDPlayer, pAchievement->GetName(), &bAchieved)) {
            pAchievement->m_bAchieved = bAchieved;
            pAchievement->m_iCount = 0;
            if (pAchievement->HasComponents())
                pAchievement->m_iComponentBits = 0;
        } else {
            DevMsg("ISteamGameServerStats::GetAchievement failed for %s\n", pAchievement->GetName());
        }

        if (pAchievement->m_bStoreProgressInSteam) {
            int32_t iValue;
            char pszProgressName[1024];
            if (pAchievement->GetGoal() > 1) {
                V_snprintf(pszProgressName, 1024, "%s_STAT", pAchievement->GetName());
                if (g_SteamGameServerAPIContext.SteamGameServerStats()->GetUserStat(steamIDPlayer, pszProgressName, &iValue))
                    pAchievement->m_iCount = iValue;
                else
                    DevMsg("ISteamGameServerStats::GetStat failed to get progress value from Steam for achievement %s\n", pszProgressName);
            }
            if (pAchievement->HasComponents()) {
                V_snprintf(pszProgressName, 1024, "%s_COMP", pAchievement->GetName());
                if (g_SteamGameServerAPIContext.SteamGameServerStats()->GetUserStat(steamIDPlayer, pszProgressName, &iValue)) {
                    pAchievement->m_iComponentBits = iValue;
                    pAchievement->m_iCount = CountBitsSet(pAchievement->m_iComponentBits);
                } else {
                    DevMsg("ISteamGameServerStats::GetStat failed to get component value from Steam for achievement %s\n", pszProgressName);
                }
            }
        }

        pAchievement->EvaluateNewAchievement();
    }

    IGameEvent* event = g_pGameEventManager->CreateEvent("user_data_downloaded");
    if (event)
        g_pGameEventManager->FireEvent(event, true);
}

// server.dll:0x097b40 (342 B)
void CServerAchievementManager::SaveGlobalState(int nPlayer) {
    CPlayerAchievementState* pPlayerAchievements = FindPlayerState(nPlayer);
    if (!pPlayerAchievements || !g_SteamGameServerAPIContext.SteamGameServerStats())
        return;

    CSteamID steamIDPlayer(pPlayerAchievements->m_ulSteamID);
    if (steamIDPlayer.IsValid())
        g_SteamGameServerAPIContext.SteamGameServerStats()->StoreUserStats(steamIDPlayer);
}

// server.dll:0x0976d0 (600 B)
void CPlayerAchievementState::OnUserStatsStored(GSStatsStored_t* pUserStatsStored) {
    CSteamID steamIDPlayer(m_ulSteamID);
    if (!steamIDPlayer.IsValid() || steamIDPlayer.ConvertToUint64() != pUserStatsStored->m_steamIDUser)
        return;

    if (pUserStatsStored->m_eResult != k_EResultOK) {
        DevMsg("CPlayerAchievementState: failed to upload stats to Steam, EResult %d\n", pUserStatsStored->m_eResult);
        return;
    }

    if (m_AchievementsAwarded.Count() > 0)
        m_AchievementsAwarded.Remove(0);

    FOR_EACH_MAP(m_mapAchievement, iAchievement) {
        CBaseAchievement* pAchievement = m_mapAchievement[iAchievement];
        if (!pAchievement->IsAchieved())
            pAchievement->OnSteamUserStatsStored();
    }
}

// server.dll:0x096060 (353 B)
CPlayerAchievementState::CPlayerAchievementState(int32_t nPlayerID, CSteamID steamID)
    : m_CallbackUserStatsReceived(this, &CPlayerAchievementState::OnUserStatsReceived),
      m_CallbackUserStatsStored(this, &CPlayerAchievementState::OnUserStatsStored) {
    m_nUnknownb8 = 0;
    m_bDirty = false;
    m_ulSteamID = steamID.ConvertToUint64();
    m_nPlayerID = nPlayerID;
    if (m_mapAchievement.Count() <= 1)
        m_mapAchievement.SetLessFunc(AchievementIdLess);
}
