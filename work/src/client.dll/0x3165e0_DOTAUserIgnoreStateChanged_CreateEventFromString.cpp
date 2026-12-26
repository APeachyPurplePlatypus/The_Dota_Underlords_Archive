// src: str "DOTAUserIgnoreStateChanged" (event type client.dll:0x10ae1b8; the event registration stub client.dll:0x02df20 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_K@panorama@@
// DOTAUserIgnoreStateChanged(uint64_t) event, CreateEventFromString (client.dll:0x3165e0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DOTAUserIgnoreStateChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10ae1b8

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0); // src: client.dll:0x3164e0 (out of line)
};

// client.dll:0x3165e0 (224 B)
panorama::IUIEvent* DOTAUserIgnoreStateChanged::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DOTAUserIgnoreStateChanged, uint64_t>(pPanel, pchEvent, ppchEventEnd);
}
