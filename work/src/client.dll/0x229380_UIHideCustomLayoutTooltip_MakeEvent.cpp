// src: str "UIHideCustomLayoutTooltip" (event type client.dll:0x10c9cac); RTTI .?AV?$CUIPanelEvent1@PEBD@panorama@@
// UIHideCustomLayoutTooltip(const char*) panel event: the out-of-line event factory (client.dll:0x229380, 267 B) that the
// event's CreateEventFromString (client.dll:0x946400) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIHideCustomLayoutTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9cac

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0);
};

// client.dll:0x229380 (267 B)
panorama::IUIEvent* UIHideCustomLayoutTooltip::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0)
{
    return new panorama::CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
