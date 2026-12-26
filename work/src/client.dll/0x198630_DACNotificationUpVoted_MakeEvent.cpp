// src: str "DACNotificationUpVoted" (event type client.dll:0x10a8fc0); RTTI .?AV?$CUIEvent1@I@panorama@@
// DACNotificationUpVoted(unsigned int) event: the out-of-line event factory (client.dll:0x198630, 245 B) that the
// event's CreateEventFromString (client.dll:0x198730) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACNotificationUpVoted {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8fc0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0);
};

// client.dll:0x198630 (245 B)
panorama::IUIEvent* DACNotificationUpVoted::MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0)
{
    return new panorama::CUIEvent1<unsigned int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
