// src: str "UIPopupManagerVisibilityChanged" (event type client.dll:0x10c9c14); RTTI .?AV?$CUIPanelEvent1@_N@panorama@@
// UIPopupManagerVisibilityChanged(bool) panel event: the out-of-line event factory (client.dll:0x93f000, 247 B) that the
// event's CreateEventFromString (client.dll:0x93f100) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIPopupManagerVisibilityChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9c14

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0);
};

// client.dll:0x93f000 (247 B)
panorama::IUIEvent* UIPopupManagerVisibilityChanged::MakeEvent(panorama::IUIPanelClient* pTarget, bool a0)
{
    return new panorama::CUIPanelEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
