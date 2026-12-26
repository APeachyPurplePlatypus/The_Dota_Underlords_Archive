// src: str "DACPlaySelectModeChanged" (event type client.dll:0x10a885c); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACPlaySelectModeChanged(int) event: the out-of-line event factory (client.dll:0xc5a60, 245 B) that the
// event's CreateEventFromString (client.dll:0xc5b60) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlaySelectModeChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a885c

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0xc5a60 (245 B)
panorama::IUIEvent* DACPlaySelectModeChanged::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
