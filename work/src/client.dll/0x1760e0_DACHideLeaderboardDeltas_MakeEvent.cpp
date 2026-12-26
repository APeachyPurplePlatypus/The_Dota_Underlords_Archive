// src: str "DACHideLeaderboardDeltas" (event type client.dll:0x10a8e5c); RTTI .?AV?$CUIEvent1@VPlayerSlot_t@@@panorama@@
// DACHideLeaderboardDeltas(PlayerSlot_t) event: the out-of-line event factory (client.dll:0x1760e0, 246 B) that the
// event's CreateEventFromString (client.dll:0x1761e0) and the dispatching code call.
#include "../../include/source2/dac_event_arg_types.h"
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACHideLeaderboardDeltas {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8e5c

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, PlayerSlot_t a0);
};

// client.dll:0x1760e0 (246 B)
panorama::IUIEvent* DACHideLeaderboardDeltas::MakeEvent(panorama::IUIPanelClient* pTarget, PlayerSlot_t a0)
{
    return new panorama::CUIEvent1<PlayerSlot_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
}
