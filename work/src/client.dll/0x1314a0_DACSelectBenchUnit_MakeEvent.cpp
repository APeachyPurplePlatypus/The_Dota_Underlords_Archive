// src: str "DACSelectBenchUnit" (event type client.dll:0x10a8bd4); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACSelectBenchUnit(int) event: the out-of-line event factory (client.dll:0x1314a0, 245 B) that the
// event's CreateEventFromString (client.dll:0x1315a0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSelectBenchUnit {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8bd4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0x1314a0 (245 B)
panorama::IUIEvent* DACSelectBenchUnit::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
