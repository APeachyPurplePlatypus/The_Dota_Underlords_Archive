// src: str "DACPlayerEliminated" (event type client.dll:0x10a8c98; the event registration at client.dll:0xec89 passes this parser);
//      RTTI .?AV?$CUIEvent5@IVPlayerSlot_t@@IV1@_N@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse5.h"
#include "../../include/source2/dac_event_arg_types.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayerEliminated {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, PlayerSlot_t a1, unsigned int a2, PlayerSlot_t a3, bool a4); // src: client.dll:0x134a80
};

// client.dll:0x134ba0 (368 B)
panorama::IUIEvent* DACPlayerEliminated::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent5FromString<DACPlayerEliminated, unsigned int, PlayerSlot_t, unsigned int, PlayerSlot_t, bool>(pPanel, pchEvent, ppchEventEnd);
}
