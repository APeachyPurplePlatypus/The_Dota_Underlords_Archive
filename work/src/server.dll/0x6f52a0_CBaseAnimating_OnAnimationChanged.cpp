// src: vtable of CBaseAnimating slot 236; its client twin client.dll:0x5e85e0 (slot 232); str "animgraph_deferred_update_enable"
#include "source2/server_animating_controller.h"
#include "source2/server_entities.h"

extern ConVar animgraph_deferred_update_enable; // src: server.dll:0x127e530
void DeferredAnimGraph_Update(CDeferredAnimGraph* pDeferred, CSkeletonInstance* pSkeleton, float flAnimTime); // src: server.dll:0x784e40; guess: name

enum { EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS = 1 << 14 }; // public SDK name
enum { USE_HITBOXES = 2 };                                 // public SDK SurroundingBoundsType_t
enum { SEQUENCE_CHANGED = 1 << 6 };                        // public SDK name; guess: the value in this engine
enum { TRANSMIT_BOUNDS_CHANGED = 0x60 };                   // guess: name

static inline CBaseEntity* GetOuter(const CCollisionProperty* pProp) { return static_cast<CBaseEntity*>(pProp->m_pOuter); }

static inline void MarkSurroundingBoundsDirty(CCollisionProperty* pProp) {
    if (GetOuter(pProp)->IsWorld())
        return;
    GetOuter(pProp)->m_iEFlags |= EFL_DIRTY_SURROUNDING_COLLISION_BOUNDS;
    pProp->MarkPartitionHandleDirty();
    GetOuter(pProp)->m_NetworkTransmitComponent.m_nTransmitFlags |= TRANSMIT_BOUNDS_CHANGED;
}

static inline CSkeletonInstance* GetSkeleton(const CBaseAnimating* pAnimating) { // guess: name
    return static_cast<CSkeletonInstance*>(pAnimating->m_pGameSceneNode->GetSkeletonForAnim());
}

static inline CSkeletonAnimationController* GetAnimationController(const CBaseAnimating* pAnimating) { // guess: name
    CSkeletonInstance* pSkeleton = GetSkeleton(pAnimating);
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

static inline CBaseEntity* GetOwner(const CSkeletonAnimationController* pController) { // guess: name
    return pController->m_pSkeletonInstance ? static_cast<CBaseEntity*>(pController->m_pSkeletonInstance->m_pOwner) : nullptr;
}

static inline void InvalidateAnimation(CSkeletonAnimationController* pController, int nChangeFlags) { // guess: name
    if (nChangeFlags & SEQUENCE_CHANGED) {
        if (CBaseAnimating* pAnimating = GetOwner(pController)->GetBaseAnimating())
            pAnimating->AnimSlot225();
    }
    pController->m_pSkeletonInstance->InvalidateRecursive(nChangeFlags);
}

// server.dll:0x6f52a0 (286 B); client twin client.dll:0x5e85e0
void CBaseAnimating::OnAnimationChanged(float flAnimTime, int nChangeFlags) {
    SetAnimTime(flAnimTime, 3);
    InvalidateAnimation(GetAnimationController(this), nChangeFlags);
    if (m_Collision.m_nSurroundType == USE_HITBOXES)
        MarkSurroundingBoundsDirty(&m_Collision);
    if (animgraph_deferred_update_enable.GetBool() && GetSkeleton(this)->m_pDeferredAnimGraph) {
        CSkeletonInstance* pSkeleton = GetSkeleton(this);
        if (pSkeleton->m_pDeferredAnimGraph)
            DeferredAnimGraph_Update(pSkeleton->m_pDeferredAnimGraph, pSkeleton, m_flAnimTime);
    }
}
