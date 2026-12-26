// src: str "DACShowHeroTooltip" (event type client.dll:0x10a95c0); RTTI .?AV?$CUIPanelEvent1@H@panorama@@
// DACShowHeroTooltip(int) panel event: the out-of-line event factory (client.dll:0x13bfc0, 245 B) that the
// event's CreateEventFromString (client.dll:0x210a10) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowHeroTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a95c0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0x13bfc0 (245 B)
panorama::IUIEvent* DACShowHeroTooltip::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIPanelEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
