// src: str "DelayLoadListLoadVisiblePanels" (event type client.dll:0x104ce28; the event registration stub client.dll:0x06f560 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent3@IHH@panorama@@
// DelayLoadListLoadVisiblePanels(unsigned int, int, int) event: the out-of-line event factory (client.dll:0xb62970, 228 B) that the event's
// CreateEventFromString (client.dll:0xb61f60) and the dispatching code call.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DelayLoadListLoadVisiblePanels {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104ce28

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1, int a2); // src: client.dll:0xb62970 (out of line)
};

// client.dll:0xb62970 (228 B)
panorama::IUIEvent* DelayLoadListLoadVisiblePanels::MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1, int a2)
{
    return new panorama::CUIEvent3<unsigned int, int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
}
