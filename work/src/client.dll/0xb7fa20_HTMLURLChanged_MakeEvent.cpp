// src: str "HTMLURLChanged" (event type client.dll:0x104d080; the event registration stub client.dll:0x070da0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@PEBDPEBD@panorama@@
// HTMLURLChanged(const char*, const char*) event: the out-of-line event factory (client.dll:0xb7fa20, 259 B) that the event's
// CreateEventFromString (client.dll:0xb7e800) and the dispatching code call.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HTMLURLChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d080

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1); // src: client.dll:0xb7fa20 (out of line)
};

// client.dll:0xb7fa20 (259 B)
panorama::IUIEvent* HTMLURLChanged::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1)
{
    return new panorama::CUIPanelEvent2<const char*, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
