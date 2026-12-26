// src: str "DACShowShopTips" (event type client.dll:0x10a95d4); RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACShowShopTips(bool) event: the out-of-line event factory (client.dll:0x148ac0, 247 B) that the
// event's CreateEventFromString (client.dll:0x20e910) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowShopTips {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a95d4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0);
};

// client.dll:0x148ac0 (247 B)
panorama::IUIEvent* DACShowShopTips::MakeEvent(panorama::IUIPanelClient* pTarget, bool a0)
{
    return new panorama::CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
