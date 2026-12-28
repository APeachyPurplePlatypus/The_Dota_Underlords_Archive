// src: RTTI .?AVCPointValueRemapper@@ slot 133.
#include "source2/server_point_value_remapper.h"
#include "source2/mathlib_vecmat.h"
#include "source2/notify_teleport_params.h"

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
void CPointValueRemapper::NotifySystemEvent(CBaseEntity* pNotify, notify_system_event_t eventType, const notify_system_event_params_t& params) {
    if (eventType != NOTIFY_EVENT_TELEPORT)
        return;
    const matrix3x4_t& matNotify = EntityToWorldTransform(pNotify);
    matrix3x4_t matPrevious;
    AngleMatrix(params.pTeleport->prevAngles, params.pTeleport->prevOrigin, matPrevious);
    matrix3x4_t matPreviousInverse;
    MatrixInverseGeneral(matPrevious, matPreviousInverse);
    matrix3x4_t matDelta;
    ConcatTransforms(matNotify, matPreviousInverse, matDelta);
    Vector vecTestPoint;
    VectorTransform(&m_vecPreviousTestPoint, matDelta, &vecTestPoint);
    m_vecPreviousTestPoint = vecTestPoint;
    UpdateFromTestPoint(m_vecPreviousTestPoint, m_flPreviousValue);
}
