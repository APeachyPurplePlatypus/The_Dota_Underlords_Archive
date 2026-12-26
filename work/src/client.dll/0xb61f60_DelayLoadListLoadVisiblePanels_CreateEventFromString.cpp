// src: str "DelayLoadListLoadVisiblePanels" (event type client.dll:0x104ce28; registered in client.dll:0x06f560);
//      RTTI .?AV?$CUIEvent3@IHH@panorama@@; calls out-of-line MakeEvent client.dll:0xb62970.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

// src: event registration "DelayLoadListLoadVisiblePanels" (client.dll:0x06f560)
class DelayLoadListLoadVisiblePanels {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104ce28

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, int a1, int a2); // src: client.dll:0xb62970
};

// client.dll:0xb61f60 (288 B)
panorama::IUIEvent* DelayLoadListLoadVisiblePanels::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent3FromString<DelayLoadListLoadVisiblePanels, unsigned int, int, int>(pPanel, pchEvent, ppchEventEnd);
}
