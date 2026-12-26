// src: str "DACPlayDuosSetLocalBotDifficulty" (event type client.dll:0x10a8798); RTTI .?AV?$CUIEvent1@H@panorama@@
// DACPlayDuosSetLocalBotDifficulty(int) event: the out-of-line event factory (client.dll:0xd15c0, 245 B) that the
// event's CreateEventFromString (client.dll:0xd16c0) and the dispatching code call.
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayDuosSetLocalBotDifficulty {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8798

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0);
};

// client.dll:0xd15c0 (245 B)
panorama::IUIEvent* DACPlayDuosSetLocalBotDifficulty::MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
{
    return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
