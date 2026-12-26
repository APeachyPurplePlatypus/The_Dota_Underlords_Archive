// src: str "DACPlayerReceivedUnitFromDuosPartner" (event type client.dll:0x10a8c7c; the event registration at client.dll:0xe919 passes this parser);
//      RTTI .?AV?$CUIEvent2@IH@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayerReceivedUnitFromDuosPartner {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1); // src: client.dll:0x133b70
};

// client.dll:0x133c70 (260 B)
panorama::IUIEvent* DACPlayerReceivedUnitFromDuosPartner::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent2FromString<DACPlayerReceivedUnitFromDuosPartner, unsigned int, int>(pPanel, pchEvent, ppchEventEnd);
}
