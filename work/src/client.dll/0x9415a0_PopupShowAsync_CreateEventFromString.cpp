// src: str "PopupShowAsync" (event type client.dll:0x10c9c04; the event registration stub client.dll:0x0609c0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@PEBD@panorama@@
// PopupShowAsync(const char*) event, CreateEventFromString (client.dll:0x9415a0, 240 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class PopupShowAsync {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9c04

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0); // src: client.dll:0x941490 (out of line)
};

// client.dll:0x9415a0 (240 B)
panorama::IUIEvent* PopupShowAsync::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<PopupShowAsync, const char*>(pPanel, pchEvent, ppchEventEnd);
}
