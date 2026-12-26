// src: RTTI .?AVCPointValueRemapper@@ slot 133.
#include "source2/server_point_value_remapper.h"
#include "source2/mathlib_vecmat.h"

void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix);     // server.dll:0xb889b0
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out); // server.dll:0xb8ad30
void MatrixInverseGeneral(const matrix3x4_t& in, matrix3x4_t& out);                      // server.dll:0xb8c8c0

// guess: name
inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld);
}

// server.dll:0x90f730 (219 B)
void CPointValueRemapper::OnHandPoseUpdate(CBaseEntity* pPlayer, int nHand, const RemapperHandPose_t* const* ppPose) {
    if (nHand != 0)
        return;
    const matrix3x4_t& matPlayer = EntityToWorldTransform(pPlayer);
    matrix3x4_t matHand;
    AngleMatrix((*ppPose)->m_angAngles, (*ppPose)->m_vecOrigin, matHand);
    matrix3x4_t matHandInverse;
    MatrixInverseGeneral(matHand, matHandInverse);
    matrix3x4_t matDelta;
    ConcatTransforms(matPlayer, matHandInverse, matDelta);
    Vector vecTestPoint;
    VectorTransform(&m_vecPreviousTestPoint, matDelta, &vecTestPoint);
    m_vecPreviousTestPoint = vecTestPoint;
    UpdateFromTestPoint(m_vecPreviousTestPoint, m_flPreviousValue);
}
