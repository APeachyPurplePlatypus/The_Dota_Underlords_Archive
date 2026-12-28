// src: CSpaceAgnosticBoneAccessor constructor;
//      server.dll:0xb01ab0 (537 B), client.dll:0xa36a50 (537 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include "source2/space_agnostic_bone_accessor.h"

CSpaceAgnosticBoneAccessor::CSpaceAgnosticBoneAccessor(
    const BoneMatrix3x4a& rootToWorld,
    const CStudioModelData* pModel,
    const uint32_t* pWantedBones,
    const BonePoseCache<BoneTransform32_t>& outputTransforms,
    const BonePoseCache<BoneMatrix3x4a>& outputMatrices,
    float flScale)
    : m_RootToWorld(rootToWorld),
      m_pModel(pModel),
      m_pWantedBones(pWantedBones),
      m_OutputMatrices(outputMatrices),
      m_OutputTransforms(outputTransforms),
      m_flScale(flScale) {
    uint32_t nWords = (outputMatrices.m_nBones + 31) >> 5;
    m_BoneBitsA.SetCountNonDestructively(nWords);
    m_BoneBitsB.SetCountNonDestructively(nWords);
    uint32_t nBytes = nWords * 4;
    memcpy(m_BoneBitsA.Base(), outputMatrices.m_pValid, nBytes);
    memcpy(m_BoneBitsB.Base(), outputTransforms.m_pValid, nBytes);
    m_Matrices.SetExternalStorage(outputMatrices.m_nBones, outputMatrices.m_pBones, m_BoneBitsA.Base());
    m_LocalTransforms.SetExternalStorage(outputTransforms.m_nBones, outputTransforms.m_pBones, m_BoneBitsB.Base());
}
