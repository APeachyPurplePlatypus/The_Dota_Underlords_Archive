// src: str "DACToggleGameStatePanel" (event type client.dll:0x10a8d4c; the event registration stub client.dll:0x010110 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACToggleGameStatePanel(bool) event, CreateEventFromString (client.dll:0x139be0, 476 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACToggleGameStatePanel {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d4c

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0) {
        return new panorama::CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x139be0 (476 B)
panorama::IUIEvent* DACToggleGameStatePanel::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACToggleGameStatePanel, bool>(pPanel, pchEvent, ppchEventEnd);
}
