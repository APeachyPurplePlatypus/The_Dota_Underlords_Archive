// src: str "DACItemChangedOwner" (event type client.dll:0x10a8c8c; the event registration at client.dll:0xeb69 passes this parser);
//      RTTI .?AV?$CUIEvent4@IVPlayerSlot_t@@V1@I@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse.h"
#include "../../include/source2/dac_event_arg_types.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACItemChangedOwner {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, PlayerSlot_t a1, PlayerSlot_t a2, unsigned int a3); // src: client.dll:0x134480
};

// client.dll:0x1345a0 (344 B)
panorama::IUIEvent* DACItemChangedOwner::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent4FromString<DACItemChangedOwner, unsigned int, PlayerSlot_t, PlayerSlot_t, unsigned int>(pPanel, pchEvent, ppchEventEnd);
}
