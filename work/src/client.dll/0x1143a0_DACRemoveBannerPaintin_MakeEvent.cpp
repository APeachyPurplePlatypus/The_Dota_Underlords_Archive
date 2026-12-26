// src: str "DACRemoveBannerPaintin" (event type client.dll:0x10a8a74); RTTI .?AV?$CUIEvent1@PEBD@panorama@@
// DACRemoveBannerPaintin(const char*) event: the out-of-line event factory (client.dll:0x1143a0, 267 B) that the
// event's CreateEventFromString (client.dll:0x1144b0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACRemoveBannerPaintin {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8a74

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0);
};

// client.dll:0x1143a0 (267 B)
panorama::IUIEvent* DACRemoveBannerPaintin::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0)
{
    return new panorama::CUIEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
