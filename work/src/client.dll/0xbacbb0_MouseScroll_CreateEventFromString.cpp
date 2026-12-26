// src: str "MouseScroll" (event type client.dll:0x104dc68; the event registration stub client.dll:0x072570 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@H@panorama@@
// panorama.lib: MouseScroll(int) panel event, CreateEventFromString (client.dll:0xbacbb0, 436 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class MouseScroll {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104dc68

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int a0) {
        return new CUIPanelEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xbacbb0 (436 B)
IUIEvent* MouseScroll::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<MouseScroll, int>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
