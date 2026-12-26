// src: str "DACProfileShowMatchStats" (event type client.dll:0x10a881c; the event registration stub client.dll:0x008e20 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@VMatchID_t@@@panorama@@
// DACProfileShowMatchStats(MatchID_t) event, CreateEventFromString (client.dll:0xdda70, 484 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.
// Alias note (coordinator ruling 2026-11-29 on linker-folded overloads): the argument parser the shipped code calls,
//      client.dll:0xaf4b30, is recorded as `ParseEventArg(uint64_t*, ...)`; the `ParseEventArg(MatchID_t*, ...)` overload
//      this event uses compiles to the identical 157 bytes and the linker kept one copy (proof: work/cal/p12/foldproof.cpp).

#include "../../include/source2/dac_event_arg_types.h"
#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACProfileShowMatchStats {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a881c

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, MatchID_t a0) {
        return new panorama::CUIEvent1<MatchID_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0xdda70 (484 B)
panorama::IUIEvent* DACProfileShowMatchStats::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACProfileShowMatchStats, MatchID_t>(pPanel, pchEvent, ppchEventEnd);
}
