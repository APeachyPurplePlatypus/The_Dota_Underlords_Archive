// src: str "IfNotHasClassEvent" (client.dll:0x067080 registers the event type 0x104c188 with this parser through the jmp
//      thunk 0xb22910); RTTI .?AV?$CUIPanelEvent2@PEBDPEAVIUIEvent@panorama@@@panorama@@
// panorama.lib: IfNotHasClassEvent(string, event) panel event, CreateEventFromString (client.dll:0xb1e020).
// Recipe: panorama area, 14.29.30037 valve /fp:fast. One parser per TU (w251: a second caller keeps ParseEventEnd
// out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class IfNotHasClassEvent {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c188

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, IUIEvent* a1) {
        return new CUIPanelEvent2<const char*, IUIEvent*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (the function the registration thunk 0xb22910 jumps to).
template IUIEvent* CreatePanelEvent2FromString<IfNotHasClassEvent, const char*, IUIEvent*>(IUIPanel*, const char*, const char**);

} // namespace panorama
