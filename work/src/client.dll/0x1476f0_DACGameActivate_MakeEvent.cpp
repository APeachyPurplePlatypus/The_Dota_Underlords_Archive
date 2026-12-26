// src: str "DACGameActivate" (event type client.dll:0x10a8fa4); RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACGameActivate(bool) event: the out-of-line event factory (client.dll:0x1476f0, 247 B) that the
// event's CreateEventFromString (client.dll:0x1477f0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACGameActivate {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8fa4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0);
};

// client.dll:0x1476f0 (247 B)
panorama::IUIEvent* DACGameActivate::MakeEvent(panorama::IUIPanelClient* pTarget, bool a0)
{
    return new panorama::CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
