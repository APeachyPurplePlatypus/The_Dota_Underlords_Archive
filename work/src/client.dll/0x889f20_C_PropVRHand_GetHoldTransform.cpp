// src: RTTI (.?AVC_PropVRHand@@ in client.dll, vtable slot 281 / +0x8c8);
//      schema (work/schemas/client.dll.json C_PropVRHand m_matHoldTransform +0xf9c, m_nAttachHoldIndex +0xfcc);
//      str "vr_controller_hold" @ 0xe93aa8; guess: function name.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/client_prop_vr_hand.h"

struct VRTrackedPose_t {
    Vector m_vecOrigin;
    QAngle m_angAngles;
};

static inline bool UpdateHoldAttachment(C_PropVRHand* pHand) {
    if (!pHand->m_nAttachHoldIndex) {
        pHand->m_nAttachHoldIndex = pHand->LookupAttachment("vr_controller_hold");
    }
    return pHand->m_nAttachHoldIndex && pHand->GetAttachment(pHand->m_nAttachHoldIndex, &pHand->m_matHoldTransform);
}

// client.dll:0x889f20 (361 B, 3 chunks: 0x889f20..0x88a019 + 0x88a019..0x88a075 + 0x88a075..0x88a089)
VRMatrix3x4_t C_PropVRHand::GetHoldTransform(bool bUseTrackedTransform) {
    if (bUseTrackedTransform && UpdateHoldAttachment(this)) {
        VRMatrix3x4_t matHoldToHand;
        if (VRAnimating_GetAttachmentLocalMatrix(this, m_nAttachHoldIndex, &matHoldToHand)) {
            VRTrackedPose_t pose = { m_vTrackedPosition, m_qTrackedAngles };
            VRMatrix3x4_t matHandToWorld;
            VRAngleMatrix(pose.m_angAngles, pose.m_vecOrigin, matHandToWorld);
            return matHandToWorld * matHoldToHand;
        }
    }
    if (UpdateHoldAttachment(this)) {
        return m_matHoldTransform;
    }
    return GetTrackedTransform();
}
