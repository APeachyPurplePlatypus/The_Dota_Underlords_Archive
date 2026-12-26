// src: str "DOTAViewSteamProfile" (event type client.dll:0x10ae190; the event registration stub client.dll:0x02db50 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_K@panorama@@
// DOTAViewSteamProfile(uint64_t) event, CreateEventFromString (client.dll:0x315250, 476 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DOTAViewSteamProfile {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10ae190

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0) {
        return new panorama::CUIEvent1<uint64_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x315250 (476 B)
panorama::IUIEvent* DOTAViewSteamProfile::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DOTAViewSteamProfile, uint64_t>(pPanel, pchEvent, ppchEventEnd);
}
