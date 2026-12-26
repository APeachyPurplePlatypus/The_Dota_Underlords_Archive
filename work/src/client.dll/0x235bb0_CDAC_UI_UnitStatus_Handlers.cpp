// src: RTTI .?AVCDAC_UI_UnitStatus@@ (client.dll): event handlers registered by the constructor client.dll:0x233b30;
//      str "HighRollerContainer", "LegendaryDescription", "AbilityTooltip".
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_unitstatus.h"
#include "../../include/source2/tier1/configvalue.h"

using namespace panorama;

// src: client.dll:0x014000 (str "dac_ui_input_mode", "Set UI Input Mode ( 0 = touch, 1 = cursor )")
extern CConfigValue<int> dac_ui_input_mode; // src: client.dll:0x1149a78

// src: str "UIHideCustomLayoutTooltip" (event type client.dll:0x10c9cac); the event's out-of-line factory is
//      client.dll:0x229380 (work/src/client.dll/0x229380_UIHideCustomLayoutTooltip_MakeEvent.cpp).
// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIHideCustomLayoutTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9cac

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0);
};

// client.dll:0x235bb0; event "DACUnitHideLegendaryTooltip"
bool CDAC_UI_UnitStatus::OnUnitHideLegendaryTooltip() {
    CPanel2D* pContainer = FindChildInLayoutFile("HighRollerContainer");
    if (pContainer)
        UIEngine()->DispatchEventAsync(0.0f, UIHideCustomLayoutTooltip::MakeEvent(pContainer, "LegendaryDescription"));
    return false;
}

// client.dll:0x236420; event "DACUnitHideAbilityTooltip"
bool CDAC_UI_UnitStatus::OnUnitHideAbilityTooltip() {
    if (dac_ui_input_mode.Get() != 0)
        UIEngine()->DispatchEventAsync(0.0f, UIHideCustomLayoutTooltip::MakeEvent(m_pAbilitySnippetContainer, "AbilityTooltip"));
    return true;
}
