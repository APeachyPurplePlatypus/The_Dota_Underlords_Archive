// src: RTTI CSpawnGroupMgrGameSystem. guess: all function names
#include "../../include/source2/server_spawngroup_mgr.h"

// server.dll:0x40a500 (202 B)
SpawnGroupEntry_t* CSpawnGroupMgrGameSystem::FindSpawnGroup(SpawnGroupHandle_t hSpawnGroup)
{
    int i = m_mapGroups.FindKey(hSpawnGroup);
    if (i == m_mapGroups.InvalidIndex())
        return nullptr;
    return m_mapGroups[i];
}

// server.dll:0x408ab0 (229 B)
void CSpawnGroupMgrGameSystem::ForwardToSlot10(SpawnGroupHandle_t hSpawnGroup, void* pArgument)
{
    SpawnGroupEntry_t* pEntry = g_pSpawnGroupMgr->FindSpawnGroup(hSpawnGroup);
    if (pEntry)
        pEntry->m_pSpawnGroup->VFunc_10(pArgument);
}

// server.dll:0x40ce60 (236 B)
void CSpawnGroupMgrGameSystem::ForwardToSlot23(SpawnGroupHandle_t hSpawnGroup, int nArgument)
{
    SpawnGroupEntry_t* pEntry = g_pSpawnGroupMgr->FindSpawnGroup(hSpawnGroup);
    if (pEntry && pEntry->m_pSpawnGroup)
        pEntry->m_pSpawnGroup->VFunc_23(nArgument);
}
