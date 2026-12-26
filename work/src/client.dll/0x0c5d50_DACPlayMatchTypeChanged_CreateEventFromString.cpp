// src: str "DACPlayMatchTypeChanged" (event type client.dll:0x10a875c; the event registration stub client.dll:0x007360 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent3@HHH@panorama@@
// DACPlayMatchTypeChanged(int, int, int) event, CreateEventFromString (client.dll:0xc5d50, 288 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayMatchTypeChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a875c

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1, int a2); // src: client.dll:0xc5c40 (out of line)
};

// client.dll:0xc5d50 (288 B)
panorama::IUIEvent* DACPlayMatchTypeChanged::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent3FromString<DACPlayMatchTypeChanged, int, int, int>(pPanel, pchEvent, ppchEventEnd);
}
