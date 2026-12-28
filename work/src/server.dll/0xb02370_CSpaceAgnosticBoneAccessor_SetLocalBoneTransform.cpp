// src: CSpaceAgnosticBoneAccessor::SetLocalBoneTransform(int32_t, const BoneTransform32_t&);
//      vtable slot 3 (+0x18); server.dll:0xb02370 (103 B), client.dll:0xa37230 (103 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include <xmmintrin.h>
#include "source2/bone_accessor_ops_g14.h"

// server.dll:0xb02370 / client.dll:0xa37230 (103 B)
void CSpaceAgnosticBoneAccessor::SetLocalBoneTransform(int32_t iBone, const BoneTransform32_t& transform) {
    InvalidateBoneMatrices(iBone);
    BoneTransform32_t* pDst = &m_LocalTransforms.m_pBones[iBone];
    *reinterpret_cast<__unaligned __m128*>(pDst->m_vPos) = *reinterpret_cast<const __unaligned __m128*>(transform.m_vPos);
    *reinterpret_cast<__unaligned __m128*>(pDst->m_qRot) = *reinterpret_cast<const __unaligned __m128*>(transform.m_qRot);
    m_LocalTransforms.m_pValid[iBone >> 5] |= (1 << (iBone & 31));
}
