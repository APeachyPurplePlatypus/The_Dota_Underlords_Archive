// src: str "DACDevShowRoundStart" (event type client.dll:0x10a9364; the event registration stub client.dll:0x01adf0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@M@panorama@@
// DACDevShowRoundStart(float) event, CreateEventFromString (client.dll:0x1eacf0, 228 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACDevShowRoundStart {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9364

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, float a0); // src: client.dll:0x1eabf0 (out of line)
};

// client.dll:0x1eacf0 (228 B)
panorama::IUIEvent* DACDevShowRoundStart::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACDevShowRoundStart, float>(pPanel, pchEvent, ppchEventEnd);
}
