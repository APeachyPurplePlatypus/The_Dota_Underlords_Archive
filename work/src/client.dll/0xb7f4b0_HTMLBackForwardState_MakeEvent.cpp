// src: str "HTMLBackForwardState" (event type client.dll:0x104d0ac; the event registration stub client.dll:0x070490 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@_N_N@panorama@@
// HTMLBackForwardState(bool, bool) event: the out-of-line event factory (client.dll:0xb7f4b0, 212 B) that the event's
// CreateEventFromString (client.dll:0xb7d060) and the dispatching code call.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HTMLBackForwardState {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d0ac

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0, bool a1); // src: client.dll:0xb7f4b0 (out of line)
};

// client.dll:0xb7f4b0 (212 B)
panorama::IUIEvent* HTMLBackForwardState::MakeEvent(panorama::IUIPanelClient* pTarget, bool a0, bool a1)
{
    return new panorama::CUIPanelEvent2<bool, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
