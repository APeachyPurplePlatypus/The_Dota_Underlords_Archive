// src: str "UIShowTooltipAtPos" (event type client.dll:0x10c9c9c; the event registration stub client.dll:0x061730 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent3@MMPEAVIUIEvent@panorama@@@panorama@@
// UIShowTooltipAtPos(float, float, panorama::IUIEvent*) panel event, CreateEventFromString (client.dll:0x949de0, 580 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIShowTooltipAtPos {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9c9c

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, float a0, float a1, panorama::IUIEvent* a2) {
        return new panorama::CUIPanelEvent3<float, float, panorama::IUIEvent*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
    }
};

// CreateEventFromString of the event (client.dll:0x949de0, 580 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreatePanelEvent3FromString<UIShowTooltipAtPos, float, float, panorama::IUIEvent*>(panorama::IUIPanel*, const char*, const char**);
