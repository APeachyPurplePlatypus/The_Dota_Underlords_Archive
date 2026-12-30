// game/shared/baseachievement.cpp
// src: public Source SDK 2013 CBaseAchievement::IncrementCount;
//      str "Achievements disabled, ignoring achievement progress for %s\n",
//          "Achievement count increased for %s: %d/%d\n", "%s_STAT",
//          "ISteamUserStats::SetStat failed to set progress value in Steam for achievement %s\n",
//          "achievement_event";
//      disasm server.dll:0x095480 (709 B, chained unwind chunks 0x095480..0x095745).
// Recipe: engine/game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include "source2/server_base_achievement.h"
#include "source2/server_achievement_steam.h"
#include "source2/gameeventmanager.h"
#include "source2/server_entities.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);
extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
__declspec(dllimport) void DevMsg(const char* pMsg, ...);

extern ConVar cc_achievement_debug; // src: server.dll:0x126eef0 public SDK name

static constexpr int ACH_SAVE_GLOBAL = 0x0080; // src: public Source SDK 2013 iachievementmgr.h

inline void CBaseAchievement::ShowProgressNotification() {
    if (!ShouldShowProgressNotification())
        return;

    IGameEvent* event = g_pGameEventManager->CreateEvent("achievement_event");
    if (event) {
        event->SetString("achievement_name", GetName());
        event->SetInt("cur_val", m_iCount);
        event->SetInt("max_val", m_iGoal);
        g_pGameEventManager->FireEvent(event);
    }
}

// server.dll:0x095480 (709 B)
void CBaseAchievement::IncrementCount() {
    if (IsAchieved())
        return;

    if (!LocalPlayerCanEarn()) {
        static int nWarningCount = 0;
        if (nWarningCount++ < 10) {
            DevMsg("Achievements disabled, ignoring achievement progress for %s\n", GetName());
        }
        return;
    }

    m_iCount++;

    if (GetFlags() & ACH_SAVE_GLOBAL) {
        m_pAchievementMgr->SetDirty(true, m_nUserSlot);
    }

    if (cc_achievement_debug.GetInt()) {
        Msg("Achievement count increased for %s: %d/%d\n", GetName(), m_iCount, m_iGoal);
    }

    if (m_bStoreProgressInSteam && SteamUserStats()) {
        char szStatName[1024];
        V_snprintf(szStatName, sizeof(szStatName), "%s_STAT", GetName());
        if (!SteamUserStats()->SetStat(szStatName, m_iCount)) {
            DevMsg("ISteamUserStats::SetStat failed to set progress value in Steam for achievement %s\n", szStatName);
        }
    }

    if (m_iGoal > 0) {
        if (m_iCount >= m_iGoal) {
            if (!IsAchieved()) {
                m_pAchievementMgr->AwardAchievement(m_iAchievementID, m_nUserSlot);
            }
        } else if (m_iProgressMsgIncrement > 0 && m_iCount >= m_iProgressMsgMinimum && (m_iCount % m_iProgressMsgIncrement == 0)) {
            int iProgressShown = m_iCount / m_iProgressMsgIncrement;
            if (iProgressShown > m_iProgressShown) {
                ShowProgressNotification();
                m_iProgressShown = iProgressShown;
                m_pAchievementMgr->SetDirty(true, m_nUserSlot);
            }
        }
    }
}
