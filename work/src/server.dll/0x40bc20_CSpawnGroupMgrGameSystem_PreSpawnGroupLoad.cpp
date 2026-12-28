// src: RTTI - CSpawnGroupMgrGameSystem, IGameSystem slot 14 at server.dll:0x40bc20.
#include "source2/interfaces/ivengineserver2.h"
#include "source2/server_spawngroup_mgr.h"
#include "source2/physics_game_system.h"

void CSpawnGroupMgrGameSystem::PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg)
{
    if (msg.m_sSpawnGroupName.IsEmpty() || !msg.m_sLandmarkName.IsEmpty())
        return;

    const SpawnGroupHandle_t hGroup = msg.m_hSpawnGroup;
    const int index = m_mapGroups.FindKey(hGroup);
    SpawnGroupEntry_t* pEntry = index == m_mapGroups.InvalidIndex() ? nullptr : m_mapGroups[index];
    if (pEntry)
        pEntry->m_pWorld = engine->GetPVS(msg.m_hSpawnGroup);
}
