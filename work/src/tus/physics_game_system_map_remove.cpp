// The spawn group maps of CPhysicsGameSystem: the removal fix-up of their trees
// src: see source2/physics_game_system.h
#include "source2/physics_game_system.h"

// spawn group handle -> physics of the spawn group: server.dll:0x416f10, client.dll:0x2ebbe0 (1,313 B). Reached from
// CPhysicsGameSystem::DestroySpawnGroupPhysics (server.dll:0x3f7370) through CUtlRBTree::Unlink (server.dll:0x414820).
typedef CUtlMap<uint32_t, CPhysicsGameSystem::PhysicsSpawnGroups_t> SpawnGroupMap_t;
template void CUtlRBTree<SpawnGroupMap_t::Node_t, unsigned short, SpawnGroupMap_t::CKeyLess>::RemoveRebalance(unsigned short);

// spawn group token -> physics world: server.dll:0x4176f0, client.dll:0x2ec3c0 (1,260 B). The virtual server.dll:0x3f6bf0 empties
// the map at +0x50 through CUtlRBTree::Unlink (server.dll:0x414ab0).
typedef CUtlMap<CUtlStringToken, CPhysicsGameSystem::PhysicsWorld_t> SpawnGroupWorldMap_t;
template void CUtlRBTree<SpawnGroupWorldMap_t::Node_t, unsigned short, SpawnGroupWorldMap_t::CKeyLess>::RemoveRebalance(unsigned short);
