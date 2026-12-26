// src: RTTI (CScenePrecacheSystem & CCombatCharVisCache scalar deleting dtors = 4 rows / 504 B:
//            server.dll:0x6eaae0/client.dll:0x5de470 & server.dll:0x7c3d80/client.dll:0x7a61a0).
// Canonical recipe: area=game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/scene_precache_vis_systems.h"

// The destructors call both out of line; declared here and not in the header, because the first is of a general type.
template <> void CUtlRBTree<int, uint16_t>::Purge(); // src: server.dll:0x71cc60
template <> void VisCacheTree_t::Purge();

CScenePrecacheSystem::CScenePrecacheSystem() = default;
CCombatCharVisCache::CCombatCharVisCache() = default;

// src: server.dll:0x71c430
template CScenePrecacheSystem*
CGameSystemReallocatingFactory<CScenePrecacheSystem>::CreateGameSystem();
