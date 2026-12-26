// src: str "DACStartDraggingUnit" (event type client.dll:0x10a8bec); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACStartDraggingUnit(int) event: the out-of-line event factory (client.dll:0x1330b0, 245 B) that the
// event's CreateEventFromString (client.dll:0x1331b0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACStartDraggingUnit {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8bec

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0x1330b0 (245 B)
panorama::IUIEvent* DACStartDraggingUnit::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
