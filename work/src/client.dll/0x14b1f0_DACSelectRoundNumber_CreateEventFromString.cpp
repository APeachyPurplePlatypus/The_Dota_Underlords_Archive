// src: str "DACSelectRoundNumber" (event type client.dll:0x10a8bfc; the event registration stub client.dll:0x00db50 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACSelectRoundNumber(int) event, CreateEventFromString (client.dll:0x14b1f0, 472 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSelectRoundNumber {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8bfc

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0) {
        return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x14b1f0 (472 B)
panorama::IUIEvent* DACSelectRoundNumber::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACSelectRoundNumber, int>(pPanel, pchEvent, ppchEventEnd);
}
