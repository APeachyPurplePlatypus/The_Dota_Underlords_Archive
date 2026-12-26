// src: public Source 2 model schema ModelSkeletonData_t; server.dll:0xb9d990 / client.dll:0xaec710 (377 B x2),
//      server.dll:0xb9db10 / client.dll:0xaec890 (543 B x2).
// Canonical recipe: tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include "source2/model_skeleton.h"

void ModelSkeletonData_t::GetBindPose(int nBones, CTransform* pTransforms) const { // src: guess - ModelSkeletonData_t::GetBindPose (server.dll:0xb9d990)
    int nCount = GetNumBones() < nBones ? GetNumBones() : nBones;
    for (int i = 0; i < nCount; ++i) {
        const Quaternion& q = m_boneRotParent[i];
        pTransforms[i].m_orientation.m_Value = _mm_setr_ps(q.x, q.y, q.z, q.w);
        const Vector& pos = m_bonePosParent[i];
        pTransforms[i].m_vPosition.m_Value = _mm_set_ps(0.0f, pos.z, pos.y, pos.x);
    }
}

void ModelSkeletonData_t::GetScaledBindPose(float flScale, int nBones, CTransform* pTransforms) const { // src: guess - ModelSkeletonData_t::GetScaledBindPose (server.dll:0xb9db10)
    int nCount = GetNumBones() < nBones ? GetNumBones() : nBones;
    for (int i = 0; i < nCount; ++i) {
        const Quaternion& q = m_boneRotParent[i];
        pTransforms[i].m_orientation.m_Value = _mm_setr_ps(q.x, q.y, q.z, q.w);
        const Vector& pos = m_bonePosParent[i];
        pTransforms[i].m_vPosition.m_Value = _mm_set_ps(0.0f, pos.z * flScale, pos.y * flScale, pos.x * flScale);
    }
}
