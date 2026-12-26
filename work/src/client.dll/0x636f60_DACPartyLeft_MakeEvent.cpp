// src: str "DACPartyLeft" (event type client.dll:0x10aecb4); RTTI .?AV?$CUIEvent1@_K@panorama@@
// DACPartyLeft(uint64_t) event: the out-of-line event factory (client.dll:0x636f60, 247 B) that the
// event's CreateEventFromString (client.dll:0x637060) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPartyLeft {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10aecb4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0);
};

// client.dll:0x636f60 (247 B)
panorama::IUIEvent* DACPartyLeft::MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0)
{
    return new panorama::CUIEvent1<uint64_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
