// src: guess - server counterpart of client.dll:0x834c40 (CollisionProp_UpdateAttribute);
// updates VPhysicsCollisionAttribute_t fields under a CCollisionAttributeChange scope and returns RnCollisionAttr_t*.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"

// src: schema VPhysicsCollisionAttribute_t payload starting at +0x08 (m_nInteractsAs..m_nCollisionFunctionMask)
struct RnCollisionAttr_t {
    uint64_t m_nInteractsAs;           // +0x00
    uint64_t m_nInteractsWith;         // +0x08
    uint64_t m_nInteractsExclude;      // +0x10
    uint32_t m_nEntityId;              // +0x18
    uint16_t m_nHierarchyId;           // +0x1c
    uint8_t m_nCollisionGroup;         // +0x1e
    uint8_t m_nCollisionFunctionMask;  // +0x1f
};
static_assert(sizeof(RnCollisionAttr_t) == 0x20, "RnCollisionAttr_t size");

namespace {

constexpr uint8_t COLLISION_GROUP_DEBRIS_TRIGGER = 2;
constexpr uint8_t COLLISION_GROUP_NPC_ACTOR = 14;
constexpr uint8_t MOVETYPE_VPHYSICS = 6;
constexpr uint64_t INTERACTS_VPHYSICS_BIT = 1ULL << 21;

inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

inline CBaseEntity* GetRootMoveParent(CBaseEntity* pEntity) {
    CBaseEntity* pParent = GetMoveParent(pEntity);
    while (pParent) {
        pEntity = pParent;
        pParent = GetMoveParent(pEntity);
    }
    return pEntity;
}

} // namespace

// server.dll:0x806970 (247 B)
const void* CollisionProp_UpdateAttribute(CCollisionProperty* pCollision) {
    CCollisionAttributeChange change(pCollision);
    RnCollisionAttr_t* pAttr = reinterpret_cast<RnCollisionAttr_t*>(&change.Attribute().m_nInteractsAs);

    uint8_t nGroup = pCollision->m_CollisionGroup;
    if (nGroup != COLLISION_GROUP_DEBRIS_TRIGGER) {
        if (nGroup != COLLISION_GROUP_NPC_ACTOR) {
            pAttr->m_nCollisionGroup = nGroup;
        } else {
            pAttr->m_nCollisionGroup = COLLISION_GROUP_NPC_ACTOR;
        }
    }

    CBaseEntity* pOuter = static_cast<CBaseEntity*>(pCollision->m_pOuter);
    if (pOuter->m_MoveType == MOVETYPE_VPHYSICS) {
        pAttr->m_nInteractsAs |= INTERACTS_VPHYSICS_BIT;
    } else {
        pAttr->m_nInteractsAs &= ~INTERACTS_VPHYSICS_BIT;
    }

    CBaseEntity* pRoot = GetRootMoveParent(static_cast<CBaseEntity*>(pCollision->m_pOuter));
    int32_t nIndex;
    pRoot->QueryEntIndex(&nIndex);
    pAttr->m_nHierarchyId = static_cast<uint16_t>(nIndex >= 0 ? nIndex : 0);

    return pAttr;
}
