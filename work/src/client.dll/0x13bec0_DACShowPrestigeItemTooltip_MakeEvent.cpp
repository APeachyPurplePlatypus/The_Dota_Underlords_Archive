// src: str "DACShowPrestigeItemTooltip" (event type client.dll:0x10a95bc; the event registration stub client.dll:0x01e010 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@HH@panorama@@
// DACShowPrestigeItemTooltip(int, int) event: the out-of-line event factory (client.dll:0x13bec0, 245 B) that the event's
// CreateEventFromString (client.dll:0x210060) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowPrestigeItemTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a95bc

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1); // src: client.dll:0x13bec0 (out of line)
};

// client.dll:0x13bec0 (245 B)
panorama::IUIEvent* DACShowPrestigeItemTooltip::MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1)
{
    return new panorama::CUIPanelEvent2<int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
