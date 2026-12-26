// src: str "PageManagerSelectedPrimaryTabChanged" (event type client.dll:0x10c9bcc); RTTI .?AV?$CUIPanelEvent1@PEBD@panorama@@
// PageManagerSelectedPrimaryTabChanged(const char*) panel event: the out-of-line event factory (client.dll:0x93cd50, 267 B) that the
// event's CreateEventFromString (client.dll:0x93ce60) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class PageManagerSelectedPrimaryTabChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9bcc

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0);
};

// client.dll:0x93cd50 (267 B)
panorama::IUIEvent* PageManagerSelectedPrimaryTabChanged::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0)
{
    return new panorama::CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
