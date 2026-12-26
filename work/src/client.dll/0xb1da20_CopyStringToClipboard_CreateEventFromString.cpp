// src: str "CopyStringToClipboard" (client.dll:0x066500 registers the event type 0x104c170 with this parser through the jmp
//      thunk 0xb20d10); RTTI .?AV?$CUIPanelEvent2@PEBDPEBD@panorama@@
// panorama.lib: CopyStringToClipboard(string, string) panel event, CreateEventFromString (client.dll:0xb1da20).
// Recipe: panorama area, 14.29.30037 valve /fp:fast. One parser per TU (w251: a second caller keeps ParseEventEnd
// out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class CopyStringToClipboard {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c170

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, const char* a1) {
        return new CUIPanelEvent2<const char*, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (the function the registration thunk 0xb20d10 jumps to).
template IUIEvent* CreatePanelEvent2FromString<CopyStringToClipboard, const char*, const char*>(IUIPanel*, const char*, const char**);

} // namespace panorama
