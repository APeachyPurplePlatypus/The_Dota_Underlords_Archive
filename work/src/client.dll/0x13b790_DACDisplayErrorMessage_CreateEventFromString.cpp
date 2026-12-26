// src: str "DACDisplayErrorMessage" (event type client.dll:0x10a8d94; the event registration stub client.dll:0x0109d0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@PEBD@panorama@@
// DACDisplayErrorMessage(const char*) event, CreateEventFromString (client.dll:0x13b790, 240 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACDisplayErrorMessage {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d94

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0); // src: client.dll:0x13b680 (out of line)
};

// client.dll:0x13b790 (240 B)
panorama::IUIEvent* DACDisplayErrorMessage::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACDisplayErrorMessage, const char*>(pPanel, pchEvent, ppchEventEnd);
}
