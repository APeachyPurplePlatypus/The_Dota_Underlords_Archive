// src: str "DACShowRoundOverScreen" (event type client.dll:0x10a8ba8; the event registration at client.dll:0xcfa0 passes this parser)
#include "source2/client_panorama_uievent_factories.h"
#include "source2/dac_event_arg_types.h"
#include "source2/panorama_event_parse.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACShowRoundOverScreen {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nRound, PlayerSlot_t nSlot) {
        return CreateUIEvent_DACShowRoundOverScreen(pTarget, nRound, nSlot);
    }
};

// client.dll:0x139820
panorama::IUIEvent* DACShowRoundOverScreen::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreateEvent2FromString<DACShowRoundOverScreen, int, PlayerSlot_t>(pPanel, pchEvent, ppchEventEnd);
}
