// src: str "DACPlayerCombinedHero" (event type client.dll:0x10a8c78; the event registration at client.dll:0xe8b9 passes this parser);
//      RTTI .?AV?$CUIEvent6@IVPlayerSlot_t@@III_N@panorama@@ (built by MakeEvent)
#include "../../include/source2/panorama_event_parse5.h"
#include "../../include/source2/dac_event_arg_types.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACPlayerCombinedHero {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0, PlayerSlot_t a1, unsigned int a2, unsigned int a3, unsigned int a4, bool a5); // src: client.dll:0x133830
};

// client.dll:0x133950 (408 B)
panorama::IUIEvent* DACPlayerCombinedHero::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent6FromString<DACPlayerCombinedHero, unsigned int, PlayerSlot_t, unsigned int, unsigned int, unsigned int, bool>(pPanel, pchEvent, ppchEventEnd);
}
