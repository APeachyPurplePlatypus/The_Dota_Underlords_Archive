// src: str "DragZoomWaitForContentPanelToDisplayForZoom" (event type client.dll:0x104d2e0; the event registration stub client.dll:0x072190 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent3@MM_N@panorama@@
// DragZoomWaitForContentPanelToDisplayForZoom(float, float, bool) event: the out-of-line event factory (client.dll:0xba9ca0, 230 B) that the event's
// CreateEventFromString (client.dll:0xba9940) and the dispatching code call.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DragZoomWaitForContentPanelToDisplayForZoom {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d2e0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, float a0, float a1, bool a2); // src: client.dll:0xba9ca0 (out of line)
};

// client.dll:0xba9ca0 (230 B)
panorama::IUIEvent* DragZoomWaitForContentPanelToDisplayForZoom::MakeEvent(panorama::IUIPanelClient* pTarget, float a0, float a1, bool a2)
{
    return new panorama::CUIEvent3<float, float, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
}
