// src: str "DACPartyInviteFriendAccountID" (event type client.dll:0x10a8f38; the event registration stub client.dll:0x0131e0 passes 0x146550, a jump to this parser, to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@I_N@panorama@@
// DACPartyInviteFriendAccountID(uint32_t, bool) event, CreateEventFromString (client.dll:0x18c9b0, 488 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPartyInviteFriendAccountID {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8f38

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint32_t a0, bool a1) {
        return new panorama::CUIEvent2<uint32_t, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (client.dll:0x18c9b0, 488 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreateEvent2FromString<DACPartyInviteFriendAccountID, uint32_t, bool>(panorama::IUIPanel*, const char*, const char**);
