// src: str "UIShowCustomLayoutParametersTooltip" (event type client.dll:0x10c9ca8; the event registration stub client.dll:0x061670 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent3@PEBDPEBDPEBD@panorama@@
// UIShowCustomLayoutParametersTooltip(const char*, const char*, const char*) event: the out-of-line event factory (client.dll:0x229260, 284 B) that the event's
// CreateEventFromString (client.dll:0x9462b0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIShowCustomLayoutParametersTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10c9ca8

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1, const char* a2); // src: client.dll:0x229260 (out of line)
};

// client.dll:0x229260 (284 B)
panorama::IUIEvent* UIShowCustomLayoutParametersTooltip::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1, const char* a2)
{
    return new panorama::CUIPanelEvent3<const char*, const char*, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
}
