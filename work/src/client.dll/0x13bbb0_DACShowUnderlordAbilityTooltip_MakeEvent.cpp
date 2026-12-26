// src: str "DACShowUnderlordAbilityTooltip" (event type client.dll:0x10a95ac; the event registration stub client.dll:0x01dde0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@PEBDVPlayerSlot_t@@@panorama@@
// DACShowUnderlordAbilityTooltip(const char*, PlayerSlot_t) event: the out-of-line event factory (client.dll:0x13bbb0, 272 B) that the event's
// CreateEventFromString (client.dll:0x20f9c0) and the dispatching code call.
#include "../../include/source2/dac_event_arg_types.h"
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowUnderlordAbilityTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a95ac

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, PlayerSlot_t a1); // src: client.dll:0x13bbb0 (out of line)
};

// client.dll:0x13bbb0 (272 B)
panorama::IUIEvent* DACShowUnderlordAbilityTooltip::MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, PlayerSlot_t a1)
{
    return new panorama::CUIPanelEvent2<const char*, PlayerSlot_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
