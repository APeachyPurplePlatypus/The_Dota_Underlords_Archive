// server.dll:0xb01d90 (189 B)
// src: RTTI .?AVCSpaceAgnosticBoneAccessor@@ (constructor server.dll:0xb01ab0, slot 8 = 0xb01f20); the callers 0x78d9f0 and 0x78f2d0 are the
//      bone setup of a skeleton. The sibling 0xb01d10 does the same for the transforms and only marks them.
//      guess: name of the function
#include "source2/space_agnostic_bone_accessor.h"

extern int StudioModelGetBitFlagCount(const CStudioModelData* pModel); // src: server.dll:0xb9f5f0

// Computes the matrix of each wanted bone that has none yet, and marks it as valid in the output
void CSpaceAgnosticBoneAccessor::ComputeWantedBoneMatrices() {
    int nBones = StudioModelGetBitFlagCount(m_pModel);
    for (int i = 0; i < nBones; i++) {
        if (IsBoneBitSet(m_pWantedBones, i) && !m_Matrices.IsValid(i)) {
            GetBoneMatrix(i);
            SetBoneBit(m_OutputMatrices.m_pValid, i);
        }
    }
}
