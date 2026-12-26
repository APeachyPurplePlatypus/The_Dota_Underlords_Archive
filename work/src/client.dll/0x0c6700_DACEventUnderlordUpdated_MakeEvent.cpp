// src: str "DACEventUnderlordUpdated" (event type client.dll:0x10a8afc; the event registration stub client.dll:0x00a930 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@VUnderlordID_t@@V1@@panorama@@
// DACEventUnderlordUpdated(UnderlordID_t, UnderlordID_t) event: the out-of-line event factory (client.dll:0xc6700, 250 B) that the event's
// CreateEventFromString (client.dll:0xf6120) and the dispatching code call.
#include "../../include/source2/dac_event_arg_types.h"
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACEventUnderlordUpdated {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8afc

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, UnderlordID_t a0, UnderlordID_t a1); // src: client.dll:0xc6700 (out of line)
};

// client.dll:0xc6700 (250 B)
panorama::IUIEvent* DACEventUnderlordUpdated::MakeEvent(panorama::IUIPanelClient* pTarget, UnderlordID_t a0, UnderlordID_t a1)
{
    return new panorama::CUIEvent2<UnderlordID_t, UnderlordID_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
