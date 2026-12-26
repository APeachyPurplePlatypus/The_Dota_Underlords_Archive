// src: RTTI panorama::CToggleButton slot 10, inherited by CDAC_UI_SettingsCheckbox.
// src: str "Activated" (registrar 0x65bd0).
#define SOURCE2_NO_GLOBAL_NEW
#include "./include/p3_panorama_button.h"
#include "source2/panorama_events_p22.h"

namespace panorama {

// src: guess - event source 2 accompanies keyboard activation.
static constexpr auto kKeyboard = static_cast<EPanelEventSource_t>(2);

static IUIEvent* MakeActivatedEvent(IUIPanelClient* target) {
    return new CUIPanelEvent1<EPanelEventSource_t>(
        g_EventType_Activated, target ? target->UIPanel() : nullptr, kKeyboard);
}

bool CToggleButton::OnKeyTyped(const KeyData_t& code) {
    if (code.m_unCode == ' ') {
        if (g_pUIEngine->AnyHandlerRegisteredForEvent(g_Event_Activated))
            UIEngine()->DispatchEvent(MakeActivatedEvent(this));
        return true;
    }
    return false;
}

} // namespace panorama
