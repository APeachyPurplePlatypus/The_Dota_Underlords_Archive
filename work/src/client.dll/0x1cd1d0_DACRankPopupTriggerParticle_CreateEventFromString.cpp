// src: str "DACRankPopupTriggerParticle" (event type client.dll:0x10a91e8; the event registration stub client.dll:0x018ab0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@PEBD@panorama@@
// DACRankPopupTriggerParticle(const char*) event, CreateEventFromString (client.dll:0x1cd1d0, 240 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACRankPopupTriggerParticle {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a91e8

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0); // src: client.dll:0x1cd0c0 (out of line)
};

// client.dll:0x1cd1d0 (240 B)
panorama::IUIEvent* DACRankPopupTriggerParticle::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACRankPopupTriggerParticle, const char*>(pPanel, pchEvent, ppchEventEnd);
}
