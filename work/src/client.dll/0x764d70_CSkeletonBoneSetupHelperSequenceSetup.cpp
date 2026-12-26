// src: RTTI (.?AVCSkeletonBoneSetupHelperSequenceSetup@@ in client.dll:0x764d70)
// Reconstructed CSkeletonBoneSetupHelperSequenceSetup::AddSequence.

#include "../../include/source2/client_skeleton_bone_setup_helper.h"

void CSkeletonBoneSetupHelperSequenceSetup::AddSequence(int32_t nUnused, int32_t nSeq, const void* pParams, int32_t nMask, const void* pExtra) {
    (void)nUnused;
    CSkeletonBoneSetupOwner* pOwner = m_pOwner;
    pOwner->m_ListA.InsertAt(pOwner->m_ListA.m_nCount, nSeq, pParams);
    pOwner->m_ListB.InsertAt(pOwner->m_ListB.m_nCount, nMask, pExtra);
}
