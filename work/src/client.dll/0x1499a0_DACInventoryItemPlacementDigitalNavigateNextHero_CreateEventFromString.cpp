// src: str "DACInventoryItemPlacementDigitalNavigateNextHero" (event type client.dll:0x10a8e04; the event registration at client.dll:0x11b99 passes this parser);
//      RTTI .?AV?$CUIEvent2@HH@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACInventoryItemPlacementDigitalNavigateNextHero {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1); // src: client.dll:0x1498a0
};

// client.dll:0x1499a0 (260 B)
panorama::IUIEvent* DACInventoryItemPlacementDigitalNavigateNextHero::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent2FromString<DACInventoryItemPlacementDigitalNavigateNextHero, int, int>(pPanel, pchEvent, ppchEventEnd);
}
