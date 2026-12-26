// src: str "DACReturnToDashboard" (event type client.dll:0x10a8f2c); RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACReturnToDashboard(bool) event: the out-of-line event factory (client.dll:0xedae0, 247 B) that the
// event's CreateEventFromString (client.dll:0x137710) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACReturnToDashboard {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8f2c

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0);
};

// client.dll:0xedae0 (247 B)
panorama::IUIEvent* DACReturnToDashboard::MakeEvent(panorama::IUIPanelClient* pTarget, bool a0)
{
    return new panorama::CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
