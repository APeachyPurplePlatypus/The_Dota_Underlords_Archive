// src: public Source SDK game/server/commentarysystem.cpp CPointCommentaryNode::SpinThink.
#define GAME_DLL
#include "source2/server_curtime.h"
#include "source2/server_entity_component.h"
#include "source2/server_entity_think.h"
#include "source2/server_point_commentary.h"

class CModel; // studio_hdr.h
int Model_FindMaterialGroup(const CModel* pModel, uint32_t nMaterialGroupHash); // src: server.dll:0xb9e9a0, -1 when there is none; guess: name

void BaseAnimating_StudioFrameAdvance(CBaseAnimating* pEntity); // src: server.dll:0x6f3670

inline CSkeletonInstance* GetSkeleton(CGameSceneNode* pNode) { return static_cast<CSkeletonInstance*>(pNode->GetSkeletonForAnim()); }

// src: the same steps in the matched server.dll:0x704de0. guess: name
inline const CModel* GetEntityModel(const CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = GetSkeleton(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode);
    if (!pSkeleton)
        return nullptr;
    void* hModel = pSkeleton->m_modelState.m_hModel;
    return hModel ? *static_cast<const CModel**>(hModel) : nullptr;
}

inline uint32_t GetMaterialGroupHash(const CBaseEntity* pEntity) {
    if (CBodyComponentServer* pBodyComponent = GetBodyComponent(pEntity->m_pEntity)) {
        if (CSkeletonInstance* pSkeleton = GetSkeleton(pBodyComponent->m_pSceneNode))
            return pSkeleton->m_materialGroup;
    }
    return 0;
}

// The skin of the SDK is the index of the material group. src: the same steps (model, material group, search) are expanded at
// server.dll:0x6e5c5c, 0x928ec8 and 0x928edb. guess: name
inline int GetSkin(const CBaseEntity* pEntity) {
    const CModel* pModel = GetEntityModel(pEntity);
    return pModel ? Model_FindMaterialGroup(pModel, GetMaterialGroupHash(pEntity)) : 0;
}

inline CSkeletonAnimationController* GetAnimationController(const CBaseEntity* pEntity) { // guess: name
    CSkeletonInstance* pSkeleton = GetSkeleton(pEntity->m_pGameSceneNode);
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

// server.dll:0x80db70 (444 B)
void CPointCommentaryNode::SpinThink() {
    // Rotate if we're active, or under the crosshair. Don't rotate if we're
    // under the crosshair, but we've already been listened to.
    if (m_bActive || (m_bUnderCrosshair && GetSkin(this) <= 0)) {
        if (m_bActive)
            GetAnimationController(this)->SetPlaybackRate(3.0f);
        else
            GetAnimationController(this)->SetPlaybackRate(1.0f);
        BaseAnimating_StudioFrameAdvance(this);
        GetAnimationController(this)->DispatchAnimEvents(m_flAnimTime, reinterpret_cast<C_BaseEntity*>(this));
    }

    Entity_SetNextThink(this, CurTime() + 0.1f, ThinkContextToken());
}
