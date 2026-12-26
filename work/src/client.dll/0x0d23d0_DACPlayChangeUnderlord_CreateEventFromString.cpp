// src: str "DACPlayChangeUnderlord" (event type client.dll:0x10a87b8; the event registration stub client.dll:0x007d40 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@H@panorama@@
// DACPlayChangeUnderlord(int) panel event, CreateEventFromString (client.dll:0xd23d0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayChangeUnderlord {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a87b8

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0xd22d0 (out of line)
};

// client.dll:0xd23d0 (224 B)
panorama::IUIEvent* DACPlayChangeUnderlord::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACPlayChangeUnderlord, int>(pPanel, pchEvent, ppchEventEnd);
}
