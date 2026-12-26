// src: str "DACShowSynergyTooltip" (event type client.dll:0x10a9570; the event registration stub client.dll:0x01dd00 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent3@HVPlayerSlot_t@@_N@panorama@@
// DACShowSynergyTooltip(int, PlayerSlot_t, bool) event: the out-of-line event factory (client.dll:0x20f560, 268 B) that the event's
// CreateEventFromString (client.dll:0x20f670) and the dispatching code call.
#include "../../include/source2/dac_event_arg_types.h"
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowSynergyTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9570

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, PlayerSlot_t a1, bool a2); // src: client.dll:0x20f560 (out of line)
};

// client.dll:0x20f560 (268 B)
panorama::IUIEvent* DACShowSynergyTooltip::MakeEvent(panorama::IUIPanelClient* pTarget, int a0, PlayerSlot_t a1, bool a2)
{
    return new panorama::CUIPanelEvent3<int, PlayerSlot_t, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
}
