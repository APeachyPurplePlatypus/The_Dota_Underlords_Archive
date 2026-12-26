// src: str "DACShowPartyCode" (event type client.dll:0x10a90d0; the event registration stub client.dll:0x0159b0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACShowPartyCode(bool) event, CreateEventFromString (client.dll:0x1a49c0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowPartyCode {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a90d0

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0); // src: client.dll:0xf4d80 (out of line)
};

// client.dll:0x1a49c0 (224 B)
panorama::IUIEvent* DACShowPartyCode::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACShowPartyCode, bool>(pPanel, pchEvent, ppchEventEnd);
}
