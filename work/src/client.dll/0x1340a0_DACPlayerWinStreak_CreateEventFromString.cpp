// src: str "DACPlayerWinStreak" (event type client.dll:0x10a8c84; the event registration at client.dll:0xe990 passes this parser)
#include "source2/client_panorama_uievent_factories.h"
#include "source2/dac_event_arg_types.h"
#include "source2/panorama_event_parse.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACPlayerWinStreak {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int nNotificationID, PlayerSlot_t nSlot, unsigned int nStreak) {
        return CreateUIEvent_DACPlayerWinStreak(pTarget, nNotificationID, nSlot, nStreak);
    }
};

// client.dll:0x1340a0
panorama::IUIEvent* DACPlayerWinStreak::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreateEvent3FromString<DACPlayerWinStreak, unsigned int, PlayerSlot_t, unsigned int>(pPanel, pchEvent, ppchEventEnd);
}
