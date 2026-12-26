// src: str "DACPlayerAcquiredItem" (event type client.dll:0x10a8c90; the event registration stub client.dll:0x00eb80 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent3@IVPlayerSlot_t@@I@panorama@@
// DACPlayerAcquiredItem(unsigned int, PlayerSlot_t, unsigned int) event: the out-of-line event factory (client.dll:0x134780, 266 B) that the event's
// CreateEventFromString (client.dll:0x134890) and the dispatching code call.
#include "../../include/source2/dac_event_arg_types.h"
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayerAcquiredItem {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8c90

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, PlayerSlot_t a1, unsigned int a2); // src: client.dll:0x134780 (out of line)
};

// client.dll:0x134780 (266 B)
panorama::IUIEvent* DACPlayerAcquiredItem::MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, PlayerSlot_t a1, unsigned int a2)
{
    return new panorama::CUIEvent3<unsigned int, PlayerSlot_t, unsigned int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
}
