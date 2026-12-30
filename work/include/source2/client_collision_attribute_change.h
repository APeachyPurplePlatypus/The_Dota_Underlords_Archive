#pragma once
// Changing the collision attribute of a client entity: the field is written, then the owner takes the new rules over.
// src: client.dll:0x7f7ca0, 0x7a1520, 0x832a80 (expansions); the names follow server_collision_attribute_change.h, whose
//      functions also report the change to the network. guess: all names, except the public Source 2 SDK FCOLLISION_FUNC_* bits.
#include "source2/client_entities.h"

enum {
    // public Source 2 SDK FCOLLISION_FUNC_ENABLE_* bits
    COLLISION_FUNCTION_SOLID_CONTACT = 1,
    COLLISION_FUNCTION_TRACE_QUERY = 2,
    COLLISION_FUNCTION_TOUCH_EVENT = 4,
    COLLISION_FUNCTION_MASK_DEFAULT = 7,
    COLLISION_INTERACTS_SOLID_BRUSH = 0x4000, // bit 14 of m_nInteractsAs, client.dll:0x7a1544 (world)
};

void CollisionProp_SetSolid(CCollisionProperty* pCollision, int8_t nSolidType); // src: client.dll:0x833970; public SDK CCollisionProperty::SetSolid
// src: client.dll:0x833180; server twin server.dll:0x8044c0
void CollisionProp_SetSolidParams(CCollisionProperty* pCollision, int nSolidType, int nCollisionGroup, bool bUpdate);

// The change scope of the server, without the report to the network.
class CCollisionAttributeChange {
public:
    explicit CCollisionAttributeChange(CCollisionProperty* pCollision) : m_pCollision(pCollision) {}
    VPhysicsCollisionAttribute_t& Attribute() { return m_pCollision->m_collisionAttribute; }

private:
    CCollisionProperty* m_pCollision;
};

inline void CollisionProp_RulesChanged(CCollisionProperty* pCollision) {
    static_cast<C_BaseEntity*>(pCollision->m_pOuter)->CollisionRulesChanged();
}

inline void CollisionProp_AddFunctionMask(CCollisionProperty* pCollision, int8_t nMask) {
    CCollisionAttributeChange change(pCollision);
    if ((change.Attribute().m_nCollisionFunctionMask.m_Value & nMask) != nMask) {
        change.Attribute().m_nCollisionFunctionMask.m_Value |= nMask;
        CollisionProp_RulesChanged(pCollision);
    }
}

inline bool CollisionProp_RemoveFunctionMask(CCollisionProperty* pCollision, int8_t nMask) {
    CCollisionAttributeChange change(pCollision);
    if (change.Attribute().m_nCollisionFunctionMask.m_Value & nMask) {
        change.Attribute().m_nCollisionFunctionMask.m_Value &= ~nMask;
        CollisionProp_RulesChanged(pCollision);
        return true;
    }
    return false;
}

// True when the bit was set: client.dll:0x771352 stores that result.
inline bool CollisionProp_DisableSolidContact(CCollisionProperty* pCollision) {
    return CollisionProp_RemoveFunctionMask(pCollision, COLLISION_FUNCTION_SOLID_CONTACT);
}

inline void CollisionProp_AddInteractsAs(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsAs.m_Value |= nLayers;
    CollisionProp_RulesChanged(pCollision);
}

inline void CollisionProp_RemoveInteractsAs(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsAs.m_Value &= ~nLayers;
    CollisionProp_RulesChanged(pCollision);
}

inline void CollisionProp_AddInteractsWith(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsWith.m_Value |= nLayers;
    CollisionProp_RulesChanged(pCollision);
}

inline void CollisionProp_AddInteractsExclude(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsExclude.m_Value |= nLayers;
    CollisionProp_RulesChanged(pCollision);
}

inline void CollisionProp_RemoveInteractsExclude(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsExclude.m_Value &= ~nLayers;
    CollisionProp_RulesChanged(pCollision);
}

// The group decides two layer bits of the entity; groups 2 and 14 leave them as they are.
inline void CollisionAttribute_SetGroup(VPhysicsCollisionAttribute_t& attribute, const uint8_t& nGroup) {
    attribute.m_nCollisionGroup.m_Value = nGroup;
    if (nGroup == 5) {
        attribute.m_nInteractsAs.m_Value &= ~0x20000ll;
        attribute.m_nInteractsAs.m_Value |= 0x100000;
    } else if (nGroup != 2 && nGroup != 14) {
        attribute.m_nInteractsAs.m_Value |= 0x20000;
        attribute.m_nInteractsAs.m_Value &= ~0x100000ll;
    }
}

inline void CollisionProp_CollisionGroupChanged(CCollisionProperty* pCollision) {
    CCollisionAttributeChange change(pCollision);
    CollisionAttribute_SetGroup(change.Attribute(), pCollision->m_CollisionGroup);
    CollisionProp_RulesChanged(pCollision);
}

// public Source SDK CBaseEntity::SetCollisionGroup: outer int check, then CNetworkVariableBase::Set compares the stored byte
// before assigning (client.dll:0x7f7ca0, 0x7f7150).
inline void CollisionProp_SetCollisionGroup(CCollisionProperty* pCollision, int nCollisionGroup) {
    if (static_cast<int>(pCollision->m_CollisionGroup) != nCollisionGroup) {
        const uint8_t nByte = static_cast<uint8_t>(nCollisionGroup);
        if (pCollision->m_CollisionGroup != nByte) {
            pCollision->m_CollisionGroup = nByte;
        }
        CollisionProp_CollisionGroupChanged(pCollision);
    }
}
