// src: str "DACPlayDuosSetMatchType" (event type client.dll:0x10a8788; the event registration stub client.dll:0x007820 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACPlayDuosSetMatchType(int) event, CreateEventFromString (client.dll:0xd0f70, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayDuosSetMatchType {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8788

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0xd0e70 (out of line)
};

// client.dll:0xd0f70 (224 B)
panorama::IUIEvent* DACPlayDuosSetMatchType::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACPlayDuosSetMatchType, int>(pPanel, pchEvent, ppchEventEnd);
}
