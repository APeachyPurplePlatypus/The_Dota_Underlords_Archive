// src: str "DACFriendStatusChanged" (event type client.dll:0x10b2320; the event registration stub client.dll:0x038fe0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@_KH@panorama@@
// DACFriendStatusChanged(uint64_t, int) event, CreateEventFromString (client.dll:0x6d55a0, 488 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACFriendStatusChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10b2320

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0, int a1) {
        return new panorama::CUIEvent2<uint64_t, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (client.dll:0x6d55a0, 488 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreateEvent2FromString<DACFriendStatusChanged, uint64_t, int>(panorama::IUIPanel*, const char*, const char**);
