// src: RTTI .?AVCRenderGameSystem@@ slots 14 and 17; the client has the same functions (client.dll:0x2c2250, 0x2c2460).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_spawngroup_mgr.h"
#include "source2/client_fake_spawn_group.h" // CSpawnGroupDesc
#include "source2/physics_game_system.h"     // the spawn group events
#include "source2/secondary_scene_worlds.h"
#include "source2/server_rendergamesystem.h"

// guess: names, as in the client, where both are functions of their own (client.dll:0x2cc2b0, 0x2caba0)
inline int GetSpawnGroupWorldType(SpawnGroupHandle_t hSpawnGroup) {
    SpawnGroupEntry_t* pEntry = g_pSpawnGroupMgr->FindSpawnGroup(hSpawnGroup);
    if (pEntry && pEntry->m_pSpawnGroup)
        return pEntry->m_pSpawnGroup->VFunc_8();
    return 0;
}

inline WorldGroupId_t GetWorldGroupId(SpawnGroupHandle_t hSpawnGroup) {
    SpawnGroupEntry_t* pEntry = g_pSpawnGroupMgr->FindSpawnGroup(hSpawnGroup);
    if (pEntry) {
        CSpawnGroupDesc desc;
        pEntry->m_pSpawnGroup->CopySpawnGroupDesc(&desc);
        return desc.m_nFlags70;
    }
    return 0;
}

// guess: name
inline void DestroySecondarySceneWorld(WorldGroupId_t worldGroupId) {
    int nWorld = FindSecondarySceneWorld(worldGroupId);
    if (nWorld == g_SecondarySceneWorlds.InvalidIndex()) {
        return;
    }
    SecondarySceneWorld_t& world = g_SecondarySceneWorlds[nWorld];
    if (world.m_pSceneWorld) {
        g_pSceneSystem->DestroySceneWorld(world.m_pSceneWorld);
        world.m_pSceneWorld = nullptr;
    }
}

// server.dll:0x4018b0 (696 B): one reference to the scene world of the spawn group's world group; the first one creates the world.
void CRenderGameSystem::PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) {
    if (!msg.m_hSpawnGroup || GetSpawnGroupWorldType(msg.m_hSpawnGroup)) {
        return;
    }
    WorldGroupId_t worldGroupId = GetWorldGroupId(msg.m_hSpawnGroup);
    if (!worldGroupId.m_nHashCode) {
        return;
    }

    int nWorld = FindSecondarySceneWorld(worldGroupId);
    if (nWorld == g_SecondarySceneWorlds.InvalidIndex()) {
        SecondarySceneWorld_t world = {};
        world.m_pSceneWorld = g_pSceneSystem->CreateSceneWorld(ValueOrUnknown(GetWorldGroupName(worldGroupId)));
        nWorld = g_SecondarySceneWorlds.Insert(worldGroupId, world);
    }
    ++g_SecondarySceneWorlds[nWorld].m_nRefCount;
}

// server.dll:0x401b70 (513 B)
void CRenderGameSystem::PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) {
    if (!msg.m_hSpawnGroup || GetSpawnGroupWorldType(msg.m_hSpawnGroup)) {
        return;
    }
    WorldGroupId_t worldGroupId = GetWorldGroupId(msg.m_hSpawnGroup);
    if (!worldGroupId.m_nHashCode) {
        return;
    }

    int nWorld = FindSecondarySceneWorld(worldGroupId);
    if (nWorld == g_SecondarySceneWorlds.InvalidIndex()) {
        return;
    }
    if (--g_SecondarySceneWorlds[nWorld].m_nRefCount == 0) {
        DestroySecondarySceneWorld(worldGroupId);
        g_SecondarySceneWorlds.RemoveAt(nWorld);
    }
}
