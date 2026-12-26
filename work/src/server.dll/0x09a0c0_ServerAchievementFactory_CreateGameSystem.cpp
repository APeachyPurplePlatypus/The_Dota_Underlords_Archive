// src: RTTI - server.dll CGameSystemReallocatingFactory<CServerAchievementManager>.
#include "source2/server_achievements.h"

CServerAchievementManager::CServerAchievementManager()
{
    m_szMap[0] = 0;
    m_bCheatsEverOn = false;
    m_nReserved5c = 0;
    m_mapAchievement.SetLessFunc(AchievementIdLess);
}

template CServerAchievementManager*
CGameSystemReallocatingFactory<CServerAchievementManager>::CreateGameSystem();
