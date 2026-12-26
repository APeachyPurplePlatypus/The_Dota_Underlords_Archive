// src: str "DACHideSynergyTooltip" (event type client.dll:0x10a9574); RTTI .?AVCUIPanelEvent0@panorama@@
// DACHideSynergyTooltip() panel event: the out-of-line event factory (client.dll:0x20f810, 247 B) that the event's
// CreateEventFromString (client.dll:0x20f910) and the dispatching code (CDAC_UI_Synergy_Icon::OnHideTooltip
// client.dll:0x21b7a9, CDAC_UI_Synergy_Icon_NoBars::OnSynergyIconHideTooltip client.dll:0x21baf9) call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACHideSynergyTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9574

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget);
};

// client.dll:0x20f810 (247 B)
panorama::IUIEvent* DACHideSynergyTooltip::MakeEvent(panorama::IUIPanelClient* pTarget)
{
    return new panorama::CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
}
