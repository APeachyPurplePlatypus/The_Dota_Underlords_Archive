// src: str "DACHoverSellUnitButton" (event type client.dll:0x10a9424; the event registration stub client.dll:0x01b690 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACHoverSellUnitButton(bool) event, CreateEventFromString (client.dll:0x1fb4c0, 476 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACHoverSellUnitButton {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9424

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0) {
        return new panorama::CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x1fb4c0 (476 B)
panorama::IUIEvent* DACHoverSellUnitButton::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACHoverSellUnitButton, bool>(pPanel, pchEvent, ppchEventEnd);
}
