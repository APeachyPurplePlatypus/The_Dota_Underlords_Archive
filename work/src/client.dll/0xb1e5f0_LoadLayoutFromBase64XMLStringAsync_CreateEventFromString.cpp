// src: str "LoadLayoutFromBase64XMLStringAsync" (client.dll:0x0675b0 registers the event type 0x104c11c with this parser through the jmp
//      thunk 0xb22df0); RTTI .?AV?$CUIPanelEvent2@PEBD_N@panorama@@
// panorama.lib: LoadLayoutFromBase64XMLStringAsync(string, bool) panel event, CreateEventFromString (client.dll:0xb1e5f0).
// Recipe: panorama area, 14.29.30037 valve /fp:fast. One parser per TU (w251: a second caller keeps ParseEventEnd
// out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class LoadLayoutFromBase64XMLStringAsync {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c11c

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, bool a1) {
        return new CUIPanelEvent2<const char*, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (the function the registration thunk 0xb22df0 jumps to).
template IUIEvent* CreatePanelEvent2FromString<LoadLayoutFromBase64XMLStringAsync, const char*, bool>(IUIPanel*, const char*, const char**);

} // namespace panorama
