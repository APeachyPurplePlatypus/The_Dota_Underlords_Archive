// src: str "DACPartyKickAccountID" (event type client.dll:0x10a8f48); RTTI .?AV?$CUIEvent1@I@panorama@@
// DACPartyKickAccountID(unsigned int) event: the out-of-line event factory (client.dll:0xef730, 245 B) that the
// event's CreateEventFromString (client.dll:0x1467a0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPartyKickAccountID {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8f48

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0);
};

// client.dll:0xef730 (245 B)
panorama::IUIEvent* DACPartyKickAccountID::MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0)
{
    return new panorama::CUIEvent1<unsigned int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
