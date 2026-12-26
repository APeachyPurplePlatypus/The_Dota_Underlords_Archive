// src: public Source SDK game/shared/baseentity_shared.cpp CBaseEntity::FollowEntity.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_component.h"
#include "source2/server_entity_motion.h"

enum { STRING_TOKEN_BONEMERGE = 0x1c9748e6 }; // "!bonemerge"

extern QAngle vec3_angle; // server.dll:0x12557b0

inline CGameSceneNode* GetGameSceneNode(const CBaseEntity* pEntity) {
    return pEntity->m_CBodyComponent ? pEntity->m_CBodyComponent->m_pSceneNode : nullptr;
}

inline CUtlStringToken FollowAttachName(CBaseEntity* pEntity, bool bBoneMerge) {
    if (bBoneMerge) {
        CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
        if (pSkeleton && pSkeleton->m_modelState.m_hModel)
            return CUtlStringToken{ STRING_TOKEN_BONEMERGE };
    }
    return CUtlStringToken();
}

inline bool IsDeleteInProgress(const CEntityIdentity* pIdentity) { return (pIdentity->m_flags & (1 << 9)) != 0; }

inline void SetParent(CBaseEntity* pEntity, CBaseEntity* pParent, CUtlStringToken nAttachName) {
    CBodyComponentServer* pBody = pEntity->m_CBodyComponent;
    SceneNode_SetParent(pBody->m_pSceneNode, GetGameSceneNode(pParent), nAttachName, nullptr);
}

// server.dll:0x3ac830 (441 B)
void CBaseEntity::FollowEntity(CBaseEntity* pBaseEntity, bool bBoneMerge) {
    if (pBaseEntity) {
        CUtlStringToken nAttachName = FollowAttachName(this, bBoneMerge);
        if (!IsDeleteInProgress(m_pEntity))
            SetParent(this, pBaseEntity, nAttachName);
        EntitySetMoveType(this, 0, 0);
        if (GetCollisionProp())
            CollisionProp_RemoveFunctionMask(GetCollisionProp(), COLLISION_FUNCTION_MASK_DEFAULT);
        SceneNode_SetLocalOrigin(m_pGameSceneNode, vec3_origin);
        m_pGameSceneNode->SetLocalAngles(vec3_angle);
    } else {
        StopFollowingEntity();
    }
}
