// src: str "ClientUIStateChanged" (event type client.dll:0x10a8230; the event registration stub client.dll:0x001820 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@HH@panorama@@
// ClientUIStateChanged(int, int) event, CreateEventFromString (client.dll:0x73fb0, 260 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class ClientUIStateChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8230

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1); // src: client.dll:0x73eb0 (out of line)
};

// client.dll:0x73fb0 (260 B)
panorama::IUIEvent* ClientUIStateChanged::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent2FromString<ClientUIStateChanged, int, int>(pPanel, pchEvent, ppchEventEnd);
}
