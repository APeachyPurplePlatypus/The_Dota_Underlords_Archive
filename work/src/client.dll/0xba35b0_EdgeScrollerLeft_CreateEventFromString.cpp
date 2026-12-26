// src: str "EdgeScrollerLeft" (event type client.dll:0x104d260; the event registration stub client.dll:0x071ae0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// panorama.lib: EdgeScrollerLeft(int) event, CreateEventFromString (client.dll:0xba35b0, 436 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class EdgeScrollerLeft {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d260

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int a0) {
        return new CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xba35b0 (436 B)
IUIEvent* EdgeScrollerLeft::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<EdgeScrollerLeft, int>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
