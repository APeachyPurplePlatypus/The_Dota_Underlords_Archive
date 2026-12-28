// src: str "DACShowLeaderboardGoldDelta" (event type client.dll:0x10a8e58; its registration passes this parser to 0xaf5a50)
#include "source2/client_panorama_uievent_factories_ext.h"
#include "source2/dac_event_arg_types.h"
#include "source2/panorama_event_parse.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string. The factory is recorded as
// CreateUIEvent_DACShowLeaderboardGoldDelta.
class DACShowLeaderboardGoldDelta {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, PlayerSlot_t slot) {
        return CreateUIEvent_DACShowLeaderboardGoldDelta(pTarget, slot);
    }
};

// client.dll:0x175ff0 (228 B)
panorama::IUIEvent* DACShowLeaderboardGoldDelta::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreateEvent1FromString<DACShowLeaderboardGoldDelta, PlayerSlot_t>(pPanel, pchEvent, ppchEventEnd);
}
