// src: str "SetPanelEnabled" (event type client.dll:0x104c1e0; the event registration stub client.dll:0x069330 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@_N@panorama@@
// panorama.lib: SetPanelEnabled(bool) panel event, CreateEventFromString (client.dll:0xb28ed0, 436 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class SetPanelEnabled {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c1e0

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool a0) {
        return new CUIPanelEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xb28ed0 (436 B)
IUIEvent* SetPanelEnabled::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<SetPanelEnabled, bool>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
