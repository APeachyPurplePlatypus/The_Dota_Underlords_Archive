// src: str "DACShowHeroTooltip" (event type client.dll:0x10a95c0; the event registration stub client.dll:0x01e2b0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@H@panorama@@
// DACShowHeroTooltip(int) panel event, CreateEventFromString (client.dll:0x210a10, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowHeroTooltip {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a95c0

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0); // src: client.dll:0x13bfc0 (out of line)
};

// client.dll:0x210a10 (224 B)
panorama::IUIEvent* DACShowHeroTooltip::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACShowHeroTooltip, int>(pPanel, pchEvent, ppchEventEnd);
}
