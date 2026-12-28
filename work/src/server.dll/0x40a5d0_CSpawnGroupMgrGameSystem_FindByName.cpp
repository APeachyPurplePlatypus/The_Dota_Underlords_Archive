// src: RTTI CSpawnGroupMgrGameSystem; import vstdlib/tier0 V_AreFileNamesEqual. guess: all function names
#include "source2/server_spawngroup_mgr.h"

extern "C" __declspec(dllimport) bool V_AreFileNamesEqual(const char* pszA, const char* pszB, int nFlags);

typedef CUtlMap<SpawnGroupHandle_t, SpawnGroupEntry_t*> SpawnGroupMap_t;

// server.dll:0x40a5d0 (396 B)
SpawnGroupEntry_t* CSpawnGroupMgrGameSystem::FindSpawnGroupByName(const char* pszName)
{
    const SpawnGroupMap_t& mapGroups = g_pSpawnGroupMgr->m_mapGroups;
    for (SpawnGroupMap_t::IndexType_t i = mapGroups.FirstInorder(); i != mapGroups.InvalidIndex(); i = mapGroups.NextInorder(i)) {
        const SpawnGroupEntry_t* pEntry = mapGroups[i];
        if (!pEntry->m_bNamed)
            continue;
        if (V_AreFileNamesEqual(pEntry->m_pSpawnGroup->GetName(), pszName, 0))
            return mapGroups[i];
    }
    return nullptr;
}

// server.dll:0x40a760 (395 B)
SpawnGroupHandle_t CSpawnGroupMgrGameSystem::FindSpawnGroupHandleByName(const char* pszName)
{
    const SpawnGroupMap_t& mapGroups = m_mapGroups;
    for (SpawnGroupMap_t::IndexType_t i = mapGroups.FirstInorder(); i != mapGroups.InvalidIndex(); i = mapGroups.NextInorder(i)) {
        const SpawnGroupEntry_t* pEntry = mapGroups[i];
        if (!pEntry->m_bNamed)
            continue;
        if (V_AreFileNamesEqual(pEntry->m_pSpawnGroup->GetName(), pszName, 0))
            return mapGroups.Key(i);
    }
    return 0;
}
