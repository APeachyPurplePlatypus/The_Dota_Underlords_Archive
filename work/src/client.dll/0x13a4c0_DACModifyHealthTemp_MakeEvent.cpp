// src: str "DACModifyHealthTemp" (event type client.dll:0x10a8d18); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACModifyHealthTemp(int) event: the out-of-line event factory (client.dll:0x13a4c0, 245 B) that the
// event's CreateEventFromString (client.dll:0x13a5c0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACModifyHealthTemp {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d18

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0x13a4c0 (245 B)
panorama::IUIEvent* DACModifyHealthTemp::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
