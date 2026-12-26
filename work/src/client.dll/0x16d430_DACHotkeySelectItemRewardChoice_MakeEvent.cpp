// src: str "DACHotkeySelectItemRewardChoice" (event type client.dll:0x10a8e30); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACHotkeySelectItemRewardChoice(int) event: the out-of-line event factory (client.dll:0x16d430, 245 B) that the
// event's CreateEventFromString (client.dll:0x16d530) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACHotkeySelectItemRewardChoice {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8e30

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0x16d430 (245 B)
panorama::IUIEvent* DACHotkeySelectItemRewardChoice::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
