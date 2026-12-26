// src: RTTI (.?AVCSpaceAgnosticBoneAccessor@@);
//      disasm server.dll:0xb022d0 & client.dll:0xa37190 (155 B, 33 insns, 2-DLL twin = 310 B).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/space_agnostic_bone_accessor.h"

void CSpaceAgnosticBoneAccessor::SetBoneTransform(int32_t iBone, const CBoneTransformInput* pArg) {
    BoneMatrix3x4 localMat;
    BoneMatrix3x4 tmp = *TransformToMatrix3x4(&pArg->m_Xform, &localMat);
    BoneMatrix3x4 combined;
    ConcatBoneTransforms(&m_RootToWorld, &tmp, &combined);
    BoneMatrix3x4a aligned;
    aligned = combined;
    SetBoneMatrixA(iBone, aligned);
}
