// src: str "DACScenePanelSpawnGroupLoaded" (event type client.dll:0x10a9448; the event registration stub client.dll:0x01b250 passes this parser to 0xaf5a50);
//      RTTI .?AV?$CUIEvent1@I@panorama@@
// DACScenePanelSpawnGroupLoaded(unsigned int) event, CreateEventFromString (client.dll:0x1d4c50, 224 B).
// The registered parser is a function of the event class that forwards to the header template. One parser per TU.
// Alias note (coordinator ruling 2026-11-29 on linker-folded overloads): the argument parser the shipped code calls,
//      client.dll:0xaf4530, is recorded as `ParseEventArg(int*, ...)`; the `ParseEventArg(unsigned int*, ...)` overload
//      this event uses compiles to the identical 149 bytes and the linker kept one copy (proof: work/cal/p12/foldproof.cpp).

#include "../../include/source2/panorama_event_parse.h"

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACScenePanelSpawnGroupLoaded {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9448

    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int a0); // src: client.dll:0x1d4b50 (out of line)
};

// client.dll:0x1d4c50 (224 B)
panorama::IUIEvent* DACScenePanelSpawnGroupLoaded::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return panorama::CreateEvent1FromString<DACScenePanelSpawnGroupLoaded, unsigned int>(pPanel, pchEvent, ppchEventEnd);
}
