// src: str "DACShowSynergyTooltip" (event type client.dll:0x10a9570; the event registration at client.dll:0x1dd00 passes this parser)
#include "source2/client_panorama_uievent_factories.h"
#include "source2/dac_event_arg_types.h"
#include "source2/panorama_event_parse.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACShowSynergyTooltip {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nKeyword, PlayerSlot_t nSlot, bool bHighlightNextUnit) {
        return CreateUIEvent_DACShowSynergyTooltip(pTarget, nKeyword, nSlot, bHighlightNextUnit);
    }
};

// client.dll:0x20f670
panorama::IUIEvent* DACShowSynergyTooltip::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreatePanelEvent3FromString<DACShowSynergyTooltip, int, PlayerSlot_t, bool>(pPanel, pchEvent, ppchEventEnd);
}
