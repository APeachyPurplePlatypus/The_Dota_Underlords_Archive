// src: str "HTMLFinishRequest" (event type client.dll:0x104d088; the event registration stub client.dll:0x0705c0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@PEBDPEBD@panorama@@
// HTMLFinishRequest(const char*, const char*) event: the out-of-line event factory (client.dll:0xb7f670, 259 B) that the event's
// CreateEventFromString (client.dll:0xb7d4b0) and the dispatching code call.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HTMLFinishRequest {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d088

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1); // src: client.dll:0xb7f670 (out of line)
};

// client.dll:0xb7f670 (259 B)
panorama::IUIEvent* HTMLFinishRequest::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1)
{
    return new panorama::CUIPanelEvent2<const char*, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
