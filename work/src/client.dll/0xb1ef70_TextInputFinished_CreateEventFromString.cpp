// src: str "TextInputFinished" (client.dll:0x069dd0 registers the event type 0x104c350 with this parser through the jmp
//      thunk 0xb2aff0); RTTI .?AV?$CUIPanelEvent2@_NPEBD@panorama@@
// panorama.lib: TextInputFinished(bool, string) panel event, CreateEventFromString (client.dll:0xb1ef70).
// Recipe: panorama area, 14.29.30037 valve /fp:fast. One parser per TU (w251: a second caller keeps ParseEventEnd
// out of line).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class TextInputFinished {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c350

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool a0, const char* a1) {
        return new CUIPanelEvent2<bool, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (the function the registration thunk 0xb2aff0 jumps to).
template IUIEvent* CreatePanelEvent2FromString<TextInputFinished, bool, const char*>(IUIPanel*, const char*, const char**);

} // namespace panorama
