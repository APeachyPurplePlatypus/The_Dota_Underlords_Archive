// src: RTTI .?AVCDAC_UI_Synergy_Icon@@ (client.dll): event handlers registered by the constructor client.dll:0x21ab80
//      (events "DACSynergyIconShowTooltip", "DACSynergyIconHideTooltip", "DACSynergyIconActivate"), and the same handlers
//      of RTTI .?AVCDAC_UI_Synergy_Icon_NoBars@@ (constructor client.dll:0x21b920).
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_panels.h"
#include "../../include/source2/client_panorama_uievent_factories.h"
#include "../../include/source2/tier1/configvalue.h"

// src: client.dll:0x014000 (str "dac_ui_input_mode", "Set UI Input Mode ( 0 = touch, 1 = cursor )")
extern CConfigValue<int> dac_ui_input_mode; // src: client.dll:0x1149a78

// src: str "DACShowSynergyHighlight" (event type client.dll:0x10a8d10); the event's out-of-line factory is
//      client.dll:0x1379a0 (work/src/client.dll/0x1379a0_DACShowSynergyHighlight_MakeEvent.cpp).
// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowSynergyHighlight {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d10

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0x21b6f0; event "DACSynergyIconShowTooltip"
bool CDAC_UI_Synergy_Icon::OnShowTooltip() {
    if (dac_ui_input_mode.Get() != 0 && m_bTooltipEnabled) {
        panorama::UIEngine()->DispatchEventAsync(0.0f, CreateUIEvent_DACShowSynergyTooltip(this, m_eKeyword, m_PlayerSlot, m_bHighlighted));
        panorama::UIEngine()->DispatchEvent(DACShowSynergyHighlight::MakeEvent(this, m_eKeyword));
    }
    return true;
}

// client.dll:0x21ba40; event "DACSynergyIconShowTooltip"
bool CDAC_UI_Synergy_Icon_NoBars::OnSynergyIconShowTooltip() {
    if (dac_ui_input_mode.Get() != 0 && m_bTooltipEnabled) {
        panorama::UIEngine()->DispatchEventAsync(0.0f, CreateUIEvent_DACShowSynergyTooltip(this, m_eKeyword, m_PlayerSlot, false));
        panorama::UIEngine()->DispatchEvent(DACShowSynergyHighlight::MakeEvent(this, m_eKeyword));
    }
    return true;
}
