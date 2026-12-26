// src: str "Activated" (event type client.dll:0x104c120; registered in client.dll:0x065bd0);
//      RTTI .?AV?$CUIPanelEvent1@W4EPanelEventSource_t@panorama@@@panorama@@.
// panorama.lib: Activated(EPanelEventSource_t) panel event, CreateEventFromString (client.dll:0xb1f300).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_event_parse.h"

namespace panorama {

bool ParseEventArg(EPanelEventSource_t* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd); // src: client.dll:0xaf48d0

// src: event registration "Activated" (client.dll:0x065bd0)
class Activated {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c120

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, EPanelEventSource_t eSource) {
        return new CUIPanelEvent1<EPanelEventSource_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, eSource);
    }
};

// client.dll:0xb1f300 (chained)
IUIEvent* Activated::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent1FromString<Activated, EPanelEventSource_t>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
