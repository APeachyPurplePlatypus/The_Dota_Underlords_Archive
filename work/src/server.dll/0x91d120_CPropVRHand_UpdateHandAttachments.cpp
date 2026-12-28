// The entities attached to a VR hand follow the attachment "vr_hand_origin" of the hand model.
// src: RTTI CPropVRHand slot 274; schema m_hAttachments, m_nAttachOriginIndex
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_prop_vr_hand.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/collision_property_inlines.h"

// guess: names. Position and angles of a matrix as values: in the shipped frame both lie side by side, as the compiler places
// temporaries; named locals would be aligned to 8 bytes.
inline Vector MatrixOrigin(const matrix3x4_t& matrix) {
    return Vector(matrix.m_flMatVal[0][3], matrix.m_flMatVal[1][3], matrix.m_flMatVal[2][3]);
}

inline QAngle MatrixToAngles(const matrix3x4_t& matrix) {
    QAngle angles;
    Server_VRHandMatrixAngles(matrix, angles);
    return angles;
}

// src: a function of its own in the Linux build (0x11032c0)
inline matrix3x4_t CPropVRHand::GetOriginTransform() {
    if (m_nAttachOriginIndex) {
        matrix3x4_t matOrigin;
        GetAttachment(m_nAttachOriginIndex, matOrigin);
        return matOrigin;
    }
    return EntityToWorldTransform(m_pGameSceneNode);
}

// src: a function of its own in the Linux build (0x1102fd0)
inline void CPropVRHand::UpdateHandAttachments(const Vector& vecOrigin, const QAngle& angles, float flScale) {
    for (int i = 0; i < m_hAttachments.Count(); i++) {
        CBaseVRHandAttachment* pAttachment = static_cast<CBaseVRHandAttachment*>(EntityInstanceFromHandle(g_pEntityList, m_hAttachments[i]));
        if (pAttachment && pAttachment->IsFollowingHand()) {
            pAttachment->UpdateTransformFromHand(vecOrigin, angles, flScale);
            pAttachment->OnTransformUpdated();
            pAttachment->StudioFrameAdvance();
        }
    }
}

// server.dll:0x91d120 (415 B)
void CPropVRHand::UpdateHandAttachments() {
    matrix3x4_t matOrigin = GetOriginTransform();
    float flScale = m_pGameSceneNode->GetSkeletonInstance()->m_flScale;
    UpdateHandAttachments(MatrixOrigin(matOrigin), MatrixToAngles(matOrigin), flScale);
}
