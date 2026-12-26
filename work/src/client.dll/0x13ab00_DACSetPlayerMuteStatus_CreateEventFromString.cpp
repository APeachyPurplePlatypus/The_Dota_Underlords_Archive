// src: str "DACSetPlayerMuteStatus" (event type client.dll:0x10a8d70; the event registration stub client.dll:0x0104d0 passes the parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent2@VPlayerSlot_t@@_N@panorama@@
// DACSetPlayerMuteStatus(PlayerSlot_t, bool) event, CreateEventFromString (client.dll:0x13ab00, 264 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.
// Alias note (coordinator ruling 2026-11-29 on linker-folded overloads): the argument parser the shipped code calls,
//      client.dll:0xaf4490, is recorded as `ParseEventArg(unsigned char*, ...)`; the one-byte id overload this event uses
//      (PlayerSlot_t* / UnderlordID_t*) compiles to the identical 149 bytes and the linker kept one copy
//      (proof: work/cal/p12/foldproof.cpp).
#include "../../include/source2/dac_event_arg_types.h"
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACSetPlayerMuteStatus {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8d70

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, PlayerSlot_t a0, bool a1); // src: client.dll:0x13aa00 (out of line)
};

// client.dll:0x13ab00 (264 B)
panorama::IUIEvent* DACSetPlayerMuteStatus::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent2FromString<DACSetPlayerMuteStatus, PlayerSlot_t, bool>(pPanel, pchEvent, ppchEventEnd);
}
