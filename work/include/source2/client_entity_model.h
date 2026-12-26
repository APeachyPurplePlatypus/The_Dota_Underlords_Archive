#pragma once
// The model of an entity: its body component, found through the component table of its class, and the skeleton below it.
// src: client.dll:0x7c6157, 0x7c622a, 0x7c6a4c, 0x8c5394, 0x70dba9 expand it. guess: the names of the helpers.

#include "client_entities.h"
#include "client_client_ragdoll.h"
#include "interfaces/igamemodelinfo.h"

// public SDK engine/IEngineSound.h SpatializationInfo_t; the three pointers are the ones client.dll:0x7c6a10 fills
struct SpatializationInfo_t {
    uint8_t m_Opaque00[0x80]; // +0x00..+0x80 // RULE-EXCEPTION: filler-member, the sound parameters that no recorded function reads
    Vector* pOrigin;          // +0x80
    QAngle* pAngles;          // +0x88
    float* pflRadius;         // +0x90
};
static_assert(offsetof(SpatializationInfo_t, pflRadius) == 0x90, "SpatializationInfo_t::pflRadius");

inline C_BaseEntity::CBodyComponentPtr* GetBodyComponent(const C_BaseEntity* pEntity) {
    const CRagdollEntityIdentityView* pView = static_cast<const CRagdollEntityIdentityView*>(static_cast<const void*>(pEntity->m_pEntity));
    if (!pView->m_pComponentBase)
        return nullptr;
    uint16_t nOffset = pView->m_pClassInfo->m_pComponentSlots[g_nRagdollBodyComponentIdx];
    return nOffset != 0xFFFFu ? *static_cast<C_BaseEntity::CBodyComponentPtr**>(static_cast<void*>(pView->m_pComponentBase + nOffset)) : nullptr;
}

inline CSkeletonInstance* GetEntitySkeleton(const C_BaseEntity* pEntity) {
    return static_cast<CSkeletonInstance*>(GetBodyComponent(pEntity)->m_pSceneNode->GetSkeletonForAnim());
}

inline HModel GetEntityModel(const C_BaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = GetEntitySkeleton(pEntity);
    return pSkeleton ? static_cast<ResourceHandle_t>(pSkeleton->m_modelState.m_hModel) : nullptr;
}

// The skeleton takes the handle after the node was found (client.dll:0x7f0954 loads it between the two).
inline void SetSkeletonModel(CGameSceneNode* pSceneNode, HModel hModel) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pSceneNode->GetSkeletonForAnim());
    if (pSkeleton)
        pSkeleton->SetModel(hModel);
}

// Expanded at eight places, e.g. client.dll:0x28dc1a, 0x7f0927, 0x8c250a, 0x935ed0.
inline void SetEntityModel(C_BaseModelEntity* pEntity, HModel hModel) {
    CGameSceneNode* pSceneNode = GetBodyComponent(pEntity)->m_pSceneNode; // the handle is copied after the lookup (client.dll:0x6000c0)
    SetSkeletonModel(pSceneNode, hModel);
    pEntity->SetCollisionBoundsFromModel(hModel);
    pEntity->OnModelChanged();
}
