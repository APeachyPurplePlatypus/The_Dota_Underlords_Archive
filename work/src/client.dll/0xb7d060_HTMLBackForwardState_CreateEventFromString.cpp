// src: str "HTMLBackForwardState" (event type client.dll:0x104d0ac; registered in client.dll:0x070490);
//      RTTI .?AV?$CUIPanelEvent2@_N_N@panorama@@; calls out-of-line MakeEvent client.dll:0xb7f4b0.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

// src: event registration "HTMLBackForwardState" (client.dll:0x070490)
class HTMLBackForwardState {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d0ac

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool bCanGoBack, bool bCanGoForward); // src: client.dll:0xb7f4b0
};

// client.dll:0xb7d060 (264 B)
panorama::IUIEvent* HTMLBackForwardState::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreatePanelEvent2FromString<HTMLBackForwardState, bool, bool>(pPanel, pchEvent, ppchEventEnd);
}
