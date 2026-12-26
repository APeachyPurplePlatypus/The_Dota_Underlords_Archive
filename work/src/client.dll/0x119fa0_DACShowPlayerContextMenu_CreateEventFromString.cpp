// src: str "DACShowPlayerContextMenu" (event type client.dll:0x10a8b04; the event registration stub client.dll:0x00ba90 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@_K@panorama@@
// DACShowPlayerContextMenu(uint64_t) panel event, CreateEventFromString (client.dll:0x119fa0, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowPlayerContextMenu {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8b04

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0); // src: client.dll:0xe5680 (out of line)
};

// client.dll:0x119fa0 (224 B)
panorama::IUIEvent* DACShowPlayerContextMenu::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACShowPlayerContextMenu, uint64_t>(pPanel, pchEvent, ppchEventEnd);
}
