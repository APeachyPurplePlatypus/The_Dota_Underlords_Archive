// src: str "DACRankPopupTriggerParticle" (event type client.dll:0x10a91e8); RTTI .?AV?$CUIEvent1@PEBD@panorama@@
// DACRankPopupTriggerParticle(const char*) event: the out-of-line event factory (client.dll:0x1cd0c0, 267 B) that the
// event's CreateEventFromString (client.dll:0x1cd1d0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACRankPopupTriggerParticle {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a91e8

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0);
};

// client.dll:0x1cd0c0 (267 B)
panorama::IUIEvent* DACRankPopupTriggerParticle::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0)
{
    return new panorama::CUIEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
