// src: RTTI .?AVC_RopeKeyframe@@ (client.dll vtable 0xe79a60, slot 66); body: Source SDK 2013
//      game/client/c_rope.cpp C_RopeKeyframe::GetAttachment(int, matrix3x4_t&)
// Reconstructed Source 2 client C_RopeKeyframe method:
//   GetAttachment (0x802a10, 252 B).

#include "../../include/source2/client_rope_keyframe.h"
#include "../../include/source2/mathlib_types.h"
#include "../../include/source2/mathlib/vector_inlines.h"

enum { // Source SDK 2013 c_rope.h
    ROPE_ATTACHMENT_START_POINT = 1,
    ROPE_ATTACHMENT_END_POINT,
};

void VectorMatrix(const Vector& forward, matrix3x4_t& matrix); // src: client.dll:0xadd010

// client.dll:0x802a10 (252 B)
bool C_RopeKeyframe::GetAttachment(uint8_t nAttachment, void* pMatrix) {
    matrix3x4_t& matrix = *static_cast<matrix3x4_t*>(pMatrix);
    int nNodes = m_RopePhysics.NumNodes();
    if ((nAttachment != ROPE_ATTACHMENT_START_POINT && nAttachment != ROPE_ATTACHMENT_END_POINT) || nNodes < 2) {
        return false;
    }

    Vector vEndPoint;
    Vector vForward;
    if (nAttachment == ROPE_ATTACHMENT_START_POINT) {
        vEndPoint = m_RopePhysics.GetNode(0)->m_vPredicted;
        vForward = vEndPoint - m_RopePhysics.GetNode(1)->m_vPredicted;
    } else {
        vEndPoint = m_RopePhysics.GetNode(nNodes - 1)->m_vPredicted;
        vForward = vEndPoint - m_RopePhysics.GetNode(nNodes - 2)->m_vPredicted;
    }

    VectorMatrix(vForward, matrix);
    matrix[0][3] = vEndPoint.x;
    matrix[1][3] = vEndPoint.y;
    matrix[2][3] = vEndPoint.z;
    return true;
}
