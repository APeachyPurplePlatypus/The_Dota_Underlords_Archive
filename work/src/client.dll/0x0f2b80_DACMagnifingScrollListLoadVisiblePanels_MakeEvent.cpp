// src: str "DACMagnifingScrollListLoadVisiblePanels" (event type client.dll:0x10a8870; the event registration stub client.dll:0x0097f0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent3@IHH@panorama@@
// DACMagnifingScrollListLoadVisiblePanels(unsigned int, int, int) event: the out-of-line event factory (client.dll:0xf2b80, 265 B) that the event's
// CreateEventFromString (client.dll:0xf2c90) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACMagnifingScrollListLoadVisiblePanels {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8870

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1, int a2); // src: client.dll:0xf2b80 (out of line)
};

// client.dll:0xf2b80 (265 B)
panorama::IUIEvent* DACMagnifingScrollListLoadVisiblePanels::MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1, int a2)
{
    return new panorama::CUIEvent3<unsigned int, int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
}
