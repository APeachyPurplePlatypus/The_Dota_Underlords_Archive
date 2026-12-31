// src: str "DACCarouselMoveRight" (event type client.dll:0x10a8548; the event registration stub client.dll:0x002eb0 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACCarouselMoveRight(int) event, CreateEventFromString (client.dll:0x92570, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "include/dac_carousel_events.h"

// client.dll:0x92570 (224 B)
panorama::IUIEvent* DACCarouselMoveRight::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACCarouselMoveRight, int>(pPanel, pchEvent, ppchEventEnd);
}
