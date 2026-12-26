// src: str "DACPartyCreateWithInvite" (event type client.dll:0x10a8f58); RTTI .?AV?$CUIEvent1@I@panorama@@
// DACPartyCreateWithInvite(unsigned int) event: the out-of-line event factory (client.dll:0xefb30, 245 B) that the
// event's CreateEventFromString (client.dll:0x1470e0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPartyCreateWithInvite {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8f58

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0);
};

// client.dll:0xefb30 (245 B)
panorama::IUIEvent* DACPartyCreateWithInvite::MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0)
{
    return new panorama::CUIEvent1<unsigned int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
