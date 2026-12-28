// src: RTTI - CGameEntitySystem slot 16, GetSpawnGroupWorldId in the public SDK.
#include "source2/gameentitysystem.h"
#include "source2/server_spawngroup_mgr.h"
#include "source2/client_fake_spawn_group.h"

WorldGroupId_t CGameEntitySystem::GetSpawnGroupWorldId(SpawnGroupHandle_t hSpawnGroup) {
    SpawnGroupEntry_t* pEntry = g_pSpawnGroupMgr->FindSpawnGroup(hSpawnGroup);
    constexpr uint32_t missingWorldGroup = 0;
    if (pEntry) {
        CSpawnGroupDesc description;
        pEntry->m_pSpawnGroup->CopySpawnGroupDesc(&description);
        return description.m_nFlags70;
    }
    return missingWorldGroup;
}
