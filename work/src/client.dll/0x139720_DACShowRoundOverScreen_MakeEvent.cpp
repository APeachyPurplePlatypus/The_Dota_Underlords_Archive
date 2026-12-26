// src: str "DACShowRoundOverScreen" (event type client.dll:0x10a8ba8; the event registration stub client.dll:0x00cfa0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@HVPlayerSlot_t@@@panorama@@
// DACShowRoundOverScreen(int, PlayerSlot_t) event: the out-of-line event factory (client.dll:0x139720, 246 B) that the event's
// CreateEventFromString (client.dll:0x139820) and the dispatching code call.
#include "../../include/source2/dac_event_arg_types.h"
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowRoundOverScreen {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8ba8

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, PlayerSlot_t a1); // src: client.dll:0x139720 (out of line)
};

// client.dll:0x139720 (246 B)
panorama::IUIEvent* DACShowRoundOverScreen::MakeEvent(panorama::IUIPanelClient* pTarget, int a0, PlayerSlot_t a1)
{
    return new panorama::CUIEvent2<int, PlayerSlot_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
