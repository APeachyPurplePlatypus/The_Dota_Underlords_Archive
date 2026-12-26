// src: str "DACTalentBrowserChangeRound" (event type client.dll:0x10a953c; the event registration stub client.dll:0x01d820 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACTalentBrowserChangeRound(int) event, CreateEventFromString (client.dll:0x21c690, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACTalentBrowserChangeRound {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a953c

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x21c590 (out of line)
};

// client.dll:0x21c690 (224 B)
panorama::IUIEvent* DACTalentBrowserChangeRound::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACTalentBrowserChangeRound, int>(pPanel, pchEvent, ppchEventEnd);
}
