// src: str "DACMovePuzzleShopCarousel" (event type client.dll:0x10a9314); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACMovePuzzleShopCarousel(int) event: the out-of-line event factory (client.dll:0x1dc0d0, 245 B) that the
// event's CreateEventFromString (client.dll:0x1dc1d0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACMovePuzzleShopCarousel {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9314

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0x1dc0d0 (245 B)
panorama::IUIEvent* DACMovePuzzleShopCarousel::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
