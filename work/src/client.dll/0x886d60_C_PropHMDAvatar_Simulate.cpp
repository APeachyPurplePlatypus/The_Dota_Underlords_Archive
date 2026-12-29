// src: RTTI (.?AVC_PropHMDAvatar@@, vtable 0xe986e8 slot 84 client.dll:0x886d60);
//      str "vr_panel_view_focus_max_distance" (client.dll:0x052d20 -> 0x11762e0)
#include "source2/client_prop_hmd_avatar.h"
#include "source2/client_vr_hand_model_override.h"
#include "source2/client_entity_handle_lookup.h"

// src: guess - C_PropHMDAvatar::Simulate (slot 84): updates VR panel view focus for local VR player
//      and ticks post-avatar updates on each VR controller's hand attachments.
// client.dll:0x886d60 (500 B, 3 chunks)
bool C_PropHMDAvatar::Simulate() {
    if (GetHMDAvatar() && GetHMDAvatar()->m_bIsLocalVRPlayer) {
        C_BasePlayer* pPlayer = static_cast<C_BasePlayer*>(static_cast<C_BaseEntity*>(GetHMDAvatar()));
        UpdateVRPanelViewFocus(GetRenderOrigin(), EyeAngles(), vr_panel_view_focus_max_distance.GetFloat(), pPlayer->GetFOV());
    }

    for (int i = 0; i < 4; ++i) {
        if (i >= 0 && i < 4) {
            C_PropVRHand* pHand = static_cast<C_PropVRHand*>(ClientEntityFromHandle(m_hVRControllers[i]));
            if (pHand && pHand->GetHMDAvatar()) {
                for (int j = 0; j < pHand->m_hAttachments.m_Size; ++j) {
                    C_BaseVRHandAttachment* pAtt = static_cast<C_BaseVRHandAttachment*>(
                        ClientEntityFromHandle(pHand->m_hAttachments.m_Memory.m_pMemory[j]));
                    if (pAtt) {
                        pAtt->OnPostAvatarUpdate();
                    }
                }
            }
        }
    }
    return true;
}
