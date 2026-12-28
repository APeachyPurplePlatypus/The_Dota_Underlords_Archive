#pragma once
// Changing the collision attribute of an entity, as about 118 server.dll functions expand it: the old attribute is copied, the
// fields are written directly, the end of the change reports every field that differs, and the physics of the skeleton gets the result.
// src: server.dll:0x7f5ff0, 0x7f6100, 0x796610 (expansions), 0x40fa70, 0x806970, 0x789bc0 (callees); the copy has the vtable of
//      VPhysicsCollisionAttribute_t (0xe27d78) and is filled by its assignment 0x3dfcf0.
// Include with GAME_DLL defined: the assignment of the attribute then reports its changes as the shipped one does.
// guess: all names, except that solid contact, trace query and touch event are the public Source 2 SDK FCOLLISION_FUNC_* bits.
#include "server_entities.h"
#include "networkvar_plain_member.h"

enum {
    // public Source 2 SDK FCOLLISION_FUNC_ENABLE_* bits
    COLLISION_FUNCTION_SOLID_CONTACT = 1,
    COLLISION_FUNCTION_TRACE_QUERY = 2,
    COLLISION_FUNCTION_TOUCH_EVENT = 4,
    COLLISION_FUNCTION_MASK_DEFAULT = 7,
    COLLISION_INTERACTS_SOLID_BRUSH = 0x4000, // bit 14 of m_nInteractsAs, 0x796610 (world), 0x7f5d80 (func_wall)
};

class CCollisionAttributeChange {
public:
    explicit CCollisionAttributeChange(CCollisionProperty* pCollision) : m_pCollision(pCollision), m_bFinished(false) {
        m_Original = pCollision->m_collisionAttribute;
    }
    ~CCollisionAttributeChange() { Finish(); }

    void Finish(); // src: server.dll:0x40fa70; reports the changed fields, once
    VPhysicsCollisionAttribute_t& Attribute() { return m_pCollision->m_collisionAttribute; }

private:
    CCollisionProperty* m_pCollision;        // +0x00
    VPhysicsCollisionAttribute_t m_Original; // +0x08
    bool m_bFinished;                        // +0x30
};
static_assert(sizeof(CCollisionAttributeChange) == 0x38, "CCollisionAttributeChange size");

const void* CollisionProp_UpdateAttribute(CCollisionProperty* pCollision);                  // src: server.dll:0x806970; returns the fields of the attribute
void Skeleton_SetCollisionAttribute(CSkeletonInstance* pSkeleton, const void* pAttributes); // src: server.dll:0x789bc0

// Also expanded without a change scope: server.dll:0x7d8d90 (new owner), 0x7d8f10 (new move type), 0x3ac6c0.
inline void CollisionRulesChanged(CBaseEntity* pEntity) {
    if (!pEntity->m_CBodyComponent)
        return;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    if (pSkeleton)
        Skeleton_SetCollisionAttribute(pSkeleton, CollisionProp_UpdateAttribute(pEntity->GetCollisionProp()));
}

inline void CollisionProp_AddFunctionMask(CCollisionProperty* pCollision, int8_t nMask) {
    CCollisionAttributeChange change(pCollision);
    if ((change.Attribute().m_nCollisionFunctionMask.m_Value & nMask) != nMask) {
        change.Attribute().m_nCollisionFunctionMask.m_Value |= nMask;
        change.Finish();
        CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
    }
}

inline void CollisionProp_RemoveFunctionMask(CCollisionProperty* pCollision, int8_t nMask) {
    CCollisionAttributeChange change(pCollision);
    if (change.Attribute().m_nCollisionFunctionMask.m_Value & nMask) {
        change.Attribute().m_nCollisionFunctionMask.m_Value &= ~nMask;
        change.Finish();
        CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
    }
}

inline void CollisionProp_AddInteractsAs(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsAs.m_Value |= nLayers;
    change.Finish();
    CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
}

// src: server.dll:0x96f220 (bit 30)
inline void CollisionProp_AddInteractsExclude(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsExclude.m_Value |= nLayers;
    change.Finish();
    CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
}

// src: server.dll:0x91f730 (bit 30)
inline void CollisionProp_RemoveInteractsExclude(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsExclude.m_Value &= ~nLayers;
    change.Finish();
    CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
}

