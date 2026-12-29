// The entities attached to a VR hand follow the attachment "vr_hand_origin" of the hand model.
// src: RTTI C_PropVRHand slot 271 (client.dll:0x88a4f0); schema m_hAttachments, m_nAttachOriginIndex
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_vr_hand_model_override.h"
#include "source2/client_entity_handle_lookup.h"

extern Vector vec3_invalid; // src: client.dll:0x104a860

// The local-to-world matrix of a scene node, brought up to date first (as in C_PropVRTrackedObject::EntityToTrackedTransform).
static inline const VRMatrix3x4_t& VRNodeEntityToWorldTransform(CGameSceneNode* pNode) {
    if (pNode->m_nWorldSpaceDirtyFlags != 0 || *reinterpret_cast<const Vector*>(pNode->m_vRenderOrigin) != vec3_invalid)
        pNode->UpdateWorldTransform();
    return *reinterpret_cast<const VRMatrix3x4_t*>(pNode->m_mNodeToWorld);
}

// guess: names. Position and angles of a matrix as values, matching server CPropVRHand::UpdateHandAttachments.
static inline Vector MatrixOrigin(const VRMatrix3x4_t& matrix) {
    return Vector(matrix.m03, matrix.m13, matrix.m23);
}

static inline QAngle MatrixToAngles(const VRMatrix3x4_t& matrix) {
    QAngle angles;
    VRMatrixAngles(matrix, angles);
    return angles;
}

inline VRMatrix3x4_t C_PropVRHand::GetOriginTransform() {
    if (m_nAttachOriginIndex) {
        VRMatrix3x4_t matOrigin;
        GetAttachment(m_nAttachOriginIndex, &matOrigin);
        return matOrigin;
    }
    return VRNodeEntityToWorldTransform(m_pGameSceneNode);
}

inline void C_PropVRHand::UpdateHandAttachments(const Vector& vecOrigin, const QAngle& angles, float flScale) {
    for (int i = 0; i < m_hAttachments.m_Size; i++) {
        C_BaseVRHandAttachment* pAttachment = static_cast<C_BaseVRHandAttachment*>(ClientEntityFromHandle(m_hAttachments.m_Memory.m_pMemory[i]));
        if (pAttachment && pAttachment->IsFollowingHand()) {
            pAttachment->UpdateTransformFromHand(vecOrigin, angles, flScale);
            pAttachment->OnTransformUpdated();
            pAttachment->StudioFrameAdvance(0);
        }
    }
}

// client.dll:0x88a4f0 (449 B)
void C_PropVRHand::UpdateHandAttachments() {
    VRMatrix3x4_t matOrigin = GetOriginTransform();
    float flScale = m_pGameSceneNode->GetSkeletonInstance()->m_flScale;
    UpdateHandAttachments(MatrixOrigin(matOrigin), MatrixToAngles(matOrigin), flScale);
}
