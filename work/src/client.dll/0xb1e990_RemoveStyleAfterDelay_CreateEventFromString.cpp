// src: str "RemoveStyleAfterDelay" (client.dll:0x068a30 registers the event type 0x104c0ec with this parser through the jmp
//      thunk 0xb27120); RTTI .?AV?$CUIPanelEvent2@PEBDM@panorama@@
// panorama.lib: RemoveStyleAfterDelay(string, float) panel event, CreateEventFromString (client.dll:0xb1e990).
// Recipe: panorama area, 14.29.30037 valve /fp:fast. One parser per TU (w251: a second caller keeps ParseEventEnd
// out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class RemoveStyleAfterDelay {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c0ec

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, float a1) {
        return new CUIPanelEvent2<const char*, float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (the function the registration thunk 0xb27120 jumps to).
template IUIEvent* CreatePanelEvent2FromString<RemoveStyleAfterDelay, const char*, float>(IUIPanel*, const char*, const char**);

} // namespace panorama
