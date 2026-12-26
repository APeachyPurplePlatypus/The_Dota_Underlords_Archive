// src: str "DACReturnToDashboard" (event type client.dll:0x10a8f2c; the event registration stub client.dll:0x00f600 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACReturnToDashboard(bool) event, CreateEventFromString (client.dll:0x137710, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACReturnToDashboard {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8f2c

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0); // src: client.dll:0xedae0 (out of line)
};

// client.dll:0x137710 (224 B)
panorama::IUIEvent* DACReturnToDashboard::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACReturnToDashboard, bool>(pPanel, pchEvent, ppchEventEnd);
}
