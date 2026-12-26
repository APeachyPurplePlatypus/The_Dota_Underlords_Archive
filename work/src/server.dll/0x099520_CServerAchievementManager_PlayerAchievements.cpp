// src: RTTI .?AVCServerAchievementManager@@ : IAchievementMgr vtable slots 0, 1, 4, 12; public Source SDK 2013
//      iachievementmgr.h (names)
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_achievements.h"
#include "../../include/source2/server_base_achievement.h"

// server.dll:0x099520 (206 B)
IAchievementInterface* CServerAchievementManager::GetAchievementByIndex(int nIndex, int nPlayer)
{
    CPlayerAchievementState* pPlayerAchievements = FindPlayerState(nPlayer);
    if (!pPlayerAchievements)
        return nullptr;
    return pPlayerAchievements->m_vecAchievement[nIndex];
}

// server.dll:0x0995f0 (209 B)
IAchievementInterface* CServerAchievementManager::GetAchievementByDisplayOrder(int nOrder, int nPlayer)
{
    CPlayerAchievementState* pPlayerAchievements = FindPlayerState(nPlayer);
    if (!pPlayerAchievements)
        return nullptr;
    return pPlayerAchievements->m_vecAchievementInOrder[nOrder];
}

// server.dll:0x0996d0 (192 B)
int CServerAchievementManager::GetAchievementCount(int nPlayer)
{
    CPlayerAchievementState* pPlayerAchievements = FindPlayerState(nPlayer);
    if (!pPlayerAchievements)
        return 0;
    return pPlayerAchievements->m_vecAchievement.Count();
}

// server.dll:0x099cb0 (182 B)
void CServerAchievementManager::SetDirty(bool bDirty, int nPlayer)
{
    CPlayerAchievementState* pPlayerAchievements = FindPlayerState(nPlayer);
    if (pPlayerAchievements)
        pPlayerAchievements->m_bDirty = bDirty;
}
