// src: public Source SDK game/shared/baseentity_shared.cpp CBaseEntity::StopFollowingEntity.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_component.h"
#include "source2/server_entity_motion.h"

inline bool IsFollowingEntity(const CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_CBodyComponent->m_pSceneNode;
    return pEntity->m_MoveType == 0 && pNode && pNode->m_nHierarchyType;
}

// server.dll:0x3ac6c0 (361 B)
void CBaseEntity::StopFollowingEntity() {
    if (!IsFollowingEntity(this))
        return;
    SceneNode_SetParent(m_CBodyComponent->m_pSceneNode, nullptr, CUtlStringToken(), nullptr);
    if (GetCollisionProp())
        CollisionProp_AddFunctionMask(GetCollisionProp(), COLLISION_FUNCTION_MASK_DEFAULT);
    EntitySetMoveType(this, 0, 0);
    CollisionRulesChanged(this);
}
