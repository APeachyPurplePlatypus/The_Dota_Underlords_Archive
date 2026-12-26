// src: str "DACShowPartyCode" (event type client.dll:0x10a90d0); RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACShowPartyCode(bool) event: the out-of-line event factory (client.dll:0xf4d80, 247 B) that the
// event's CreateEventFromString (client.dll:0x1a49c0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowPartyCode {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a90d0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0);
};

// client.dll:0xf4d80 (247 B)
panorama::IUIEvent* DACShowPartyCode::MakeEvent(panorama::IUIPanelClient* pTarget, bool a0)
{
    return new panorama::CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
