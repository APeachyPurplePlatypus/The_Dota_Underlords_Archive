// src: str "DACDebugModifyHostTimescale" (event type client.dll:0x10a8c28; the event registration stub client.dll:0x00e020 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@M@panorama@@
// DACDebugModifyHostTimescale(float) event, CreateEventFromString (client.dll:0x14c330, 480 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACDebugModifyHostTimescale {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8c28

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, float a0) {
        return new panorama::CUIEvent1<float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x14c330 (480 B)
panorama::IUIEvent* DACDebugModifyHostTimescale::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACDebugModifyHostTimescale, float>(pPanel, pchEvent, ppchEventEnd);
}
