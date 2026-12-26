// src: str "UIShowTitleImageTextTooltipStyled" (event type client.dll:0x10c9c90; the event registration stub client.dll:0x061540 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent4@PEBDPEBDPEBDPEBD@panorama@@
// UIShowTitleImageTextTooltipStyled(const char*, const char*, const char*, const char*) panel event, CreateEventFromString (client.dll:0x949950, 648 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIShowTitleImageTextTooltipStyled {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9c90

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1, const char* a2, const char* a3) {
        return new panorama::CUIPanelEvent4<const char*, const char*, const char*, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2, a3);
    }
};

// CreateEventFromString of the event (client.dll:0x949950, 648 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreatePanelEvent4FromString<UIShowTitleImageTextTooltipStyled, const char*, const char*, const char*, const char*>(panorama::IUIPanel*, const char*, const char**);
