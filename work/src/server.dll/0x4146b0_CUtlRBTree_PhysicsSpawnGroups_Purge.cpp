// src: RTTI (.?AVCPhysicsGameSystem@@); public SDK tier1/utlrbtree.h Purge;
//      called by ~CPhysicsGameSystem (server.dll:0x3f61e0 @ 0x3f6720);
//      server.dll:0x4146b0 (362 B, 3 chunks) CUtlRBTree<CUtlMap<uint32_t, PhysicsSpawnGroups_t>::Node_t, unsigned short, ...>::Purge.
#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlmap.h"

struct InfoForResourceTypeWorld_t;
class IVPhysics2World;

// Layout matches CPhysicsGameSystem::PhysicsSpawnGroups_t (physics_game_system.h:204)
// with the strong world-model handle typed as CStrongHandle for destructor expansion.
struct alignas(16) PhysicsSpawnGroupEntry_t {
    CStrongHandle<InfoForResourceTypeWorld_t> m_hWorldModel; // +0x00
    IVPhysics2World* m_pWorld;                               // +0x08
    bool m_bFlag;                                            // +0x10
    void* m_pExtra;                                          // +0x18
    alignas(16) float m_Transform[8];                        // +0x20
};
static_assert(sizeof(PhysicsSpawnGroupEntry_t) == 0x40, "PhysicsSpawnGroupEntry_t size");

typedef CUtlMap<uint32_t, PhysicsSpawnGroupEntry_t> PhysicsSpawnGroupMap_t;
static_assert(sizeof(PhysicsSpawnGroupMap_t::CTree::Node_t) == 0x60, "RBTree node size");

// server.dll:0x4146b0 (362 B, 3 chunks)
template void PhysicsSpawnGroupMap_t::CTree::Purge();
