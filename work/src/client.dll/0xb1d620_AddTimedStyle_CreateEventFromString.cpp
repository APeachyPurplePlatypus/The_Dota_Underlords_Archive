// src: str "AddTimedStyle" (client.dll:0x065df0 registers the event type 0x104c0e4 with this parser through the jmp
//      thunk 0xb1f830); RTTI .?AV?$CUIPanelEvent3@PEBDMM@panorama@@
// panorama.lib: AddTimedStyle(string, float, float) panel event, CreateEventFromString (client.dll:0xb1d620).
// Recipe: panorama area, 14.29 valve /Ob3 /fp:fast. One parser per TU (w251: a second caller keeps ParseEventEnd
// out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class AddTimedStyle {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c0e4

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, float a1, float a2) {
        return new CUIPanelEvent3<const char*, float, float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2);
    }
};

// CreateEventFromString of the event (the function the registration thunk 0xb1f830 jumps to).
template IUIEvent* CreatePanelEvent3FromString<AddTimedStyle, const char*, float, float>(IUIPanel*, const char*, const char**);

} // namespace panorama
