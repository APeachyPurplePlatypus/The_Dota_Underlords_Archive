// src: SDK (public Source SDK C_BaseAnimating::GetRagdollInitBoneArrays, c_baseanimating.cpp);
//      disasm client.dll:0x5f0380 (491 B, tail-called by C_BasePlayer override at 0x7e0060 -> 0x7e02e1);
//      callees client.dll:0x76c600 (CSkeletonInstance::CalcWorldSpaceBones), 0x76ba40 (CSkeletonInstance::ComputeBonesAtTime);
//      global g_pClientGlobalVars (0x105fa28).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/client_entities.h"
#include "source2/mathlib_types.h"
#include "source2/space_agnostic_bone_accessor.h"

static inline float ReadClientRenderTime() {
    float flTime;
    if (g_pClientGlobalVars) {
        if (g_pClientGlobalVars->m_bInitialized) {
            flTime = g_pClientGlobalVars->m_flCurTime;
        } else {
            flTime = g_pClientGlobalVars->m_flInterpolatedFrameTime;
        }
    } else {
        flTime = 0.0f;
    }
    return flTime;
}

static inline void CopyBonePoseCache(BonePoseCache<matrix3x4_t>& dst, const BonePoseCache<matrix3x4_t>& src) {
    uint32_t nCopy = src.m_nBones < dst.m_nBones ? src.m_nBones : dst.m_nBones;
    if (src.m_pValid != dst.m_pValid) {
        memset(dst.m_pValid, 0, sizeof(uint32_t) * ((static_cast<size_t>(dst.m_nBones) + 31) >> 5));
        memcpy(dst.m_pValid, src.m_pValid, sizeof(uint32_t) * (static_cast<size_t>(nCopy + 31) >> 5));
    }
    memcpy(dst.m_pBones, src.m_pBones, sizeof(matrix3x4_t) * nCopy);
}

void C_BaseAnimating::GetRagdollInitBoneArrays(BonePoseCache<matrix3x4_t>& deltaBones0,
                                               BonePoseCache<matrix3x4_t>& deltaBones1,
                                               BonePoseCache<matrix3x4_t>& currentBones,
                                               float boneDt) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    if (!pSkeleton) {
        return;
    }

    pSkeleton->CalcWorldSpaceBones(0x10);
    BonePoseCache<matrix3x4_t> worldBones;
    worldBones.m_pBones = pSkeleton->m_modelState.m_pWorldSpaceBoneTransforms;
    worldBones.m_pValid = pSkeleton->m_modelState.m_pWorldSpaceBoneValidBits;
    worldBones.m_nBones = pSkeleton->m_modelState.m_nWorldSpaceBoneCount;
    worldBones.m_bOwnsStorage = false;
    CopyBonePoseCache(deltaBones1, worldBones);

    pSkeleton->ComputeBonesAtTime(ReadClientCurTime() - boneDt, deltaBones0);

    float flRenderTime = ReadClientRenderTime();
    if (flRenderTime != ReadClientCurTime()) {
        pSkeleton->ComputeBonesAtTime(flRenderTime, currentBones);
    } else {
        CopyBonePoseCache(currentBones, deltaBones1);
    }
}
