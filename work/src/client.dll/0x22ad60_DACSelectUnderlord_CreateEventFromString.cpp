// src: str "DACSelectUnderlord" (event type client.dll:0x10a9620; the event registration stub client.dll:0x01eb50 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACSelectUnderlord(int) event, CreateEventFromString (client.dll:0x22ad60, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSelectUnderlord {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9620

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x22ac60 (out of line)
};

// client.dll:0x22ad60 (224 B)
panorama::IUIEvent* DACSelectUnderlord::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACSelectUnderlord, int>(pPanel, pchEvent, ppchEventEnd);
}
