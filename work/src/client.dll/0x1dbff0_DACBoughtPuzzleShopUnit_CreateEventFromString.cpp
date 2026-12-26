// src: str "DACBoughtPuzzleShopUnit" (event type client.dll:0x10a9310; the event registration stub client.dll:0x019f80 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACBoughtPuzzleShopUnit(int) event, CreateEventFromString (client.dll:0x1dbff0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACBoughtPuzzleShopUnit {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9310

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x1dbef0 (out of line)
};

// client.dll:0x1dbff0 (224 B)
panorama::IUIEvent* DACBoughtPuzzleShopUnit::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACBoughtPuzzleShopUnit, int>(pPanel, pchEvent, ppchEventEnd);
}
