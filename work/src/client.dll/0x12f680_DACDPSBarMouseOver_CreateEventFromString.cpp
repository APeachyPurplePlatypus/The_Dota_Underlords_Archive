// src: str "DACDPSBarMouseOver" (event type client.dll:0x10a8b24; the event registration stub client.dll:0x00c190 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACDPSBarMouseOver(int) event, CreateEventFromString (client.dll:0x12f680, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACDPSBarMouseOver {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8b24

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x12f580 (out of line)
};

// client.dll:0x12f680 (224 B)
panorama::IUIEvent* DACDPSBarMouseOver::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACDPSBarMouseOver, int>(pPanel, pchEvent, ppchEventEnd);
}
