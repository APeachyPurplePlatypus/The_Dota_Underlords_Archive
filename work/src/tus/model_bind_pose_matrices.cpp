// server.dll:0xb9ded0, client.dll:0xaecc50 (203 B each): the bind pose of a model as matrices in the space of a base transform
#include "source2/mathlib_types.h"
#include "source2/model_skeleton.h"

void QuaternionMatrix(const Quaternion& q, const Vector& pos, matrix3x4_t& matrix);          // SDK name. src: server.dll:0xb8da10
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out);     // SDK name. src: server.dll:0xb8ad30

void ModelSkeletonData_t::GetBindPoseMatrices(const matrix3x4_t& matBase, int nBones, matrix3x4_t* pBoneToWorld) const {
    int nCount = GetNumBones() < nBones ? GetNumBones() : nBones;
    for (int i = 0; i < nCount; i++) {
        matrix3x4_t matLocal;
        QuaternionMatrix(m_boneRotParent[i], m_bonePosParent[i], matLocal);
        int nParent = GetParent(i);
        ConcatTransforms(nParent >= 0 ? pBoneToWorld[nParent] : matBase, matLocal, pBoneToWorld[i]);
    }
}
