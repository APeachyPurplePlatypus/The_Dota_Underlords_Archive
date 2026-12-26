// src: str "UIShowCustomLayoutParametersTooltip" (event type client.dll:0x10c9ca8; the event registration at client.dll:0x616bb passes this parser);
//      RTTI .?AV?$CUIPanelEvent3@PEBDPEBDPEBD@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class UIShowCustomLayoutParametersTooltip {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0, const char* a1, const char* a2); // src: client.dll:0x229260
};

// client.dll:0x9462b0 (324 B)
panorama::IUIEvent* UIShowCustomLayoutParametersTooltip::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreatePanelEvent3FromString<UIShowCustomLayoutParametersTooltip, const char*, const char*, const char*>(pPanel, pchEvent, ppchEventEnd);
}
