// src: str "DACSendBoardSpray" (event type client.dll:0x10a8bb0; the event registration stub client.dll:0x00d0c0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent3@IMM@panorama@@
// DACSendBoardSpray(unsigned int, float, float) event: the out-of-line event factory (client.dll:0x130eb0, 265 B) that the event's
// CreateEventFromString (client.dll:0x130fc0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSendBoardSpray {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8bb0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, float a1, float a2); // src: client.dll:0x130eb0 (out of line)
};

// client.dll:0x130eb0 (265 B)
panorama::IUIEvent* DACSendBoardSpray::MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, float a1, float a2)
{
    return new panorama::CUIEvent3<unsigned int, float, float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
}
