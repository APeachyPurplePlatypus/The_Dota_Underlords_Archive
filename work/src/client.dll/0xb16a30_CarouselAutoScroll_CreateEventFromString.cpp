// src: str "CarouselAutoScroll" (event type client.dll:0x104bb0c; the event registration stub client.dll:0x065910 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@E@panorama@@
// panorama.lib: CarouselAutoScroll(unsigned char) event, CreateEventFromString (client.dll:0xb16a30, 436 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class CarouselAutoScroll {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104bb0c

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, unsigned char a0) {
        return new CUIEvent1<unsigned char>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xb16a30 (436 B)
IUIEvent* CarouselAutoScroll::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<CarouselAutoScroll, unsigned char>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
