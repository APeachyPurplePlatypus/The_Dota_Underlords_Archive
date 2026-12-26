#pragma once
// The scene world of a world group, as some twenty functions expand it (client.dll:0x28c0c0, 0x1e291c, 0x24ffe0, 0x276369, 0x5c7f0a).
// guess: the name; group 0 is the world of the render service. The key type of the map is WorldGroupId_t: with a plain uint32_t the
// search loop keeps the group id in another register than the shipped code (client.dll:0x5c7f0a).

#include "interfaces/irenderservice.h"
#include "secondary_scene_worlds.h"

inline ISceneWorld* GetSceneWorldForGroup(WorldGroupId_t worldGroupId) {
    if (worldGroupId.m_nHashCode == 0)
        return g_pRenderService->GetDefaultSceneWorld();
    int i = FindSecondarySceneWorld(worldGroupId);
    return i != CSecondarySceneWorldMap::InvalidIndex() ? g_SecondarySceneWorlds[i].m_pSceneWorld : nullptr;
}
