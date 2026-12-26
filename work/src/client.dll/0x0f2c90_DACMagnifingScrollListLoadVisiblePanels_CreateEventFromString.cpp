// src: str "DACMagnifingScrollListLoadVisiblePanels" (event type client.dll:0x10a8870; the event registration at client.dll:0x9839 passes this parser);
//      RTTI .?AV?$CUIEvent3@IHH@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACMagnifingScrollListLoadVisiblePanels {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1, int a2); // src: client.dll:0xf2b80
};

// client.dll:0xf2c90 (288 B)
panorama::IUIEvent* DACMagnifingScrollListLoadVisiblePanels::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent3FromString<DACMagnifingScrollListLoadVisiblePanels, unsigned int, int, int>(pPanel, pchEvent, ppchEventEnd);
}
