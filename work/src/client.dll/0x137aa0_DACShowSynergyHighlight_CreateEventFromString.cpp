// src: str "DACShowSynergyHighlight" (event type client.dll:0x10a8d10; the event registration stub client.dll:0x00f9d0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACShowSynergyHighlight(int) event, CreateEventFromString (client.dll:0x137aa0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowSynergyHighlight {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d10

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x1379a0 (out of line)
};

// client.dll:0x137aa0 (224 B)
panorama::IUIEvent* DACShowSynergyHighlight::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACShowSynergyHighlight, int>(pPanel, pchEvent, ppchEventEnd);
}
