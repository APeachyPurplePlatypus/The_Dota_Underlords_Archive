// src: public SDK baseachievement.cpp CBaseAchievement::FireGameEvent and PostRestoreSavedGame (same bodies); str
//      "teamplay_round_win", "full_round"; imp steam_api64.dll!SteamInternal_ContextInit.
#include "../../include/source2/server_base_achievement.h"

#define ACH_FILTER_FULL_ROUND_ONLY 0x0400 // public SDK

extern "C" __declspec(dllimport) void* SteamInternal_ContextInit(void* pContextInitData);

class ISteamUserStats {
public:
    virtual void StatsSlot0() = 0; virtual void StatsSlot1() = 0; virtual void StatsSlot2() = 0;
    virtual void StatsSlot3() = 0; virtual void StatsSlot4() = 0; virtual void StatsSlot5() = 0;
    virtual bool GetAchievement(const char* pchName, bool* pbAchieved) = 0; // slot 6 (+0x30) Steamworks SDK
};

extern void* g_SteamUserStatsContext[]; // src: server.dll:0x11380a8 (init function, counter, interface pointer)

// Steamworks SDK steam_api_internal.h accessor
inline ISteamUserStats* SteamUserStats() {
    return *static_cast<ISteamUserStats**>(SteamInternal_ContextInit(g_SteamUserStatsContext));
}

// server.dll:0x095350
void CBaseAchievement::FireGameEvent(IGameEvent* event) {
    if (!IsActive())
        return;

    // if the achievement only applies to a specific map, and it's not the current map, skip it
    if (m_pMapNameFilter && strcmp(m_pAchievementMgr->GetMapName(), m_pMapNameFilter) != 0)
        return;

    const char* name = event->GetName();
    if (strcmp(name, "teamplay_round_win") == 0) {
        if (m_iFlags & ACH_FILTER_FULL_ROUND_ONLY) {
            if (event->GetBool("full_round", false) == false)
                return;
        }
    }

    // let derived class handle it
    FireGameEvent_Internal(event);
}

// server.dll:0x095ab0
void CBaseAchievement::PostRestoreSavedGame() {
    if (SteamUserStats()) {
        bool bAchieved;
        SteamUserStats()->GetAchievement(GetName(), &bAchieved);
        m_bAchieved = bAchieved;
    }

    if (!IsAchieved() && m_iGoal > 0 && m_iCount >= m_iGoal)
        AwardAchievement(m_nUserSlot);
}
