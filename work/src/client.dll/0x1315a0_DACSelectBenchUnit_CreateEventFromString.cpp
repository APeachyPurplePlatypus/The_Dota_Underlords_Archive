// src: str "DACSelectBenchUnit" (event type client.dll:0x10a8bd4; the event registration stub client.dll:0x00d550 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACSelectBenchUnit(int) event, CreateEventFromString (client.dll:0x1315a0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSelectBenchUnit {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8bd4

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x1314a0 (out of line)
};

// client.dll:0x1315a0 (224 B)
panorama::IUIEvent* DACSelectBenchUnit::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACSelectBenchUnit, int>(pPanel, pchEvent, ppchEventEnd);
}
