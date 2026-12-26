// src: str "DACOnSelectLevelUpOffer" (event type client.dll:0x10a9078; the event registration stub client.dll:0x0167c0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACOnSelectLevelUpOffer(int) event, CreateEventFromString (client.dll:0x1b0dd0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACOnSelectLevelUpOffer {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9078

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x1b0cd0 (out of line)
};

// client.dll:0x1b0dd0 (224 B)
panorama::IUIEvent* DACOnSelectLevelUpOffer::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACOnSelectLevelUpOffer, int>(pPanel, pchEvent, ppchEventEnd);
}
