// src: str "HTMLURLChanged" (event type client.dll:0x104d080; the event registration stub client.dll:0x070da0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@PEBDPEBD@panorama@@
// HTMLURLChanged(const char*, const char*) event, CreateEventFromString (client.dll:0xb7e800, 288 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HTMLURLChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d080

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1); // src: client.dll:0xb7fa20 (out of line)
};

// client.dll:0xb7e800 (288 B)
panorama::IUIEvent* HTMLURLChanged::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreatePanelEvent2FromString<HTMLURLChanged, const char*, const char*>(pPanel, pchEvent, ppchEventEnd);
}
