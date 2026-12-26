// src: str "DACSetFreezeHealthValue" (event type client.dll:0x10a8d64; the event registration stub client.dll:0x010390 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACSetFreezeHealthValue(bool) event, CreateEventFromString (client.dll:0x131830, 476 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSetFreezeHealthValue {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d64

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0) {
        return new panorama::CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x131830 (476 B)
panorama::IUIEvent* DACSetFreezeHealthValue::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACSetFreezeHealthValue, bool>(pPanel, pchEvent, ppchEventEnd);
}
