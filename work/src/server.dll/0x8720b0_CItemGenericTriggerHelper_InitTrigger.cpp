// src: called by CItemGeneric::Spawn (0x870550) for the helper entity that watches the radius of an item; str
//      "CItemGenericTriggerHelperItemGenericTriggerHelperTouch" (function table of the datamap, 0x0705c0). guess: name
#define GAME_DLL 1
#include "source2/server_item_generic.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_motion.h"
#include "source2/server_collision_vphysics_init.h"
#include "source2/entity_handle_parts.h"

enum { COLLISION_GROUP_TRIGGER_HELPER = 2 }; // guess: name; the group that leaves the layers of the entity as they are
enum : int64_t {
    INTERACTS_WITH_DEBRIS = 0x20000, // guess: names of the three layers
    INTERACTS_WITH_PLAYERS_AND_NPCS = 0xc0000,
};

typedef void (CBaseEntity::*ENTITYFUNCPTR)(CBaseEntity* pOther); // public Source SDK baseentity.h

// src: public Source SDK baseentity.h SetTouch. server_entities.h declares m_pfnTouch as a plain function of (this, pOther).
static inline void SetTouch(CBaseEntity* pEntity, ENTITYFUNCPTR pfnTouch) {
    reinterpret_cast<ENTITYFUNCPTR&>(pEntity->m_pfnTouch) = pfnTouch;
}

// Sixth form: with a guard clause for the missing body component the table of the scene node is loaded into another register (shown
// with an invented example).
inline IPhysAggregateInstance* PhysicsAggregateOf(const CBaseEntity* pEntity) {
    CBodyComponentServer* pBody = pEntity->m_CBodyComponent;
    CSkeletonInstance* pSkeleton = pBody ? static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim()) : nullptr;
    return pSkeleton ? reinterpret_cast<IPhysAggregateInstance*>(pSkeleton->m_modelState.m_pVPhysicsAggregate) : nullptr;
}

// public Source 2 SDK EF_MARKED_FOR_DELETE (bit 9), as in server_aim_target_manager.h
inline bool IsMarkedForDeletion(const CBaseEntity* pEntity) {
    return static_cast<unsigned char>(pEntity->m_pEntity->m_flags >> 9) & 1;
}

inline CGameSceneNode* SceneNodeOf(const CBaseEntity* pEntity) {
    return pEntity->m_CBodyComponent ? pEntity->m_CBodyComponent->m_pSceneNode : nullptr;
}

// server.dll:0x8720b0 (490 B)
void CItemGenericTriggerHelper::InitTrigger(CItemGeneric* pParentItem, float flRadius) {
    IPhysAggregateInstance* pTriggerPhysics = CollisionProp_VPhysicsInitBBox(&m_Collision, MOTION_TYPE_KEYFRAMED, COLLISION_GROUP_TRIGGER_HELPER,
        Vector(-flRadius, -flRadius, -flRadius), Vector(flRadius, flRadius, flRadius));

    IPhysAggregateInstance* pItemPhysics = PhysicsAggregateOf(pParentItem);
    bool bItemAsleep = pItemPhysics && pItemPhysics->IsAsleep();

    CCollisionAttributeChange change(&m_Collision);
    VPhysicsCollisionAttribute_t& attribute = change.Attribute();
    attribute.m_nInteractsWith.m_Value &= ~INTERACTS_WITH_DEBRIS;
    attribute.m_nInteractsWith.m_Value |= INTERACTS_WITH_PLAYERS_AND_NPCS;
    change.Finish();

    SetTouch(this, static_cast<ENTITYFUNCPTR>(&CItemGenericTriggerHelper::ItemGenericTriggerHelperTouch));
    if (!IsMarkedForDeletion(this)) {
        const auto* pBody = m_CBodyComponent;
        SceneNode_SetParent(pBody->m_pSceneNode, SceneNodeOf(pParentItem), CUtlStringToken(), nullptr);
    }
    SetHandlePartsFromEntity(m_hParentItem, pParentItem);

    if (bItemAsleep) {
        pItemPhysics->PutToSleep();
        if (pTriggerPhysics)
            pTriggerPhysics->PutToSleep();
    }
}
