// src: str "DOTAAddSteamFriend" (event type client.dll:0x10ae194; the event registration stub client.dll:0x02dbb0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_K@panorama@@
// DOTAAddSteamFriend(uint64_t) event, CreateEventFromString (client.dll:0x315430, 476 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DOTAAddSteamFriend {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10ae194

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0) {
        return new panorama::CUIEvent1<uint64_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x315430 (476 B)
panorama::IUIEvent* DOTAAddSteamFriend::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DOTAAddSteamFriend, uint64_t>(pPanel, pchEvent, ppchEventEnd);
}
