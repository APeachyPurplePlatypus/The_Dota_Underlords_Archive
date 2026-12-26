// src: str "DACRedeemAchievementReward" (event type client.dll:0x10a85cc; the event registration stub client.dll:0x003bd0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@HH@panorama@@
// DACRedeemAchievementReward(int, int) event, CreateEventFromString (client.dll:0xba340, 484 B).
// One parser per TU (a second caller keeps ParseEventEnd out of line).

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACRedeemAchievementReward {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a85cc

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0, int a1) {
        return new panorama::CUIEvent2<int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

// CreateEventFromString of the event (client.dll:0xba340, 484 B): the header template, instantiated for this event.
template panorama::IUIEvent* panorama::CreateEvent2FromString<DACRedeemAchievementReward, int, int>(panorama::IUIPanel*, const char*, const char**);
