// src: RTTI (.?AVCItem@@, .?AVCDefaultPlayerPickupVPhysics@@ in server.dll, secondary vtable 0xf45018 slot 3);
//      schema (work/schemas/server.dll.json: CItem 0x878, base CBaseAnimating 0x7a0 + CDefaultPlayerPickupVPhysics);
//      public Source SDK items.cpp (CItem::OnPhysGunDrop -> UseTriggerBounds(true, 24)) & collisionproperty.cpp.
// Reconstructed CItem::OnPhysGunDrop adjustor thunk (server.dll:0x873ee0, 199 B).

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"
#include "source2/networkvar.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_usSolidFlags)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_triggerBloat)

enum {
    FSOLID_USE_TRIGGER_BOUNDS = 0x0002,
    EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS = 1 << 14,
    ITEM_PICKUP_BOX_BLOAT = 24
};

inline CBaseEntity* CollisionOuter(const CCollisionProperty* pCollision) {
    return static_cast<CBaseEntity*>(pCollision->m_pOuter);
}

inline void MarkCollisionSurroundingBoundsDirty(CCollisionProperty* pCollision) {
    if (CollisionOuter(pCollision)->IsWorld()) {
        return;
    }
    CollisionOuter(pCollision)->m_iEFlags |= EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS;
    pCollision->MarkPartitionHandleDirty();
    CollisionOuter(pCollision)->m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60;
}

template <class Changer, class Type>
static inline const Type& SetNetworkVarRef(Type& var, const Type& val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
    return var;
}

inline void CollisionProp_SetSolidFlags(CCollisionProperty* pCollision, uint8_t nFlags) {
    int nOldFlags = pCollision->m_usSolidFlags;
    SetNetworkVarRef<CCollisionProperty_NetworkVar_m_usSolidFlags>(pCollision->m_usSolidFlags, nFlags);
    if (nOldFlags == pCollision->m_usSolidFlags) {
        return;
    }
    if ((nOldFlags & FSOLID_USE_TRIGGER_BOUNDS) != (pCollision->m_usSolidFlags & FSOLID_USE_TRIGGER_BOUNDS)) {
        MarkCollisionSurroundingBoundsDirty(pCollision);
    }
}

inline void CollisionProp_AddSolidFlags(CCollisionProperty* pCollision, int nFlags) {
    CollisionProp_SetSolidFlags(pCollision, static_cast<uint8_t>(pCollision->m_usSolidFlags | nFlags));
}

inline void CollisionProp_UseTriggerBounds(CCollisionProperty* pCollision, bool bEnable, float flBloat) {
    SetNetworkVar<CCollisionProperty_NetworkVar_m_triggerBloat>(
        pCollision->m_triggerBloat, static_cast<uint8_t>(flBloat));
    if (bEnable) {
        CollisionProp_AddSolidFlags(pCollision, FSOLID_USE_TRIGGER_BOUNDS);
    }
}

class CItem : public CBaseAnimating, public CDefaultPlayerPickupVPhysics {
public:
    void OnPhysGunDrop(CBasePlayer* pPhysGunUser, int reason) override;

    CEntityOutput m_OnPlayerTouch;      // +0x7a8
    uint64_t m_bActivateWhenAtRest;     // +0x7d0
    CEntityOutput m_OnCacheInteraction; // +0x7d8
    CEntityOutput m_OnPlayerPickup;     // +0x800
    CEntityOutput m_OnPlayerPulled;     // +0x828
    Vector m_vOriginalSpawnOrigin;      // +0x850
    QAngle m_vOriginalSpawnAngles;      // +0x85c
    bool m_bPhysStartAsleep;            // +0x868
    uint8_t m_bPhysStartAsleepRest[7];  // +0x869
    uint64_t m_nItemRuntimeFlags;       // +0x870
};
static_assert(sizeof(CItem) == 0x878, "CItem size");

// server.dll:0x873ee0 (199 B)
void CItem::OnPhysGunDrop(CBasePlayer* pPhysGunUser, int reason) {
    (void)pPhysGunUser;
    (void)reason;
    CollisionProp_UseTriggerBounds(&m_Collision, true, static_cast<float>(ITEM_PICKUP_BOX_BLOAT));
}
