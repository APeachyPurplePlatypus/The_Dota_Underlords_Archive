// src: str "DACPlayMatchTypeChanged" (event type client.dll:0x10a875c; the event registration stub client.dll:0x007360 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent3@HHH@panorama@@
// DACPlayMatchTypeChanged(int, int, int) event: the out-of-line event factory (client.dll:0xc5c40, 265 B) that the event's
// CreateEventFromString (client.dll:0xc5d50) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayMatchTypeChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a875c

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1, int a2); // src: client.dll:0xc5c40 (out of line)
};

// client.dll:0xc5c40 (265 B)
panorama::IUIEvent* DACPlayMatchTypeChanged::MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1, int a2)
{
    return new panorama::CUIEvent3<int, int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
}
