// src: str "DACNotificationActivated" (event type client.dll:0x10a8fd4); RTTI .?AV?$CUIPanelEvent1@I@panorama@@
// DACNotificationActivated(unsigned int) panel event: the out-of-line event factory (client.dll:0x1983b0, 245 B) that the
// event's CreateEventFromString (client.dll:0x1984b0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACNotificationActivated {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8fd4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0);
};

// client.dll:0x1983b0 (245 B)
panorama::IUIEvent* DACNotificationActivated::MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0)
{
    return new panorama::CUIPanelEvent1<unsigned int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
