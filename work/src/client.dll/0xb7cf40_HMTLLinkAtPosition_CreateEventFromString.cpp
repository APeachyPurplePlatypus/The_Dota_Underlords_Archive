// src: str "HMTLLinkAtPosition" (event type client.dll:0x104d09c; the event registration stub client.dll:0x0703d0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@PEBD_N@panorama@@
// HMTLLinkAtPosition(const char*, bool) event, CreateEventFromString (client.dll:0xb7cf40, 280 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HMTLLinkAtPosition {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d09c

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, bool a1); // src: client.dll:0xb7f3c0 (out of line)
};

// client.dll:0xb7cf40 (280 B)
panorama::IUIEvent* HMTLLinkAtPosition::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreatePanelEvent2FromString<HMTLLinkAtPosition, const char*, bool>(pPanel, pchEvent, ppchEventEnd);
}
