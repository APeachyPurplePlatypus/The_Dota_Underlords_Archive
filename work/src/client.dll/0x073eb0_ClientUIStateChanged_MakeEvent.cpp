// src: str "ClientUIStateChanged" (event type client.dll:0x10a8230; the event registration stub client.dll:0x001820 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@HH@panorama@@
// ClientUIStateChanged(int, int) event: the out-of-line event factory (client.dll:0x73eb0, 245 B) that the event's
// CreateEventFromString (client.dll:0x73fb0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class ClientUIStateChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8230

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1); // src: client.dll:0x73eb0 (out of line)
};

// client.dll:0x73eb0 (245 B)
panorama::IUIEvent* ClientUIStateChanged::MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1)
{
    return new panorama::CUIEvent2<int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
