// src: guess - computes bone-to-world matrix3x4_t transforms from a CModelBoneInfoList
//      (server.dll:0xba4cd0, 295 B; companion to 0xba4f50_PopulateBoneInfoList.cpp).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/mathlib_types.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct alignas(16) matrix3x4a_t : public matrix3x4_t {};
extern const matrix3x4a_t g_matIdentity;

void QuaternionMatrix(const Quaternion& q, const Vector& pos, matrix3x4_t& matrix);
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out);

struct ModelBoneInfo_t {
    CUtlString m_name;    // +0x00
    int m_nParent;        // +0x08
    Vector m_vPos;        // +0x0c
    Quaternion m_qRot;    // +0x18
};
static_assert(sizeof(ModelBoneInfo_t) == 0x28, "ModelBoneInfo_t size");

class CModelBoneInfoList {
public:
    int ComputeBoneToWorld(matrix3x4_t* pBoneToWorld, int nMaxBones) const;

    CUtlVector<ModelBoneInfo_t> m_Bones;
};

int CModelBoneInfoList::ComputeBoneToWorld(matrix3x4_t* pBoneToWorld, int nMaxBones) const {
    int nCount = m_Bones.Count();
    if (nMaxBones < nCount) {
        nCount = nMaxBones;
    }
    for (int i = 0; i < nCount; ++i) {
        int nParent = m_Bones[i].m_nParent;
        matrix3x4_t matParent;
        if (nParent == -1) {
            matParent = g_matIdentity;
        } else {
            matParent = pBoneToWorld[nParent];
        }
        matrix3x4_t matLocal;
        QuaternionMatrix(m_Bones[i].m_qRot, m_Bones[i].m_vPos, matLocal);
        matrix3x4_t matWorld;
        ConcatTransforms(matParent, matLocal, matWorld);
        pBoneToWorld[i] = matWorld;
    }
    return nCount;
}
