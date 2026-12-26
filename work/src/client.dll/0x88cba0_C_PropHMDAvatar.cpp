// src: RTTI (.?AVC_PropHMDAvatar@@ in client.dll:0x88cba0, 0x88d1a0)
// Reconstructed Source 2 C_PropHMDAvatar methods (OnDataChanged, GetTransformedClientOrigin).

#include "../../include/source2/client_prop_hmd_avatar.h"

// client.dll:0x88cba0 (301 B)
void C_PropHMDAvatar::OnDataChanged(int32_t nUpdateType) {
    BaseAnimatingOnDataChanged(nUpdateType);
    OnShadowEffectChanged();
    CVRHMDAvatar* pAvatar = GetHMDAvatar();
    if (pAvatar && pAvatar->IsPlayer() && pAvatar->m_bIsLocalVRPlayer) {
        if (nUpdateType == 0) {
            m_nSceneObjectOverrideFlags |= 1;
        }
        if (IsUsingLocalTracking() && !g_pVRSystemA->IsTrackingPaused()) {
            AvatarSceneNode()->SetAbsOrigin(GetTrackedOrigin());
            AvatarSceneNode()->SetAbsAngles(GetTrackedAngles());
            return;
        }
    }
    CVRSceneNodeView* pNode = AvatarSceneNode();
    pNode->EnsureAbsTransform();
    SetTrackedOrigin(pNode->m_vecAbsOrigin);
    CVRSceneNodeView* pNode2 = AvatarSceneNode();
    pNode2->EnsureAbsTransform();
    SetTrackedAngles(pNode2->m_angAbsRotation);
}

// client.dll:0x88d1a0 (74 B)
void C_PropHMDAvatar::GetTransformedClientOrigin(Vector* pOut) const {
    Vector vTrans;
    vTrans.x = m_mClientTransform.m03;
    vTrans.y = m_mClientTransform.m13;
    vTrans.z = m_mClientTransform.m23;
    HMDAvatarTransformPoint(pOut, vTrans, m_mClientTransform);
}
