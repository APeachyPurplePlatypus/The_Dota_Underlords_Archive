// src: str "UIPopupButtonClicked" (event type client.dll:0x10c9cb8; the event registration stub client.dll:0x060580 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@PEBD@panorama@@
// UIPopupButtonClicked(const char*) panel event, CreateEventFromString (client.dll:0x93ecc0, 240 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIPopupButtonClicked {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9cb8

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0); // src: client.dll:0x1d48c0 (out of line)
};

// client.dll:0x93ecc0 (240 B)
panorama::IUIEvent* UIPopupButtonClicked::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<UIPopupButtonClicked, const char*>(pPanel, pchEvent, ppchEventEnd);
}
