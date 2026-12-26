// src: str "DACPlayerReceivedUnitFromDuosPartner" (event type client.dll:0x10a8c7c; the event registration stub client.dll:0x00e8d0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@IH@panorama@@
// DACPlayerReceivedUnitFromDuosPartner(unsigned int, int) event: the out-of-line event factory (client.dll:0x133b70, 245 B) that the event's
// CreateEventFromString (client.dll:0x133c70) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayerReceivedUnitFromDuosPartner {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8c7c

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1); // src: client.dll:0x133b70 (out of line)
};

// client.dll:0x133b70 (245 B)
panorama::IUIEvent* DACPlayerReceivedUnitFromDuosPartner::MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1)
{
    return new panorama::CUIEvent2<unsigned int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
