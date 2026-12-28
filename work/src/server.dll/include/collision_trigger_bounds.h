#pragma once
// CCollisionProperty::UseTriggerBounds as the server code expands it.
// src: public Source SDK collisionproperty.cpp and collisionproperty.h; server.dll:0x873d70, 0x7c6a60
#include "../../../include/source2/networkvar.h"
#include "../../../include/source2/server_entities.h"
#include "networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_usSolidFlags)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_triggerBloat)

// public Source SDK const.h
enum { FSOLID_USE_TRIGGER_BOUNDS = 0x0002, EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS = 1 << 14 };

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
