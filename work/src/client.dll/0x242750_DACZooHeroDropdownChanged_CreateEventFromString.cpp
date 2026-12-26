// src: str "DACZooHeroDropdownChanged" (event type client.dll:0x10a96b4; the event registration stub client.dll:0x020560 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACZooHeroDropdownChanged(int) event, CreateEventFromString (client.dll:0x242750, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACZooHeroDropdownChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a96b4

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x242650 (out of line)
};

// client.dll:0x242750 (224 B)
panorama::IUIEvent* DACZooHeroDropdownChanged::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACZooHeroDropdownChanged, int>(pPanel, pchEvent, ppchEventEnd);
}
