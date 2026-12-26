// src: str "DACBannerPaintinNotVisible" (event type client.dll:0x10a8a7c; the event registration stub client.dll:0x00b220 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@PEBD@panorama@@
// DACBannerPaintinNotVisible(const char*) event, CreateEventFromString (client.dll:0x114950, 240 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACBannerPaintinNotVisible {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8a7c

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0); // src: client.dll:0x114840 (out of line)
};

// client.dll:0x114950 (240 B)
panorama::IUIEvent* DACBannerPaintinNotVisible::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACBannerPaintinNotVisible, const char*>(pPanel, pchEvent, ppchEventEnd);
}
