// src: RTTI .?AVCRenderGameSystem@@, vtable server.dll:0xe36310 slot 4 (GameShutdown);
//      console command "dump_secondary_scene_worlds" (client.dll:0x2c2630) for the map and entry names.
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_SECONDARY_SCENE_WORLDS_EXTERN
#include "source2/secondary_scene_worlds.h"
#include "source2/server_rendergamesystem.h"

// guess: name, matches 0x4018b0_CRenderGameSystem_PreSpawnGroupLoad.cpp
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

// server.dll:0x401640 (620 B): destroys all secondary scene worlds and clears the map on game shutdown.
void CRenderGameSystem::GameShutdown(const EventGameShutdown_t& msg) {
    FOR_EACH_MAP(g_SecondarySceneWorlds, i) {
        DestroySecondarySceneWorld(g_SecondarySceneWorlds.Key(i));
    }
    g_SecondarySceneWorlds.RemoveAll();
}
