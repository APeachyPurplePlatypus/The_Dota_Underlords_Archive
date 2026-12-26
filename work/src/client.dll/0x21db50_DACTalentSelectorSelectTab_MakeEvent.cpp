// src: str "DACTalentSelectorSelectTab" (event type client.dll:0x10a954c); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACTalentSelectorSelectTab(int) event: the out-of-line event factory (client.dll:0x21db50, 245 B) that the
// event's CreateEventFromString (client.dll:0x21dc50) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACTalentSelectorSelectTab {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a954c

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0x21db50 (245 B)
panorama::IUIEvent* DACTalentSelectorSelectTab::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
