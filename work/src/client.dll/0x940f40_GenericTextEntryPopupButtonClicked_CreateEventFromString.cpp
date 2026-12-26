// src: str "GenericTextEntryPopupButtonClicked" (event type client.dll:0x10c9bf4; the event registration at client.dll:0x6081b passes this parser);
//      RTTI .?AV?$CUIPanelEvent2@HPEBD@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class GenericTextEntryPopupButtonClicked {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, const char* a1); // src: client.dll:0x940e30
};

// client.dll:0x940f40 (276 B)
panorama::IUIEvent* GenericTextEntryPopupButtonClicked::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreatePanelEvent2FromString<GenericTextEntryPopupButtonClicked, int, const char*>(pPanel, pchEvent, ppchEventEnd);
}
