// src: guess - client counterpart of server.dll:0x806970 (CollisionProp_UpdateAttribute);
// updates VPhysicsCollisionAttribute_t fields from CCollisionProperty/C_BaseEntity state and returns RnCollisionAttr_t*.
#include "source2/client_entities.h"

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
constexpr uint64_t INTERACTS_NETWORKED_BIT = 1ULL << 28;
constexpr uint32_t ENTITY_FLAG_NETWORKED_CACHED = 0x800u;
constexpr uint32_t MAX_NETWORKED_ENTITIES = 0x4000u;

inline C_BaseEntity* GetMoveParent(const C_BaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<C_BaseEntity*>(pParent->m_pOwner) : nullptr;
}

inline C_BaseEntity* GetRootMoveParent(C_BaseEntity* pEntity) {
    C_BaseEntity* pParent = GetMoveParent(pEntity);
    while (pParent) {
        pEntity = pParent;
        pParent = GetMoveParent(pEntity);
    }
    return pEntity;
}

inline bool IsNetworkedEntity(const C_BaseEntity* pEntity) {
    const CEntityIdentity* pIdent = pEntity->m_pEntity;
    if (pIdent->m_flags & ENTITY_FLAG_NETWORKED_CACHED) {
        return ((pIdent->m_flags >> 6) & 1u) != 0;
    }
    return pEntity->GetRefEHandle().GetEntryIndex() < MAX_NETWORKED_ENTITIES;
}

} // namespace

// client.dll:0x834c40 (242 B)
const RnCollisionAttr_t* CollisionProp_UpdateAttribute(CCollisionProperty* pProp) {
    RnCollisionAttr_t* pAttr = reinterpret_cast<RnCollisionAttr_t*>(&pProp->m_collisionAttribute.m_nInteractsAs);
    uint8_t nGroup = pProp->m_CollisionGroup;
    if (nGroup != COLLISION_GROUP_DEBRIS_TRIGGER) {
        pAttr->m_nCollisionGroup = (nGroup != COLLISION_GROUP_NPC_ACTOR) ? nGroup : COLLISION_GROUP_NPC_ACTOR;
    }

    C_BaseEntity* pOuter = static_cast<C_BaseEntity*>(pProp->m_pOuter);
    if (pOuter->m_MoveType == MOVETYPE_VPHYSICS) {
        pAttr->m_nInteractsAs |= INTERACTS_VPHYSICS_BIT;
    } else {
        pAttr->m_nInteractsAs &= ~INTERACTS_VPHYSICS_BIT;
    }

    if (IsNetworkedEntity(pOuter)) {
        pAttr->m_nInteractsAs |= INTERACTS_NETWORKED_BIT;
    } else {
        pAttr->m_nInteractsAs &= ~INTERACTS_NETWORKED_BIT;
    }

    C_BaseEntity* pRoot = GetRootMoveParent(pOuter);
    int32_t nIndex;
    pRoot->QueryEntityIndex(&nIndex);
    pAttr->m_nHierarchyId = static_cast<uint16_t>(nIndex >= 0 ? nIndex : 0);

    return pAttr;
}
