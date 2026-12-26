// src: str "IfNotHoverOtherEvent" (client.dll:0x0670f0 registers the event type 0x104c190 with this parser through the jmp
//      thunk 0xb22920); RTTI .?AV?$CUIPanelEvent2@PEBDPEAVIUIEvent@panorama@@@panorama@@
// panorama.lib: IfNotHoverOtherEvent(string, event) panel event, CreateEventFromString (client.dll:0xb1e220).
// Recipe: panorama area, 14.29.30037 valve /fp:fast. One parser per TU (w251: a second caller keeps ParseEventEnd
// out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class IfNotHoverOtherEvent {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c190

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, IUIEvent* a1) {
        return new CUIPanelEvent2<const char*, IUIEvent*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (the function the registration thunk 0xb22920 jumps to).
template IUIEvent* CreatePanelEvent2FromString<IfNotHoverOtherEvent, const char*, IUIEvent*>(IUIPanel*, const char*, const char**);

} // namespace panorama
