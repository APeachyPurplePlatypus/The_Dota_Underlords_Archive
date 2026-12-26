// src: str "UIPopupButtonClicked" (event type client.dll:0x10c9cb8); RTTI .?AV?$CUIPanelEvent1@PEBD@panorama@@
// UIPopupButtonClicked(const char*) panel event: the out-of-line event factory (client.dll:0x1d48c0, 267 B) that the
// event's CreateEventFromString (client.dll:0x93ecc0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIPopupButtonClicked {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9cb8

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0);
};

// client.dll:0x1d48c0 (267 B)
panorama::IUIEvent* UIPopupButtonClicked::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0)
{
    return new panorama::CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
