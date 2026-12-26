// src: RTTI .?AVCRenderGameSystem@@, vtable client.dll:0xd79008 (slot 4 0x2c1f50, slot 14 0x2c2250, slot 17 0x2c2460); console command
//      "dump_secondary_scene_worlds" (0x2c2630) for the names of the map and its entries.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_spawngroup_mgr.h"
#include "source2/particleslib_p14.h"
#include "source2/physics_game_system.h" // the spawn group events
#include "source2/secondary_scene_worlds.h"
#include "source2/server_rendergamesystem.h"

// src: client.dll:0xbc7300 constructs it, 0xc80950 is the exit handler. guess: name
class CClientParticleMgr : public CParticleMgrCleanup {
public:
    CClientParticleMgr();  // src: client.dll:0xbc7300
    ~CClientParticleMgr(); // src: client.dll:0xbc7380
    uint8_t m_Opaque20[0x90]; // +0x20..+0xb0 // RULE-EXCEPTION: filler-member, members of CParticleMgr that are not used here (particleslib.h)
};

static inline CClientParticleMgr* ParticleMgr() {
    static CClientParticleMgr s_ParticleMgr; // src: client.dll:0x119e050
    return &s_ParticleMgr;
}

// Removes the particle effects of a world, then the world. guess: name
static inline void DestroySecondarySceneWorld(WorldGroupId_t worldGroupId) {
    int nWorld = FindSecondarySceneWorld(worldGroupId);
    if (nWorld == g_SecondarySceneWorlds.InvalidIndex()) {
        return;
    }
    SecondarySceneWorld_t& world = g_SecondarySceneWorlds[nWorld];
    if (world.m_pSceneWorld) {
        ParticleMgr()->RemoveEffectsByDef(world.m_pSceneWorld);
        g_pSceneSystem->DestroySceneWorld(world.m_pSceneWorld);
        world.m_pSceneWorld = nullptr;
    }
}

// client.dll:0x2c2250 (525 B): one reference to the scene world of the spawn group's world group; the first one creates the world.
void CRenderGameSystem::PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) {
    if (!msg.m_hSpawnGroup || g_pSpawnGroupMgr->GetSpawnGroupWorldType(msg.m_hSpawnGroup)) {
        return;
    }
    WorldGroupId_t worldGroupId = g_pSpawnGroupMgr->GetWorldGroupId(msg.m_hSpawnGroup);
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

// client.dll:0x2c2460 (461 B)
void CRenderGameSystem::PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) {
    if (!msg.m_hSpawnGroup || g_pSpawnGroupMgr->GetSpawnGroupWorldType(msg.m_hSpawnGroup)) {
        return;
    }
    WorldGroupId_t worldGroupId = g_pSpawnGroupMgr->GetWorldGroupId(msg.m_hSpawnGroup);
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

// One link with the functions whose bodies the shipped callers knew: the two lookups do not read `this`, so no register is
// loaded for it, and the vtable of the destructor takes the address of the event functions.
#include "0x2caba0_CSpawnGroupMgrGameSystem_GetWorldGroupId.cpp"
#include "0x2cc2b0_CSpawnGroupMgrGameSystem_GetSpawnGroupWorldType.cpp"
#include "../server.dll/0x4013f0_CRenderGameSystem_dtor.cpp"
