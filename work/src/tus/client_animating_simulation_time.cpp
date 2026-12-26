// Link-time (/GL) group: slot 232 of C_BaseAnimating with CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose
// object argument the link drops.
// src: vtable client.dll:0xe20598 slot 232; public Source SDK C_BaseAnimating / CCollisionProperty for the names of the steps
#include "source2/client_render_callbacks.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

bool BaseEntity_SetSimulationTime(C_BaseEntity* pEntity, float flTime, int nFlags); // src: client.dll:0x262040; guess: name
void CollisionProp_MarkPartitionHandleDirty(CCollisionProperty* pProp);             // src: client.dll:0x8349a0, server twin 0x8066f0

enum { EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS = 1 << 14 }; // public SDK name
enum { USE_HITBOXES = 2 };                                 // public SDK SurroundingBoundsType_t
enum { SEQUENCE_CHANGED = 1 << 6 };                        // public SDK name; guess: the value in this engine

static inline C_BaseEntity* GetOuter(const CCollisionProperty* pProp) { return static_cast<C_BaseEntity*>(pProp->m_pOuter); }

static inline void MarkSurroundingBoundsDirty(CCollisionProperty* pProp) {
    if (GetOuter(pProp)->IsWorld())
        return;
    GetOuter(pProp)->m_iEFlags |= EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS;
    CollisionProp_MarkPartitionHandleDirty(pProp);
    if (GetOuter(pProp)->m_pRenderComponent)
        MarkRenderCallbacksChanged(GetOuter(pProp)->m_pRenderComponent);
}

static inline ISkeletonAnimationController* GetAnimationController(C_BaseEntity* pEntity) { // guess: name
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

static inline C_BaseEntity* GetOwner(const CSkeletonAnimationController* pController) { // guess: name
    return pController->m_pSkeletonInstance ? static_cast<C_BaseEntity*>(pController->m_pSkeletonInstance->m_pOwner) : nullptr;
}

static inline void InvalidateAnimation(CSkeletonAnimationController* pController, int nChangeFlags) { // guess: name
    if (nChangeFlags & SEQUENCE_CHANGED) {
        if (C_BaseAnimating* pAnimating = GetOwner(pController)->GetBaseAnimating())
            pAnimating->v221();
    }
    pController->m_pSkeletonInstance->InvalidateRecursive(nChangeFlags);
}

// client.dll:0x5e85e0 (307 B)
// guess: name; the entity takes a new simulation time, and its animation is out of date in the ways the flags say
void BaseAnimating_OnAnimationChanged(C_BaseAnimating* pEntity, float flTime, int nChangeFlags) {
    BaseEntity_SetSimulationTime(pEntity, flTime, 3);
    InvalidateAnimation(GetAnimationController(pEntity), nChangeFlags);
    if (pEntity->m_Collision.m_nSurroundType == USE_HITBOXES)
        MarkSurroundingBoundsDirty(&pEntity->m_Collision);
}
