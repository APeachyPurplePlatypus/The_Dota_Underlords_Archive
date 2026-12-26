// src: str "DACSetPlayerMuteStatus" (event type client.dll:0x10a8d70; the event registration stub client.dll:0x0104d0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@VPlayerSlot_t@@_N@panorama@@
// DACSetPlayerMuteStatus(PlayerSlot_t, bool) event: the out-of-line event factory (client.dll:0x13aa00, 248 B) that the event's
// CreateEventFromString (client.dll:0x13ab00) and the dispatching code call.
#include "../../include/source2/dac_event_arg_types.h"
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSetPlayerMuteStatus {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d70

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, PlayerSlot_t a0, bool a1); // src: client.dll:0x13aa00 (out of line)
};

// client.dll:0x13aa00 (248 B)
panorama::IUIEvent* DACSetPlayerMuteStatus::MakeEvent(panorama::IUIPanelClient* pTarget, PlayerSlot_t a0, bool a1)
{
    return new panorama::CUIEvent2<PlayerSlot_t, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
