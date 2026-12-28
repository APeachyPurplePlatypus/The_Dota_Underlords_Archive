// src: RTTI .?AVCDAC_UI_DelayedPressButton@@ (vtable client.dll:0xd1b198, slots 14 and 15; handlers registered by the factory
//      client.dll:0x11dcf0)
// Linked with /GL: the global engine pointer is read after the member store in all five functions; the shipped link knows that
// nobody takes its address, a single object file does not and reads it first.
#include "source2/client_dac_ui_delayed_press_button.h"
#include "source2/panorama/iuiengine.h"
#include "source2/tier1/configvalue.h"

extern CConfigValue<int> dac_ui_input_mode; // src: client.dll:0x1149a78 (0 = touch, 1 = cursor)

namespace panorama {
IUIEvent* CreateUIEvent_DACTapTimerFinished(IUIPanelClient* pTarget); // src: client.dll:0x11dee0
}

const int k_nInputModeTouch = 0; // guess: name

// guess: name. Dispatches the event that an attribute of the layout file names. Expanded in four functions: client.dll:0x11e6c0
// (in both branches), 0x11e7f0, 0x11e880, 0x11e910.
static inline void DispatchEventText(panorama::IUIPanelClient* pPanel, const char* pszEvent) {
    if (!pszEvent || !*pszEvent)
        return;
    panorama::IUIEngine* pEngine = panorama::UIEngine();
    const char* pszEnd = nullptr;
    if (panorama::IUIEvent* pEvent = pEngine->CreateEventFromString(pPanel->UIPanel(), pszEvent, &pszEnd))
        panorama::UIEngine()->DispatchEvent(pEvent);
}

// client.dll:0x11e6c0 (178 B)
bool CDAC_UI_DelayedPressButton::OnMouseButtonUp(const panorama::MouseData_t& code) {
    if (dac_ui_input_mode.Get() == k_nInputModeTouch) {
        m_bPressed = false;
        if (m_bWaitingForHold)
            DispatchEventText(this, m_sOnTapped.m_pString);
        else
            DispatchEventText(this, m_sOnReleased.m_pString);
    }
    return CPanel2D::OnMouseButtonUp(code);
}

// client.dll:0x11e780 (107 B)
bool CDAC_UI_DelayedPressButton::OnMouseButtonDown(const panorama::MouseData_t& code) {
    if (dac_ui_input_mode.Get() == k_nInputModeTouch) {
        m_bPressed = true;
        m_bWaitingForHold = true;
        panorama::UIEngine()->DispatchEventAsync(m_flMinHoldDuration, panorama::CreateUIEvent_DACTapTimerFinished(this));
    }
    return CPanel2D::OnMouseButtonDown(code);
}

// client.dll:0x11e7f0 (141 B)
bool CDAC_UI_DelayedPressButton::OnTapTimerFinished() {
    m_bWaitingForHold = false;
    if (m_bPressed)
        DispatchEventText(this, m_sOnHeld.m_pString);
    return true;
}

// client.dll:0x11e880 (143 B)
bool CDAC_UI_DelayedPressButton::OnDACMouseOver() {
    if (dac_ui_input_mode.Get() != k_nInputModeTouch)
        DispatchEventText(this, m_sOnHeld.m_pString);
    return true;
}

// client.dll:0x11e910 (143 B)
bool CDAC_UI_DelayedPressButton::OnDACMouseOut() {
    if (dac_ui_input_mode.Get() != k_nInputModeTouch)
        DispatchEventText(this, m_sOnReleased.m_pString);
    return true;
}
