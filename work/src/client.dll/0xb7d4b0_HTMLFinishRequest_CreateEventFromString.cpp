// src: str "HTMLFinishRequest" (event type client.dll:0x104d088; the event registration stub client.dll:0x0705c0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@PEBDPEBD@panorama@@
// HTMLFinishRequest(const char*, const char*) event, CreateEventFromString (client.dll:0xb7d4b0, 288 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HTMLFinishRequest {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d088

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1); // src: client.dll:0xb7f670 (out of line)
};

// client.dll:0xb7d4b0 (288 B)
panorama::IUIEvent* HTMLFinishRequest::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreatePanelEvent2FromString<HTMLFinishRequest, const char*, const char*>(pPanel, pchEvent, ppchEventEnd);
}
