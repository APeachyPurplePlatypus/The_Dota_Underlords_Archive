// src: str "DACPlayerLevelUp" (event type client.dll:0x10a8c88; the event registration at client.dll:0xe9f0 passes this parser)
#include "source2/client_panorama_uievent_factories.h"
#include "source2/dac_event_arg_types.h"
#include "source2/panorama_event_parse.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACPlayerLevelUp {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int nNotificationID, PlayerSlot_t nSlot, unsigned int nLevel) {
        return CreateUIEvent_DACPlayerLevelUp(pTarget, nNotificationID, nSlot, nLevel);
    }
};

// client.dll:0x134350
panorama::IUIEvent* DACPlayerLevelUp::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreateEvent3FromString<DACPlayerLevelUp, unsigned int, PlayerSlot_t, unsigned int>(pPanel, pchEvent, ppchEventEnd);
}
