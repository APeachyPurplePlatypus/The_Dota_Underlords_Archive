// src: str "MoveRight" (event type client.dll:0x104c264; the event registration stub client.dll:0x067cf0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// panorama.lib: MoveRight(int) event, CreateEventFromString (client.dll:0xb24490, 436 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class MoveRight {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c264

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int a0) {
        return new CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xb24490 (436 B)
IUIEvent* MoveRight::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<MoveRight, int>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
