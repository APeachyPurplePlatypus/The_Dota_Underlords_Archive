// src: RTTI (.?AVCGenericFlexCycler@@, .?AVIProceduralBoneProvider@@ in server.dll:0x83eba0, 217 B);
//      str ("USE_PROCEDURAL_BONES" in mode table server.dll:0xf1ba00);
//      schema (work/schemas/server.dll.json: CGenericFlexCycler::m_flLastSimTime +0x28bc).
//      guess: method name UseProceduralBonesThink.
#include "include/CGenericFlexCycler.h"

extern void Skeleton_SetProceduralBoneProvider(CSkeletonInstance* pSkeleton, IProceduralBoneProvider* pProvider); // server.dll:0x78d920

// server.dll:0x83eba0 (217 B)
static inline float GetGlobalsCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

void CGenericFlexCycler::UseProceduralBonesThink() {
    m_flLastSimTime = GetGlobalsCurTime();
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    Skeleton_SetProceduralBoneProvider(pSkeleton, static_cast<IProceduralBoneProvider*>(this));
    m_pGameSceneNode->InvalidateRecursive(0x80);
    Entity_SetNextThink(this, GetGlobalsCurTime() + gpGlobals->m_flTickInterval,
                        ThinkContextToken(0x7eaefce4u));
}
