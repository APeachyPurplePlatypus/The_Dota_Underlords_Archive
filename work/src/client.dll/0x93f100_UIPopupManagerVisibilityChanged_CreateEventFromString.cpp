// src: str "UIPopupManagerVisibilityChanged" (event type client.dll:0x10c9c14; the event registration stub client.dll:0x060b50 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@_N@panorama@@
// UIPopupManagerVisibilityChanged(bool) panel event, CreateEventFromString (client.dll:0x93f100, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIPopupManagerVisibilityChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9c14

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0); // src: client.dll:0x93f000 (out of line)
};

// client.dll:0x93f100 (224 B)
panorama::IUIEvent* UIPopupManagerVisibilityChanged::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<UIPopupManagerVisibilityChanged, bool>(pPanel, pchEvent, ppchEventEnd);
}
