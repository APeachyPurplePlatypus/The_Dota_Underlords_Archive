// src: str "DACCarouselMoveRight" (event type client.dll:0x10a8548); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACCarouselMoveRight(int) event: the out-of-line event factory (client.dll:0x92470, 245 B) that the
// event's CreateEventFromString (client.dll:0x92570) and the dispatching code call.
#include "include/dac_carousel_events.h"

// client.dll:0x92470 (245 B)
panorama::IUIEvent* DACCarouselMoveRight::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
