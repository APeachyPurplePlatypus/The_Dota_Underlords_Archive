// src: RTTI .?AVC_PropVRTrackedObject@@ (client.dll vtable 0xe96d30) slot 267; schema C_PropVRTrackedObject
#include "../../include/source2/client_prop_vr_hand.h"

void MatrixInverseGeneral(const VRMatrix3x4_t& in, VRMatrix3x4_t& out); // src: client.dll:0xada1e0
extern Vector vec3_invalid; // src: client.dll:0x104a860

// The local-to-world matrix of a scene node, brought up to date first (as in C_BaseEntity::RenderableToWorldTransform).
static inline const VRMatrix3x4_t& EntityToWorldTransform(CGameSceneNode* pNode) {
    if (pNode->m_nWorldSpaceDirtyFlags != 0 || *reinterpret_cast<const Vector*>(pNode->m_vRenderOrigin) != vec3_invalid)
        pNode->UpdateWorldTransform();
    return *reinterpret_cast<const VRMatrix3x4_t*>(pNode->m_mNodeToWorld);
}

// client.dll:0x88d240 (205 B)
VRMatrix3x4_t C_PropVRTrackedObject::EntityToTrackedTransform(const VRMatrix3x4_t& matWorld) {
    VRMatrix3x4_t matResult;
    if (!IsUsingLocalTracking()) {
        matResult = matWorld;
    } else {
        VRMatrix3x4_t matWorldToEntity, matDelta;
        MatrixInverseGeneral(EntityToWorldTransform(m_pGameSceneNode), matWorldToEntity);
        VRConcatTransforms(m_mClientTransform, matWorldToEntity, matDelta);
        VRConcatTransforms(matDelta, matWorld, matResult);
    }
    return matResult;
}
