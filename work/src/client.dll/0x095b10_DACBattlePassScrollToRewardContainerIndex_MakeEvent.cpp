// src: str "DACBattlePassScrollToRewardContainerIndex" (event type client.dll:0x10a8568); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACBattlePassScrollToRewardContainerIndex(int) event: the out-of-line event factory (client.dll:0x95b10, 245 B) that the
// event's CreateEventFromString (client.dll:0x95c10) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACBattlePassScrollToRewardContainerIndex {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8568

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0x95b10 (245 B)
panorama::IUIEvent* DACBattlePassScrollToRewardContainerIndex::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
