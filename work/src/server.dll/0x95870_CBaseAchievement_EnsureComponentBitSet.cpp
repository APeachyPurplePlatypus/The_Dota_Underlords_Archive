// game/shared/baseachievement.cpp
// src: public Source SDK 2013 CBaseAchievement::EnsureComponentBitSetAndEvaluate, SetComponentBits, ShowProgressNotification;
//      str "Component %d for achievement %s found\n", "achievement_event"
#include "../../include/source2/server_base_achievement.h"
#include "../../include/source2/gameeventmanager.h"
#include "../../include/source2/server_entities.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

extern ConVar cc_achievement_debug; // src: server.dll:0x126eef0 public SDK name

extern const char g_NumBitsInNibble[16]; // src: server.dll:0xef9d78 guess: name

// guess: name; adds up a table of the 16 nibble values
inline int CountBitsSet(uint64_t nBits) {
    int nCount = 0;
    while (nBits > 0) {
        nCount += g_NumBitsInNibble[nBits & 0xf];
        nBits >>= 4;
    }
    return nCount;
}

inline void CBaseAchievement::SetComponentBits(uint64_t iComponentBits) {
    // set the bit field
    m_iComponentBits = iComponentBits;
    // count how many bits are set and save that as the count
    m_iCount = CountBitsSet(iComponentBits);

    if (m_bStoreProgressInSteam)
        m_pAchievementMgr->StoreProgressInSteam(this);
}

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

// server.dll:0x95870
void CBaseAchievement::EnsureComponentBitSetAndEvaluate(int iBitNumber) {
    if (IsAchieved())
        return;

    // calculate which bit this component corresponds to
    uint64_t iBitMask = static_cast<uint64_t>(1) << iBitNumber;

    // see if we already have gotten this component
    if (0 == (iBitMask & m_iComponentBits)) {
        if (!LocalPlayerCanEarn()) {
            Msg("Achievements disabled, ignoring achievement component for %s\n", GetName());
            return;
        }

        // new component, set the bit and increment the count
        SetComponentBits(m_iComponentBits | iBitMask);
        if (m_iCount == m_iGoal) {
            // all components found, award the achievement (and save state)
            if (!IsAchieved())
                m_pAchievementMgr->AwardAchievement(m_iAchievementID, m_nUserSlot);
        } else {
            // save our state at the next good opportunity
            m_pAchievementMgr->SetDirty(true, m_nUserSlot);

            if (cc_achievement_debug.GetInt())
                Msg("Component %d for achievement %s found\n", iBitNumber, GetName());

            ShowProgressNotification();
        }
    } else {
        if (cc_achievement_debug.GetInt())
            Msg("Component %d for achievement %s found, but already had that component\n", iBitNumber, GetName());
    }
}
