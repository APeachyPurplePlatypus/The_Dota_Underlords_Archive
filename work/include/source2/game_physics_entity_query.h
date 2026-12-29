#pragma once
// src: server.dll:0x74fb30..0x74fd0f (7ch, 479 B) / client.dll:0x70d9a0..0x70db7f (7ch, 479 B)
//      Point-entity spatial partition query filter and result append helper.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef CLIENT_DLL
#include "source2/client_gamemovement.h"
#include "source2/client_entities.h"
#include "source2/client_entity_handle_lookup.h"
#else
#include "source2/server_gamemovement.h"
#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"
#endif

#include "source2/game_physics_query.h"
#include "source2/physics_game_system.h"
#include "source2/tier1/utlvector.h"

// src: guess - 64-byte entity query result entry (server.dll:0x74fb30, 0x752055; client.dll:0x70d9a0)
struct PhysicsEntityQueryResult_t {
    PhysicsEntityQueryResult_t() : m_bIsStatic(false) {}

    RnCollisionAttr_t m_CollisionAttr;             // +0x00
    const CPhysSurfaceProperties* m_pSurfaceProps; // +0x20
    IPhysicsBody* m_pBody;                         // +0x28
    IPhysicsShape* m_pShape;                       // +0x30
    bool m_bIsStatic;                              // +0x38
};
static_assert(sizeof(PhysicsEntityQueryResult_t) == 0x40, "PhysicsEntityQueryResult_t size");

// src: server.dll:0x127d6d0 / client.dll:0x11602b0; guess: name
extern CUtlVector<CEntityHandle> g_vecPartitionEntityHandles;

// src: guess - helper class matching CGamePhysicsQuery point-entity query append (server.dll:0x74fb30, client.dll:0x70d9a0)
class CGamePhysicsEntityQuery {
public:
    void AddPartitionEntityIfCollides(CUtlVector<PhysicsEntityQueryResult_t>* pResults, int nPartitionIndex, const RnQueryAttr_t& queryAttr);
};
