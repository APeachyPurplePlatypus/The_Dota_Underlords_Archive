// src: guess - populates a CUtlVector of bone info entries (name, parent, pos, rot) from a CModel
//      (server.dll:0xba4f50, 386 B; calls CModel bone accessors at 0xb9f5f0, 0xba0260..0xba0310).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib_types.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct ModelBoneInfo_t {
    CUtlString m_name;    // +0x00
    int m_nParent;        // +0x08
    Vector m_vPos;        // +0x0c
    Quaternion m_qRot;    // +0x18
};
static_assert(sizeof(ModelBoneInfo_t) == 0x28, "ModelBoneInfo_t size");

class CModel {
public:
    int GetNumBones() const;
    const char* GetBoneName(int nBone) const;
    int GetBoneParent(int nBone) const;
    Vector GetBonePos(int nBone) const;
    Quaternion GetBoneRot(int nBone) const;
};

class CModelBoneInfoList {
public:
    bool BuildFromModel(const CModel* pModel);

    CUtlVector<ModelBoneInfo_t> m_Bones;
};

bool CModelBoneInfoList::BuildFromModel(const CModel* pModel) {
    m_Bones.RemoveAll();
    int nNumBones = pModel->GetNumBones();
    m_Bones.SetCountNonDestructively(nNumBones);
    for (int i = 0; i < nNumBones; ++i) {
        m_Bones[i].m_name = pModel->GetBoneName(i);
        m_Bones[i].m_nParent = pModel->GetBoneParent(i);
        m_Bones[i].m_vPos = pModel->GetBonePos(i);
        m_Bones[i].m_qRot = pModel->GetBoneRot(i);
    }
    return nNumBones > 0;
}
