// game/client/dac/ui/popups/dac_ui_popup_reward.cpp
// src: RTTI (.?AVCDAC_UI_Popup_Reward@@ vtable client.dll:0xd411c8, slot 80 -> client.dll:0x1ce650, 132 B);
//      str "DACRewardPopupClosed" (event type global client.dll:0x10a8ec0, dyninit 0x0139f0);
//      reuses source2/client_ui_popup_reward.h, source2/panorama_event.h, source2/panorama_panel2d.h.

#include "source2/client_ui_popup_reward.h"
#include "source2/panorama_event.h"
#include "source2/panorama_panel2d.h"

namespace panorama {

// src: str "DACRewardPopupClosed" (client.dll:0x10a8ec0)
struct DACRewardPopupClosed {
    static CUIEventType s_EventType;
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

} // namespace panorama

// src: guess - vtable slot 80, dispatches DACRewardPopupClosed async event when the reward popup closes (client.dll:0x1ce650, 132 B)
void CDAC_UI_Popup_Reward::OnPopupClosed() {
    panorama::UIEngine()->DispatchEventAsync(0.0f, panorama::DACRewardPopupClosed::MakeEvent(nullptr));
}
