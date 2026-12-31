// src: str "DACCarouselMoveLeft" (event type client.dll:0x10a8544; the event registration stub client.dll:0x002e40 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@H@panorama@@
// DACCarouselMoveLeft(int) event, CreateEventFromString (client.dll:0x92350, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.

#include "include/dac_carousel_events.h"

// client.dll:0x92350 (224 B)
panorama::IUIEvent* DACCarouselMoveLeft::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACCarouselMoveLeft, int>(pPanel, pchEvent, ppchEventEnd);
}
