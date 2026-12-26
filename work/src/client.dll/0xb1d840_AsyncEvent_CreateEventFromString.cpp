// src: str "AsyncEvent" (client.dll:0x065f80 registers the event type 0x104c33c with this parser through the jmp
//      thunk 0xb1f9f0); RTTI .?AV?$CUIEvent2@MPEAVIUIEvent@panorama@@@panorama@@
// panorama.lib: AsyncEvent(float, event) event, CreateEventFromString (client.dll:0xb1d840).
// Recipe: panorama area, 14.29 valve /Ob3 /fp:fast. One parser per TU (w251: a second caller keeps ParseEventEnd
// out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class AsyncEvent {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c33c

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, float a0, IUIEvent* a1) {
        return new CUIEvent2<float, IUIEvent*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (the function the registration thunk 0xb1f9f0 jumps to).
template IUIEvent* CreateEvent2FromString<AsyncEvent, float, IUIEvent*>(IUIPanel*, const char*, const char**);

} // namespace panorama
