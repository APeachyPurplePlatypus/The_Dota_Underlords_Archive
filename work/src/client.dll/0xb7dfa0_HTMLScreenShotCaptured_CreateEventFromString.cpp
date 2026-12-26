// src: str "HTMLScreenShotCaptured" (client.dll:0x070a40 registers the event type 0x104d0ec with this parser);
//      RTTI .?AV?$CUIPanelEvent2@HH@panorama@@
// panorama.lib: HTMLScreenShotCaptured(int, int) panel event, CreateEventFromString (client.dll:0xb7dfa0).
// The registered parser is a function of the event class that forwards to the header template (the shape of the
// panorama.lib parsers, see 0xb2b640_ToggleStyle_CreateEventFromString.cpp). One parser per TU.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HTMLScreenShotCaptured {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d0ec

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int a0, int a1) {
        return new CUIPanelEvent2<int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// client.dll:0xb7dfa0 (420 B)
IUIEvent* HTMLScreenShotCaptured::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreatePanelEvent2FromString<HTMLScreenShotCaptured, int, int>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
