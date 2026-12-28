// src: recursive CSkeletonInstance bone world-matrix evaluator;
//      called by server.dll:0x78e270 @ 0x78ecf2; uses CSkeletonInstance::CalcAnimationState (0x788ca0),
//      CPoseData (m_modelState.m_Pose at CSkeletonInstance+0x180), StudioModelGetBoneParent (0xba02a0),
//      TransformUnalignedToMatrix3x4 (0xb8fac0), and ConcatBoneTransforms (0xb8ad30);
//      server.dll:0x78fb30 (719 B), client.dll:0x776c80 (719 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include <xmmintrin.h>

#include "source2/client_entities.h"
#include "source2/space_agnostic_bone_accessor.h"

// src: public Source 2 SDK mathlib/transform.h CTransformUnaligned (unaligned 32-byte position+orientation pair;
//      passed to 0xb8fac0 which loads both 16-byte halves via movups).
struct CTransformUnaligned {
    float m_vPosition[4];
    float m_orientation[4];

    CTransformUnaligned& operator=(const CTransformUnaligned& rhs) {
        *reinterpret_cast<__unaligned __m128*>(m_vPosition) = *reinterpret_cast<const __unaligned __m128*>(rhs.m_vPosition);
        *reinterpret_cast<__unaligned __m128*>(m_orientation) = *reinterpret_cast<const __unaligned __m128*>(rhs.m_orientation);
        return *this;
    }
};
static_assert(sizeof(CTransformUnaligned) == 0x20, "CTransformUnaligned size");

extern void CalcAnimationState(CSkeletonInstance* pSkeleton, int nBoneMask);                                    // src: server.dll:0x788ca0
extern uint32_t* GetPoseBoneMaskBits(const CPoseData* pPose);                                                   // src: server.dll:0x296b70
extern int StudioModelGetBoneParent(const CStudioModelData* pModel, int iBone);                                 // src: server.dll:0xba02a0
extern void TransformUnalignedToMatrix3x4(const CTransformUnaligned* pTransform, BoneMatrix3x4* pOut);          // src: server.dll:0xb8fac0

// server.dll:0x78fb30 / client.dll:0x776c80 (719 B)
void ComputeBoneWorldMatrix(
    CSkeletonInstance* pSkeleton,
    const CStudioModelData* pModel,
    const BoneMatrix3x4* pRootToWorld,
    int nBoneMask,
    int iBone,
    BonePoseCache<CTransformUnaligned>* pAnimPose,
    BonePoseCache<CTransformUnaligned>* pLocalPose,
    BonePoseCache<BoneMatrix3x4>* pWorldPose)
{
    if (!pLocalPose->HasBone(iBone)) {
        if (!pAnimPose->m_pBones) {
            CalcAnimationState(pSkeleton, nBoneMask);
            CPoseData* pPose = &pSkeleton->m_modelState.m_Pose;
            CTransformUnaligned* pTransforms = reinterpret_cast<CTransformUnaligned*>(pPose->GetTransforms());
            int nCount = pPose->GetBoneCount();
            uint32_t* pValid = GetPoseBoneMaskBits(pPose);
            if (pAnimPose->m_bOwnsStorage) {
                g_pMemAlloc->Free(pAnimPose->m_pBones);
                g_pMemAlloc->Free(pAnimPose->m_pValid);
            }
            pAnimPose->m_nBones = static_cast<uint16_t>(nCount);
            pAnimPose->m_pBones = pTransforms;
            pAnimPose->m_pValid = pValid;
            pAnimPose->m_bOwnsStorage = false;
        }
        pLocalPose->Set(iBone, pAnimPose->m_pBones[iBone]);
    }

    int nParent = StudioModelGetBoneParent(pModel, iBone);
    const BoneMatrix3x4* pParentMat;
    if (nParent >= 0) {
        if (!pWorldPose->HasBone(nParent)) {
            ComputeBoneWorldMatrix(pSkeleton, pModel, pRootToWorld, nBoneMask, nParent, pAnimPose, pLocalPose, pWorldPose);
        }
        pParentMat = &pWorldPose->m_pBones[nParent];
    } else {
        pParentMat = pRootToWorld;
    }

    BoneMatrix3x4 matLocal;
    TransformUnalignedToMatrix3x4(&pLocalPose->m_pBones[iBone], &matLocal);
    BoneMatrix3x4 matWorld;
    ConcatBoneTransforms(pParentMat, &matLocal, &matWorld);
    pWorldPose->Set(iBone, matWorld);
}
