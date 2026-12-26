// src: RTTI .?AVCDAC_UI_Synergy_Icon@@, .?AVCDAC_UI_Synergy_Icon_NoBars@@;
//      client.dll:0x21b780 (112 B, event "DACSynergyIconHideTooltip"),
//      client.dll:0x21bad0 (112 B, event "DACSynergyIconHideTooltip").
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_panels.h"
#include "../../include/source2/client_panorama_uievent_factories.h"
#include "../../include/source2/tier1/configvalue.h"

extern CConfigValue<int> dac_ui_input_mode; // src: client.dll:0x1149a78

class DACHideSynergyTooltip {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget); // src: client.dll:0x20f810
};

class DACShowSynergyHighlight {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x1379a0
};

// client.dll:0x21b780
bool CDAC_UI_Synergy_Icon::OnHideTooltip() {
    if (dac_ui_input_mode.Get() != 0) {
        panorama::UIEngine()->DispatchEventAsync(0.0f, DACHideSynergyTooltip::MakeEvent(this));
        panorama::UIEngine()->DispatchEvent(DACShowSynergyHighlight::MakeEvent(this, m_eKeyword));
    }
    return true;
}

// client.dll:0x21bad0
bool CDAC_UI_Synergy_Icon_NoBars::OnSynergyIconHideTooltip() {
    if (dac_ui_input_mode.Get() != 0) {
        panorama::UIEngine()->DispatchEventAsync(0.0f, DACHideSynergyTooltip::MakeEvent(this));
        panorama::UIEngine()->DispatchEvent(DACShowSynergyHighlight::MakeEvent(this, m_eKeyword));
    }
    return true;
}
