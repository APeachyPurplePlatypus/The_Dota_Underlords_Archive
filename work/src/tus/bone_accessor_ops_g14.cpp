// src: disasm server.dll:0xb01e60 / client.dll:0xa36e00 (116 B x2).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/bone_accessor_ops_g14.h"

BoneTransform32_t* CSpaceAgnosticBoneAccessorOps::GetBoneTransform(BoneTransform32_t* pOut, int32_t iBone) { // src: server.dll:0xb01e60, client.dll:0xa36e00 (116 B x2)
    BoneMatrix3x4 matInvRoot;
    InvertBoneMatrix3x4(&m_RootToWorld, &matInvRoot);
    BoneMatrix3x4 matBoneScratch;
    ISpaceAgnosticBoneGetter* pGetter = static_cast<ISpaceAgnosticBoneGetter*>(static_cast<void*>(this));
    const BoneMatrix3x4* pBoneMat = pGetter->GetBoneMatrix(&matBoneScratch, iBone);
    BoneMatrix3x4 matLocal;
    ConcatBoneTransforms(&matInvRoot, pBoneMat, &matLocal);
    Matrix3x4ToBoneTransform(&matLocal, pOut);
    return pOut;
}
