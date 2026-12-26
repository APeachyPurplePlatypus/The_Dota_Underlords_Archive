// src: RTTI .?AVCDAC_UI_UnitModifiers@@ (event "DACHideStatusIconTooltip", registered by the panel factory client.dll:0x232eb0);
//      str "StatusTooltip". Same form as 0x236420 in 0x235bb0_CDAC_UI_UnitStatus_Handlers.cpp.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_unitstatus.h"
#include "source2/client_ui_unit_modifiers.h"
#include "source2/tier1/configvalue.h"

// src: client.dll:0x014000 (str "dac_ui_input_mode", "Set UI Input Mode ( 0 = touch, 1 = cursor )")
extern CConfigValue<int> dac_ui_input_mode; // src: client.dll:0x1149a78

// src: str "UIHideCustomLayoutTooltip" (as in 0x235bb0_CDAC_UI_UnitStatus_Handlers.cpp)
class UIHideCustomLayoutTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9cac

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0); // src: client.dll:0x229380
};

// client.dll:0x233680
bool CDAC_UI_UnitModifiers::OnHideStatusIconTooltip() {
    if (dac_ui_input_mode.Get() != 0)
        panorama::UIEngine()->DispatchEventAsync(0.0f, UIHideCustomLayoutTooltip::MakeEvent(m_pStatusContainer, "StatusTooltip"));
    return true;
}
