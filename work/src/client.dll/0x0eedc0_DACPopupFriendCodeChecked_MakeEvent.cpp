// src: str "DACPopupFriendCodeChecked" (event type client.dll:0x10a90bc; the event registration stub client.dll:0x016f40 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@_KI@panorama@@
// DACPopupFriendCodeChecked(uint64_t, unsigned int) event: the out-of-line event factory (client.dll:0xeedc0, 247 B) that the event's
// CreateEventFromString (client.dll:0x19ef80) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPopupFriendCodeChecked {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a90bc

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0, unsigned int a1); // src: client.dll:0xeedc0 (out of line)
};

// client.dll:0xeedc0 (247 B)
panorama::IUIEvent* DACPopupFriendCodeChecked::MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0, unsigned int a1)
{
    return new panorama::CUIEvent2<uint64_t, unsigned int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
}
