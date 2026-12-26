// src: str "HMTLLinkAtPosition" (event type client.dll:0x104d09c; the event registration stub client.dll:0x0703d0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@PEBD_N@panorama@@
// HMTLLinkAtPosition(const char*, bool) event: the out-of-line event factory (client.dll:0xb7f3c0, 232 B) that the event's
// CreateEventFromString (client.dll:0xb7cf40) and the dispatching code call.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HMTLLinkAtPosition {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d09c

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, bool a1); // src: client.dll:0xb7f3c0 (out of line)
};

// client.dll:0xb7f3c0 (232 B)
panorama::IUIEvent* HMTLLinkAtPosition::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, bool a1)
{
    return new panorama::CUIPanelEvent2<const char*, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
