// src: str "DACEnableCustomResolution" (event type client.dll:0x10a9490; the event registration stub client.dll:0x01bed0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACEnableCustomResolution(int) event, CreateEventFromString (client.dll:0x204690, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACEnableCustomResolution {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9490

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x204590 (out of line)
};

// client.dll:0x204690 (224 B)
panorama::IUIEvent* DACEnableCustomResolution::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACEnableCustomResolution, int>(pPanel, pchEvent, ppchEventEnd);
}
