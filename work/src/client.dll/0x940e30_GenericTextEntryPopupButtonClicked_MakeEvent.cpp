// src: str "GenericTextEntryPopupButtonClicked" (event type client.dll:0x10c9bf4; the event registration stub client.dll:0x0607d0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@HPEBD@panorama@@
// GenericTextEntryPopupButtonClicked(int, const char*) event: the out-of-line event factory (client.dll:0x940e30, 266 B) that the event's
// CreateEventFromString (client.dll:0x940f40) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class GenericTextEntryPopupButtonClicked {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9bf4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, const char* a1); // src: client.dll:0x940e30 (out of line)
};

// client.dll:0x940e30 (266 B)
panorama::IUIEvent* GenericTextEntryPopupButtonClicked::MakeEvent(panorama::IUIPanelClient* pTarget, int a0, const char* a1)
{
    return new panorama::CUIPanelEvent2<int, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
