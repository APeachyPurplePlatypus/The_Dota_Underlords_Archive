// src: RTTI (.?AVCSpaceAgnosticBoneAccessor@@); vtable slot 8 (+0x40);
//      server.dll:0xb01f20 (403 B, 3-chunk), client.dll:0xa36ec0 (403 B, 3-chunk).
//      guess: method name GetBoneMatrix (declared in IBonePoseAccessor).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include "source2/bone_accessor_ops_g14.h"

static inline BoneMatrix3x4 ConcatParentAndLocalBone(const BoneMatrix3x4& parentMat, const BoneTransform32_t& localTransform) {
    BoneMatrix3x4 localMat;
    BoneTransformToMatrix3x4(localTransform, localMat);
    BoneMatrix3x4 worldMat;
    ConcatBoneTransforms(&parentMat, &localMat, &worldMat);
    return worldMat;
}

BoneMatrix3x4a CSpaceAgnosticBoneAccessor::GetBoneMatrix(int32_t iBone) {
    if (!m_Matrices.HasBone(iBone)) {
        int iParent = StudioModelGetBoneParent(m_pModel, iBone);
        BoneMatrix3x4a parentMat = (iParent < 0) ? m_RootToWorld : GetBoneMatrix(iParent);
        BoneMatrix3x4 worldMat = ConcatParentAndLocalBone(parentMat, GetLocalBoneTransform(iBone));
        m_Matrices.Set(iBone, static_cast<const BoneMatrix3x4a&>(worldMat));
    }
    return m_Matrices.m_pBones[iBone];
}
