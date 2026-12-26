// src: str "DACShowPrestigeItemPopup" (event type client.dll:0x10a91b4; the event registration at client.dll:0x17e39 passes this parser);
//      RTTI .?AV?$CUIEvent2@HH@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowPrestigeItemPopup {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1); // src: client.dll:0x168db0
};

// client.dll:0x1b9050 (260 B)
panorama::IUIEvent* DACShowPrestigeItemPopup::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent2FromString<DACShowPrestigeItemPopup, int, int>(pPanel, pchEvent, ppchEventEnd);
}
