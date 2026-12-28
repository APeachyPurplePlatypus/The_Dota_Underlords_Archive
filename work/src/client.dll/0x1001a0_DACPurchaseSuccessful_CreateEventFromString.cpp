// src: str "DACPurchaseSuccessful" (its event registration passes this parser to client.dll:0xaf5a50); argument types from the list builder
//      client.dll:0x1001f0
#include "source2/panorama_event_arglist_types.h"
#include "source2/panorama_event_parse5.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACPurchaseSuccessful {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1, EconItemIDs_t* pItemIDs); // never reached from here: a pointer has no text form
};

// client.dll:0x1001a0 (72 B)
panorama::IUIEvent* DACPurchaseSuccessful::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreateEvent3FromString<DACPurchaseSuccessful, unsigned int, int, EconItemIDs_t*>(pPanel, pchEvent, ppchEventEnd);
}
