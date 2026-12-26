// src: str "DACBannerPaintinAnimDone" (event type client.dll:0x10a8a78); RTTI .?AV?$CUIEvent1@PEBD@panorama@@
// DACBannerPaintinAnimDone(const char*) event: the out-of-line event factory (client.dll:0x114640, 267 B) that the
// event's CreateEventFromString (client.dll:0x114750) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACBannerPaintinAnimDone {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8a78

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0);
};

// client.dll:0x114640 (267 B)
panorama::IUIEvent* DACBannerPaintinAnimDone::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0)
{
    return new panorama::CUIEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
