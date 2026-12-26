// src: str "DACTalentSelectorSelectTab" (event type client.dll:0x10a954c; the event registration stub client.dll:0x01d9a0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACTalentSelectorSelectTab(int) event, CreateEventFromString (client.dll:0x21dc50, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACTalentSelectorSelectTab {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a954c

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x21db50 (out of line)
};

// client.dll:0x21dc50 (224 B)
panorama::IUIEvent* DACTalentSelectorSelectTab::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACTalentSelectorSelectTab, int>(pPanel, pchEvent, ppchEventEnd);
}
