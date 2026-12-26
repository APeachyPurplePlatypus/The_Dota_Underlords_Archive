// src: str "DACShowPrestigeItemTooltip" (event type client.dll:0x10a95bc; the event registration at client.dll:0x1e062 passes this parser);
//      RTTI .?AV?$CUIPanelEvent2@HH@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowPrestigeItemTooltip {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1); // src: client.dll:0x13bec0
};

// client.dll:0x210060 (260 B)
panorama::IUIEvent* DACShowPrestigeItemTooltip::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreatePanelEvent2FromString<DACShowPrestigeItemTooltip, int, int>(pPanel, pchEvent, ppchEventEnd);
}
