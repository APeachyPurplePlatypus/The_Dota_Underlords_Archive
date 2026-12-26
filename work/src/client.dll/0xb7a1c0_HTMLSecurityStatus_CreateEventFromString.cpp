// src: str "HTMLSecurityStatus" (client.dll:0x070b00 registers the event type 0x104d0b4 with this parser through the jmp
//      thunk 0xb7e160); RTTI .?AV?$CUIPanelEvent5@PEBD_N_N_NPEBD@panorama@@
// panorama.lib: HTMLSecurityStatus(string, bool, bool, bool, string) panel event, CreateEventFromString
// (client.dll:0xb7a1c0, 542 B). The shipped parser calls ParseEventEnd out of line (client.dll:0x8e3e0): that happens
// when the translation unit holds a second parser, as the real one does. The unit is therefore built together with
// the adjacent HTMLScreenShotTaken parser (client.dll:0xb79fc0, recorded from the included source; it compiles to
// the same bytes alone and in this unit).

#include "0xb79fc0_HTMLScreenShotTaken_CreateEventFromString.cpp"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class HTMLSecurityStatus {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104d0b4

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, bool a1, bool a2, bool a3, const char* a4) {
        return new CUIPanelEvent5<const char*, bool, bool, bool, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1, a2, a3, a4);
    }
};

// CreateEventFromString of the event (the function the registration thunk jumps to).
template IUIEvent* CreatePanelEvent5FromString<HTMLSecurityStatus, const char*, bool, bool, bool, const char*>(IUIPanel*, const char*, const char**);

} // namespace panorama
