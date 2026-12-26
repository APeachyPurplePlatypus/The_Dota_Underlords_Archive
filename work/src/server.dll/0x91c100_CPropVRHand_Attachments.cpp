// The attachments of the VR hand model and the transforms read from them.
// src: RTTI CPropVRHand slots 9, 261, 286; str "vr_hand_origin", "vr_controller_use", "vr_controller_hold", "vr_controller_gg_hold",
//      "vr_controller_root"; schema m_nAttachUseIndex, m_nAttachHoldIndex, m_nAttachHoverIndex, m_nAttachOriginIndex
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_prop_vr_hand.h"
#include "source2/skeleton_attachment_lookup.h"
#include "source2/collision_property_inlines.h"

// server.dll:0x91c100 (255 B)
void CPropVRHand::Activate(int nActivateType) {
    CBaseAnimating::Activate(nActivateType);
    m_nAttachOriginIndex = m_pGameSceneNode->GetSkeletonInstance()->LookupAttachment("vr_hand_origin");
}

// server.dll:0x91c200 (256 B)
bool CPropVRHand::UpdateUseTransform() {
    if (!m_nAttachUseIndex)
        m_nAttachUseIndex = m_pGameSceneNode->GetSkeletonInstance()->LookupAttachment("vr_controller_use");
    if (!m_nAttachUseIndex)
        return false;
    return GetAttachment(m_nAttachUseIndex, m_matUseTransform);
}

// server.dll:0x91c300 (262 B)
bool CPropVRHand::UpdateHoldTransform() {
    if (!m_nAttachHoldIndex)
        m_nAttachHoldIndex = m_pGameSceneNode->GetSkeletonInstance()->LookupAttachment("vr_controller_hold");
    return m_nAttachHoldIndex && GetAttachment(m_nAttachHoldIndex, m_matHoldTransform);
}

// server.dll:0x91c6b0 (309 B)
matrix3x4_t CPropVRHand::GetHoverTransform() {
    if (!m_nAttachHoverIndex)
        m_nAttachHoverIndex = m_pGameSceneNode->GetSkeletonInstance()->LookupAttachment("vr_controller_gg_hold");
    if (m_nAttachHoverIndex && GetAttachment(m_nAttachHoverIndex, m_matHoverTransform))
        return m_matHoverTransform;
    return EntityToWorldTransform(m_pGameSceneNode);
}

// server.dll:0x91cde0 (200 B)
uint8_t CPropVRHand::GetRootAttachment() {
    return m_pGameSceneNode->GetSkeletonInstance()->LookupAttachment("vr_controller_root");
}
