// src: str "DACSpectatePlayerDigitalNavigateMove" (event type client.dll:0x10a8d00; the event registration stub client.dll:0x00f810 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACSpectatePlayerDigitalNavigateMove(int) event, CreateEventFromString (client.dll:0x139ed0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSpectatePlayerDigitalNavigateMove {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d00

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x139dd0 (out of line)
};

// client.dll:0x139ed0 (224 B)
panorama::IUIEvent* DACSpectatePlayerDigitalNavigateMove::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACSpectatePlayerDigitalNavigateMove, int>(pPanel, pchEvent, ppchEventEnd);
}
