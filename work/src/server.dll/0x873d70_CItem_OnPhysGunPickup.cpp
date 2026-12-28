// src: RTTI CItem, secondary physics pickup vtable slot 2 (server.dll:0x873d70).
// src: guess - pickup reason and expanded trigger size from the collision update.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_item_generic.h"
#include "source2/physics_game_system.h"
#include "source2/collision_property_inlines.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_usSolidFlags)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_triggerBloat)

static CBaseEntity* CollisionOuter(const CCollisionProperty& collision) {
    return static_cast<CBaseEntity*>(collision.m_pOuter);
}

static void SetSolidFlags(CCollisionProperty& collision, uint8_t flags) {
    int oldFlags = collision.m_usSolidFlags;
    SetNetworkVar<CCollisionProperty_NetworkVar_m_usSolidFlags>(collision.m_usSolidFlags, flags);
    if (oldFlags == collision.m_usSolidFlags)
        return;
    if ((oldFlags & FSOLID_USE_TRIGGER_BOUNDS) == (collision.m_usSolidFlags & FSOLID_USE_TRIGGER_BOUNDS))
        return;
    if (CollisionOuter(collision)->IsWorld())
        return;

    CollisionOuter(collision)->m_iEFlags |= EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS;
    collision.MarkPartitionHandleDirty();
    constexpr uint32_t boundsChangedTransmitFlags = 0x60;
    CollisionOuter(collision)->m_NetworkTransmitComponent.m_nTransmitFlags |= boundsChangedTransmitFlags;
}

static void ExpandPickupBounds(CCollisionProperty& collision) {
    constexpr uint8_t pickupBloat = 48;
    SetNetworkVar<CCollisionProperty_NetworkVar_m_triggerBloat>(collision.m_triggerBloat, pickupBloat);
    SetSolidFlags(collision, collision.m_usSolidFlags | FSOLID_USE_TRIGGER_BOUNDS);
}

void CItem::OnPhysGunPickup(CBasePlayer* pPhysGunUser, int reason) {
    constexpr int PICKED_UP_BY_CANNON = 0;
    m_OnCacheInteraction.FireOutput(pPhysGunUser, this);
    if (reason != PICKED_UP_BY_CANNON)
        return;

    ExpandPickupBounds(m_Collision);
    if (m_pConstraint) {
        uint32_t hSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0;
        auto* world = g_pPhysicsGameSystem->GetWorld(m_worldGroupId, hSpawnGroup);
        world->m_pWorld->DestroyConstraint(m_pConstraint);
        m_pConstraint = nullptr;
    }
}
