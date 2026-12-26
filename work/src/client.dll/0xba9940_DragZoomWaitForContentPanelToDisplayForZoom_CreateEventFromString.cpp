// src: str "DragZoomWaitForContentPanelToDisplayForZoom" (event type client.dll:0x104d2e0; registered in client.dll:0x072190);
//      RTTI .?AV?$CUIEvent3@MM_N@panorama@@; calls out-of-line MakeEvent client.dll:0xba9ca0.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

// src: event registration "DragZoomWaitForContentPanelToDisplayForZoom" (client.dll:0x072190)
class DragZoomWaitForContentPanelToDisplayForZoom {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d2e0

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, float flArg0, float flArg1, bool bArg2); // src: client.dll:0xba9ca0
};

// client.dll:0xba9940 (292 B)
panorama::IUIEvent* DragZoomWaitForContentPanelToDisplayForZoom::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent3FromString<DragZoomWaitForContentPanelToDisplayForZoom, float, float, bool>(pPanel, pchEvent, ppchEventEnd);
}
