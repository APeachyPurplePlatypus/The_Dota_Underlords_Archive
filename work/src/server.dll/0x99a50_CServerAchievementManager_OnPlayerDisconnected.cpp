// src: RTTI CServerAchievementManager (IAchievementMgr vtable at +0x20, slot 18); counterpart of OnPlayerConnected (0x0997c0)
#include "../../include/source2/server_achievements.h"

// server.dll:0x99a50
void CServerAchievementManager::OnPlayerDisconnected(CBasePlayer* pPlayer) {
    if (!pPlayer || pPlayer->IsFakeClient())
        return;

    SaveGlobalStateIfDirty();

    if (MgrSlot43())
        return;

    int nPlayer = GetPlayerID(pPlayer);
    int i = m_mapAchievement.FindKey(nPlayer);
    if (i != m_mapAchievement.InvalidIndex())
        m_mapAchievement.RemoveAt(i);
}