// One function per bit; the shipped code expands two of them in one caller (server.dll:0x7d81d0) and keeps the third, for the trace
// query, out of line (0x804ce0). True when the bit was set: server.dll:0x78be19 stores that result.
inline bool CollisionProp_DisableSolidContact(CCollisionProperty* pCollision) {
    CCollisionAttributeChange change(pCollision);
    if (change.Attribute().m_nCollisionFunctionMask.m_Value & COLLISION_FUNCTION_SOLID_CONTACT) {
        change.Attribute().m_nCollisionFunctionMask.m_Value &= ~COLLISION_FUNCTION_SOLID_CONTACT;
        change.Finish();
        CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
        return true;
    }
    return false;
}

inline bool CollisionProp_DisableTouchEvents(CCollisionProperty* pCollision) {
    CCollisionAttributeChange change(pCollision);
    if (change.Attribute().m_nCollisionFunctionMask.m_Value & COLLISION_FUNCTION_TOUCH_EVENT) {
        change.Attribute().m_nCollisionFunctionMask.m_Value &= ~COLLISION_FUNCTION_TOUCH_EVENT;
        change.Finish();
        CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
        return true;
    }
    return false;
}

// The counterparts, src: server.dll:0x7da82d, 0x7da8ed
inline bool CollisionProp_EnableSolidContact(CCollisionProperty* pCollision) {
    CCollisionAttributeChange change(pCollision);
    if (!(change.Attribute().m_nCollisionFunctionMask.m_Value & COLLISION_FUNCTION_SOLID_CONTACT)) {
        change.Attribute().m_nCollisionFunctionMask.m_Value |= COLLISION_FUNCTION_SOLID_CONTACT;
        change.Finish();
        CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
        return true;
    }
    return false;
}

inline bool CollisionProp_EnableTouchEvents(CCollisionProperty* pCollision) {
    CCollisionAttributeChange change(pCollision);
    if (!(change.Attribute().m_nCollisionFunctionMask.m_Value & COLLISION_FUNCTION_TOUCH_EVENT)) {
        change.Attribute().m_nCollisionFunctionMask.m_Value |= COLLISION_FUNCTION_TOUCH_EVENT;
        change.Finish();
        CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
        return true;
    }
    return false;
}

bool CollisionProp_DisableTraceQuery(CCollisionProperty* pCollision); // server.dll:0x804ce0

// src: server.dll:0x8bd01b
inline void CollisionProp_SetInteractsAs(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsAs.m_Value = nLayers;
    change.Finish();
    CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
}

// src: server.dll:0x893f60, 0x895200
inline void CollisionProp_AddInteractsWith(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsWith.m_Value |= nLayers;
    change.Finish();
    CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
}

// src: server.dll:0x893f60, 0x895200
inline void CollisionProp_RemoveInteractsAs(CCollisionProperty* pCollision, int64_t nLayers) {
    CCollisionAttributeChange change(pCollision);
    change.Attribute().m_nInteractsAs.m_Value &= ~nLayers;
    change.Finish();
    CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
}

// The group decides two layer bits of the entity (server.dll:0x893f60, 0x895200, 0x804c3a); groups 2 and 14 leave them as they are.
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

// Stands alone at the end of server.dll:0x804900.
inline void CollisionProp_CollisionGroupChanged(CCollisionProperty* pCollision) {
    CCollisionAttributeChange change(pCollision);
    CollisionAttribute_SetGroup(change.Attribute(), pCollision->m_CollisionGroup);
    CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
}

// The changer of the networked member m_CollisionGroup (networkvar_plain_member.h; own name, because single sources make theirs)
struct CollisionGroupChanger {
    static void NetworkStateChanged(void* ptr) {
        NetworkVarStateChanged<CCollisionProperty>(ptr, offsetof(CCollisionProperty, m_CollisionGroup), ChangeAccessorFieldPathIndex_t());
    }
};

// One use per source, otherwise it stays a call.
// src: public Source SDK CBaseEntity::SetCollisionGroup compares as int, the networked member compares again (server.dll:0x8bcf05).
inline void CollisionProp_SetCollisionGroup(CCollisionProperty* pCollision, int nCollisionGroup) {
    if (static_cast<int>(pCollision->m_CollisionGroup) != nCollisionGroup) {
        SetNetworkVar<CollisionGroupChanger>(pCollision->m_CollisionGroup, static_cast<uint8_t>(nCollisionGroup));
        CollisionProp_CollisionGroupChanged(pCollision);
    }
}
