// src: str "HTMLUpdatePageSize" (event type client.dll:0x104d0b0; the event registration stub client.dll:0x070e00 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent2@HH@panorama@@
// panorama.lib: HTMLUpdatePageSize(int, int) panel event, CreateEventFromString (client.dll:0xb7e920, 420 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HTMLUpdatePageSize {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d0b0

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int a0, int a1) {
        return new CUIPanelEvent2<int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// client.dll:0xb7e920 (420 B)
IUIEvent* HTMLUpdatePageSize::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreatePanelEvent2FromString<HTMLUpdatePageSize, int, int>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
