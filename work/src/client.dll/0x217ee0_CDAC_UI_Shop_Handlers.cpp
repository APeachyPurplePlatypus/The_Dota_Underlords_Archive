// src: RTTI .?AVCDAC_UI_Shop@@ (handlers registered by the constructor client.dll:0x211b00); str "Visible", "Shop.Unavailable"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_dac_input.h"
#include "source2/client_ui_shop.h"
#include "source2/panorama_event.h"
#include "source2/panorama/iuisoundsystem.h"

// The event as 0x0b1a90_client_dac_ui_events_batch22.cpp declares it (DACShopVisibilityEvent).
class DACShopVisibilityChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a95d0
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0x217ee0
bool CDAC_UI_Shop::OnCloseShop() {
    if (m_pPanel->HasClass("Visible")) {
        m_pPanel->SetHitTest(false);
        panorama::UIEngine()->UISoundSystem()->PlaySound("Shop.Unavailable", 2, 1.0f, 0.5f, 1.0f);
        m_pPanel->SetHasClass("Visible", false);
        panorama::UIEngine()->DispatchEvent(DACShopVisibilityChanged::MakeEvent(nullptr));
        g_DACInput.SetInputMode(3, false);
        m_bUnk188 = false;
    }
    return true;
}
