// src: str "SwitchStyle" (client.dll:0x069c10 registers the event type 0x104c0dc with this parser through the jmp
//      thunk 0xb2aae0); RTTI .?AV?$CUIPanelEvent2@PEBDPEBD@panorama@@
// panorama.lib: SwitchStyle(string, string) panel event, CreateEventFromString (client.dll:0xb1ed70).
// Recipe: panorama area, 14.29.30037 valve /fp:fast. One parser per TU (w251: a second caller keeps ParseEventEnd
// out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class SwitchStyle {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c0dc

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, const char* a1) {
        return new CUIPanelEvent2<const char*, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (the function the registration thunk 0xb2aae0 jumps to).
template IUIEvent* CreatePanelEvent2FromString<SwitchStyle, const char*, const char*>(IUIPanel*, const char*, const char**);

} // namespace panorama
