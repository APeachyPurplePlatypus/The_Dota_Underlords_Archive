// src: RTTI (.?AVCDAC_UI_AvatarImage@@, .?AVCDAC_UI_UserControl@@,
//            .?AV?$CCallbackImpl@$0BA@@@, .?AVCPanel2D@panorama@@ in client.dll)
//      imp steam_api64.dll!SteamAPI_UnregisterCallback
// Reconstructed Source 2 CDAC_UI_AvatarImage methods (client.dll, 4 roots / 6 RVAs / +501 B):
//   ~CDAC_UI_AvatarImage scalar deleting dtor (0x113770, 120 B),
//   OnThink (0x113a90, 3-ch 173 B),
//   OnStyleFlagsChanged (0x113b80, 120 B),
//   OnLayoutChanged (0x113c00, 88 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_dac_avatarimage.h"

// client.dll:0x113770 (120 B, scalar deleting destructor)
CDAC_UI_AvatarImage::~CDAC_UI_AvatarImage() {}

// client.dll:0x113a90 (3-chunk CHAININFO 173 B)
void CDAC_UI_AvatarImage::OnThink() {
    if (m_nAvatarHandle == -1 && !PanelOps()->BIsLayoutInvalid() && PanelOps()->BIsVisible()) {
        RequestAvatarImage();
    } else if (!m_bRequested) {
        QueryAvatarHandle();
        m_bRequested = true;
    }
    if (m_bRetryEnabled && m_pImage && m_pImage->m_pTexture) {
        if (m_TimerB.IsActive()) {
            m_TimerB.Cancel();
        }
        m_TimerB.Start(1.0);
    }
    DacPanel2D_BaseThink(this);
}

// client.dll:0x113b80 (120 B)
void CDAC_UI_AvatarImage::OnStyleFlagsChanged() {
    if (!m_bRequested && PanelOps()->GetWindow()->IsVisible()) {
        QueryAvatarHandle();
        m_bRequested = true;
    }
    if (m_pPanel->GetParent()) {
        m_pPanel->GetParent()->ClientPtr()->OnChildStylesChanged(); // IUIPanelClient slot 33
    }
}

// client.dll:0x113c00 (88 B)
void CDAC_UI_AvatarImage::OnLayoutChanged() {
    PanelOps()->MarkLayoutDirty();
    if (m_nAvatarHandle > 0) {
        if (QueryAvatarHandle() != m_nAvatarHandle) {
            if (m_pImage) {
                m_pImage->SetImage(nullptr);
                m_nAvatarHandle = -1;
                m_bRequested = false;
                m_TimerA.Cancel();
            }
        }
    }
}
