// src: str "SoftwareKeyboardVisibilityChanged" (event type client.dll:0x104c3a4; the event registration stub client.dll:0x0696a0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@_N@panorama@@
// panorama.lib: SoftwareKeyboardVisibilityChanged(bool) event, CreateEventFromString (client.dll:0xb299e0, 436 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class SoftwareKeyboardVisibilityChanged {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c3a4

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool a0) {
        return new CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xb299e0 (436 B)
IUIEvent* SoftwareKeyboardVisibilityChanged::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<SoftwareKeyboardVisibilityChanged, bool>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
