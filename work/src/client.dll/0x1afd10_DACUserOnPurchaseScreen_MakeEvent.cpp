// src: str "DACUserOnPurchaseScreen" (event type client.dll:0x10a90d4); RTTI .?AV?$CUIEvent1@_N@panorama@@
// DACUserOnPurchaseScreen(bool) event: the out-of-line event factory (client.dll:0x1afd10, 247 B) that the
// event's CreateEventFromString (client.dll:0x1afe10) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACUserOnPurchaseScreen {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a90d4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0);
};

// client.dll:0x1afd10 (247 B)
panorama::IUIEvent* DACUserOnPurchaseScreen::MakeEvent(panorama::IUIPanelClient* pTarget, bool a0)
{
    return new panorama::CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
