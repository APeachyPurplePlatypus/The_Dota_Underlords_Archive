#pragma once
// Event registration helpers for game UI panel constructors (client.dll), worker p8.
// guess: names and exact signatures (the public panorama SDK registers handlers through macros that end in such
// inline functions).  Same bodies as the helpers of p5_dac_ui_panels.h, but the event symbol is taken by const
// reference: the by-value copy the engine call needs is then made inside the `if (g_pUIEngine)`, which gives the
// shipped shape (engine pointer tested first, one symbol slot and one delegate slot per registration, and one failed
// test skipping every later registration) also in constructors that contain a loop - client 0x22b4a0
// (CDAC_UI_Underlord_Picker): with the by-value helper the symbol is read before the test there and the tests are
// not folded.  Do not include together with p5_dac_ui_panels.h (same names).
#include "../../../include/source2/tier0_memalloc.h"
#include "../../../include/source2/panorama_event.h"
#include "../../../include/source2/panorama_panel2d.h"
#include "../../../include/source2/client_panorama_uievent_factories_ext.h" // EventID_t, PlayerSlot_t

template <class T, typename... Args>
inline void RegisterEventHandler(const panorama::CPanoramaSymbol& symEvent, panorama::IUIPanelClient* pPanel,
                                 T* pObject, bool (T::*pfnHandler)(Args...)) {
    if (g_pUIEngine)
        g_pUIEngine->RegisterEventHandler(symEvent, pPanel, panorama::UtlMakeDelegate(pObject, pfnHandler));
}
template <class T, typename... Args>
inline void RegisterForUnhandledEvent(const panorama::CPanoramaSymbol& symEvent, T* pObject,
                                      bool (T::*pfnHandler)(Args...)) {
    if (g_pUIEngine)
        g_pUIEngine->RegisterForUnhandledEvent(symEvent, panorama::UtlMakeDelegate(pObject, pfnHandler));
}
