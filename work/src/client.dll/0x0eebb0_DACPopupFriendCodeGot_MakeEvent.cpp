// src: str "DACPopupFriendCodeGot" (event type client.dll:0x10a90b4; the event registration stub client.dll:0x016e70 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent3@_KII@panorama@@
// DACPopupFriendCodeGot(uint64_t, unsigned int, unsigned int) event: the out-of-line event factory (client.dll:0xeebb0, 265 B) that the event's
// CreateEventFromString (client.dll:0x19ed60) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPopupFriendCodeGot {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a90b4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0, unsigned int a1, unsigned int a2); // src: client.dll:0xeebb0 (out of line)
};

// client.dll:0xeebb0 (265 B)
panorama::IUIEvent* DACPopupFriendCodeGot::MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0, unsigned int a1, unsigned int a2)
{
    return new panorama::CUIEvent3<uint64_t, unsigned int, unsigned int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
}
