// src: str "DACUserOnPurchaseScreen" (event type client.dll:0x10a90d4; the event registration stub client.dll:0x016830 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACUserOnPurchaseScreen(bool) event, CreateEventFromString (client.dll:0x1afe10, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACUserOnPurchaseScreen {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a90d4

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0); // src: client.dll:0x1afd10 (out of line)
};

// client.dll:0x1afe10 (224 B)
panorama::IUIEvent* DACUserOnPurchaseScreen::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACUserOnPurchaseScreen, bool>(pPanel, pchEvent, ppchEventEnd);
}
