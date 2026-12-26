// The maps of CPhysicsGameSystem (physics_game_system.h).
// src: RTTI .?AUPhysicsWorld_t@CPhysicsGameSystem@@ (the vtable that the element destructor stores); the destructor of the game system calls
//      this on m_mapSpawnGroupWorlds (server.dll:0x3f6717)
#include "source2/physics_game_system.h"

typedef CUtlMap<CUtlStringToken, CPhysicsGameSystem::PhysicsWorld_t> PhysicsWorldMap_t;

// server.dll:0x4116b0 / client.dll:0x2d2400: the destructor of its tree
template PhysicsWorldMap_t::CTree::~CUtlRBTree();

// src: the destructor of the game system calls this on m_mapSpawnGroups (+0x20)
typedef CUtlMap<uint32_t, CPhysicsGameSystem::PhysicsSpawnGroups_t> PhysicsSpawnGroupMap_t;

// server.dll:0x4146b0 / client.dll:0x2d7920: Purge of its tree
template void PhysicsSpawnGroupMap_t::CTree::Purge();
