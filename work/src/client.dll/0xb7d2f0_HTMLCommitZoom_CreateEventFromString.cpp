// src: str "HTMLCommitZoom" (event type client.dll:0x104d0f4; the event registration stub client.dll:0x070560 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIPanelEvent1@M@panorama@@
// panorama.lib: HTMLCommitZoom(float) panel event, CreateEventFromString (client.dll:0xb7d2f0, 440 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HTMLCommitZoom {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d0f4

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, float a0) {
        return new CUIPanelEvent1<float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xb7d2f0 (440 B)
IUIEvent* HTMLCommitZoom::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<HTMLCommitZoom, float>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
