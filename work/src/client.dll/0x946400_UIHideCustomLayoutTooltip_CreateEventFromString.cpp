// src: str "UIHideCustomLayoutTooltip" (event type client.dll:0x10c9cac; the event registration stub client.dll:0x0616d0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@PEBD@panorama@@
// UIHideCustomLayoutTooltip(const char*) panel event, CreateEventFromString (client.dll:0x946400, 240 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIHideCustomLayoutTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9cac

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0); // src: client.dll:0x229380 (out of line)
};

// client.dll:0x946400 (240 B)
panorama::IUIEvent* UIHideCustomLayoutTooltip::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<UIHideCustomLayoutTooltip, const char*>(pPanel, pchEvent, ppchEventEnd);
}
