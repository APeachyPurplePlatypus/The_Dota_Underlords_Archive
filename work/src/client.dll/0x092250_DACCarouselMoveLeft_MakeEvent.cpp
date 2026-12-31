// src: str "DACCarouselMoveLeft" (event type client.dll:0x10a8544); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACCarouselMoveLeft(int) event: the out-of-line event factory (client.dll:0x92250, 245 B) that the
// event's CreateEventFromString (client.dll:0x92350) and the dispatching code call.
#include "include/dac_carousel_events.h"

// client.dll:0x92250 (245 B)
panorama::IUIEvent* DACCarouselMoveLeft::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
